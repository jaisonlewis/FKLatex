#ifndef FKLATEX_TEXCOMPILER_H
#define FKLATEX_TEXCOMPILER_H

#include <QObject>
#include <QProcess>
#include <QTemporaryDir>

namespace fklatex {

class TeXCompiler : public QObject {
    Q_OBJECT

public:
    enum class Engine { PDFLaTeX, XeLaTeX, LuaLaTeX };

    explicit TeXCompiler(QObject* parent = nullptr);
    ~TeXCompiler() override;

    void setTexDistributionPath(const QString& path);
    QString texDistributionPath() const { return m_texPath; }

    void setEngine(Engine engine);
    Engine engine() const { return m_engine; }

    void compile(const QString& latexSource);
    void compileFile(const QString& texFilePath);
    void cancel();

    bool isRunning() const;

    QByteArray pdfData() const { return m_pdfData; }
    QString logOutput() const { return m_log; }

signals:
    void started();
    void finished(bool success);
    void outputReady(const QByteArray& pdfData);
    void logUpdated(const QString& log);
    void errorOccurred(const QString& error);

private slots:
    void onProcessFinished(int exitCode, QProcess::ExitStatus status);
    void onProcessError(QProcess::ProcessError error);
    void onReadyReadStandardOutput();
    void onReadyReadStandardError();

private:
    QString findTexExecutable(const QString& name) const;

    QProcess* m_process = nullptr;
    QString m_texPath;
    Engine m_engine = Engine::PDFLaTeX;
    QTemporaryDir m_workDir;
    QByteArray m_pdfData;
    QString m_log;
};

} // namespace fklatex

#endif // FKLATEX_TEXCOMPILER_H
