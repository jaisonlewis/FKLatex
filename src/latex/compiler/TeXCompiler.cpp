#include "TeXCompiler.h"
#include <QFile>
#include <QDir>
#include <QCoreApplication>

namespace fklatex {

TeXCompiler::TeXCompiler(QObject* parent)
    : QObject(parent)
{
}

TeXCompiler::~TeXCompiler() {
    cancel();
}

void TeXCompiler::setTexDistributionPath(const QString& path) {
    m_texPath = path;
}

void TeXCompiler::setEngine(Engine engine) {
    m_engine = engine;
}

bool TeXCompiler::isRunning() const {
    return m_process && m_process->state() == QProcess::Running;
}

void TeXCompiler::compile(const QString& latexSource) {
    if (isRunning()) {
        emit errorOccurred(tr("Compilation already in progress"));
        return;
    }

    // Create temp directory
    m_workDir = QTemporaryDir();
    if (!m_workDir.isValid()) {
        emit errorOccurred(tr("Failed to create temporary directory"));
        return;
    }

    // Write source
    QString texFile = m_workDir.filePath("document.tex");
    QFile file(texFile);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit errorOccurred(tr("Failed to write temporary file"));
        return;
    }
    file.write(latexSource.toUtf8());
    file.close();

    compileFile(texFile);
}

void TeXCompiler::compileFile(const QString& texFilePath) {
    QString engineName;
    switch (m_engine) {
        case Engine::XeLaTeX: engineName = "xelatex"; break;
        case Engine::LuaLaTeX: engineName = "lualatex"; break;
        default: engineName = "pdflatex"; break;
    }

    QString texExe = findTexExecutable(engineName);
    if (texExe.isEmpty()) {
        emit errorOccurred(tr("TeX engine not found: %1").arg(engineName));
        return;
    }

    m_process = new QProcess(this);
    m_process->setWorkingDirectory(QFileInfo(texFilePath).absolutePath());

    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &TeXCompiler::onProcessFinished);
    connect(m_process, &QProcess::errorOccurred,
            this, &TeXCompiler::onProcessError);
    connect(m_process, &QProcess::readyReadStandardOutput,
            this, &TeXCompiler::onReadyReadStandardOutput);
    connect(m_process, &QProcess::readyReadStandardError,
            this, &TeXCompiler::onReadyReadStandardError);

    QStringList args;
    args << "-interaction=nonstopmode";
    args << "-halt-on-error";
    args << texFilePath;

    emit started();
    m_process->start(texExe, args);
}

void TeXCompiler::cancel() {
    if (m_process) {
        m_process->kill();
        m_process->deleteLater();
        m_process = nullptr;
    }
}

QString TeXCompiler::findTexExecutable(const QString& name) const {
    // Check bundled TeX first
    if (!m_texPath.isEmpty()) {
        QString bundled = m_texPath + "/bin/";
#ifdef Q_OS_WIN
        bundled += "windows/" + name + ".exe";
#else
        bundled += "x86_64-linux/" + name;
#endif
        if (QFile::exists(bundled)) {
            return bundled;
        }
    }

    // Fall back to system PATH
#ifdef Q_OS_WIN
    return name + ".exe";
#else
    return name;
#endif
}

void TeXCompiler::onProcessFinished(int exitCode, QProcess::ExitStatus status) {
    bool success = (status == QProcess::NormalExit && exitCode == 0);

    if (success) {
        // Read PDF output
        QString pdfPath = m_workDir.filePath("document.pdf");
        QFile pdfFile(pdfPath);
        if (pdfFile.open(QIODevice::ReadOnly)) {
            m_pdfData = pdfFile.readAll();
            emit outputReady(m_pdfData);
        }
    }

    emit finished(success);

    m_process->deleteLater();
    m_process = nullptr;
}

void TeXCompiler::onProcessError(QProcess::ProcessError error) {
    QString msg;
    switch (error) {
        case QProcess::FailedToStart:
            msg = tr("Failed to start TeX compiler");
            break;
        case QProcess::Crashed:
            msg = tr("TeX compiler crashed");
            break;
        default:
            msg = tr("TeX compiler error");
            break;
    }
    emit errorOccurred(msg);
}

void TeXCompiler::onReadyReadStandardOutput() {
    QString output = QString::fromUtf8(m_process->readAllStandardOutput());
    m_log += output;
    emit logUpdated(m_log);
}

void TeXCompiler::onReadyReadStandardError() {
    QString output = QString::fromUtf8(m_process->readAllStandardError());
    m_log += output;
    emit logUpdated(m_log);
}

} // namespace fklatex
