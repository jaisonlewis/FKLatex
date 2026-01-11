#include "app/FKLatexApplication.h"
#include "ui/MainWindow.h"
#include <QSplashScreen>
#include <QPixmap>
#include <QTimer>
#include <QScreen>
#include <QPainter>
#include <QFont>

int main(int argc, char* argv[]) {
    fklatex::FKLatexApplication app(argc, argv);

    // Load the splash screen image
    QPixmap splashPixmap(":/images/logo.jpg");

    // If the image is too large, scale it down
    if (splashPixmap.width() > 600) {
        splashPixmap = splashPixmap.scaledToWidth(600, Qt::SmoothTransformation);
    }

    // Add version text and loading message to the splash screen
    QPainter painter(&splashPixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw semi-transparent overlay at the bottom for text
    QRect textRect(0, splashPixmap.height() - 60, splashPixmap.width(), 60);
    painter.fillRect(textRect, QColor(0, 0, 0, 150));

    // Draw version text
    painter.setPen(Qt::white);
    QFont font("Arial", 10);
    painter.setFont(font);
    painter.drawText(textRect.adjusted(15, 5, -15, -25), Qt::AlignLeft | Qt::AlignVCenter,
                     QString("Version %1").arg(fklatex::FKLatexApplication::version()));

    // Draw loading message
    QFont loadingFont("Arial", 9);
    painter.setFont(loadingFont);
    painter.drawText(textRect.adjusted(15, 25, -15, -5), Qt::AlignLeft | Qt::AlignVCenter,
                     "Loading...");

    painter.end();

    // Create and show splash screen
    QSplashScreen splash(splashPixmap);
    splash.setWindowFlags(Qt::SplashScreen | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    splash.show();

    // Process events to display splash screen immediately
    app.processEvents();

    // Show loading messages
    splash.showMessage("Initializing application...", Qt::AlignBottom | Qt::AlignLeft, Qt::white);
    app.processEvents();

    // Create main window (this may take a moment)
    splash.showMessage("Loading user interface...", Qt::AlignBottom | Qt::AlignLeft, Qt::white);
    app.processEvents();

    fklatex::MainWindow mainWindow;

    splash.showMessage("Ready!", Qt::AlignBottom | Qt::AlignLeft, Qt::white);
    app.processEvents();

    // Keep splash visible for at least 2 seconds for branding
    QTimer::singleShot(2000, &splash, [&splash, &mainWindow]() {
        mainWindow.show();
        splash.finish(&mainWindow);
    });

    return app.exec();
}
