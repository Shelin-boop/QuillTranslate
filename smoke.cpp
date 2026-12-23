#include "ToolApi.h"
#include <QtWidgets>
using namespace qb::tools;
struct Host : ToolHost {
  int apiVersion() const override { return {}; }
  QString appName() const override { return {}; }
  QString appVersion() const override { return {}; }
  QWidget *window() const override { return {}; }
  QStringList contentDirs(const QString &kind) const override { return {}; }
  QString dataDir(const QString &toolId) const override {
    return qEnvironmentVariable("QT_MODEL_DIR");
  }
  QVariant setting(const QString &toolId, const QString &key,
                   const QVariant &def = QVariant()) const override {
    return key == "localSize"
               ? QVariant(qEnvironmentVariableIntValue("QT_MODEL_INDEX"))
               : def;
  }
  void setSetting(const QString &toolId, const QString &key,
                  const QVariant &value) override {}
  bool hasProject() const override { return {}; }
  QString projectTitle() const override { return {}; }
  bool canInsertText() const override { return {}; }
  bool insertText(const QString &text) override { return {}; }
  QString selectedText() const override { return "Er muss nicht gehen."; }
  QList<TextDocument> documents(Scope scope) const override { return {}; }
  int countWords(const QString &text) const override { return {}; }
  void showDocument(const QString &id) override {}
  void searchProject(const QString &text) override {}
  QList<ProjectInfo> openProjects() override { return {}; }
  bool sendToProject(const QString &key, const SendRequest &request,
                     QString *error) override {
    return {};
  }
  QString commandLine(const QString &commandKey) const override { return {}; }
  QObject *events() const override { return {}; }
  void showInspectorTab(const QString &key) override {}
  void setCommandState(const QString &commandKey, bool checked,
                       const QString &icon, const QString &toolTip) override {}
  void showOptions(const QString &toolId) override {}
  void showMessage(const QString &text, int milliseconds) override {}
  int aiThreads() const override { return 3; }
  void modelMessage(bool on) override {}
  void keepRunning(const QString &reason, bool on) override {}
  void lowerThreadPriority() override {}
  ModelDecision requestModelLoad(const QString &id, const QString &displayName,
                                 qint64 bytes, const QString &where) override {
    return {};
  }
  void modelLoaded(const QString &id) override {}
  void modelUsed(const QString &id) override {}
  void modelUnloaded(const QString &id) override {}
  void reportDeviceMemory(const QString &where, qint64 total,
                          qint64 available) override {}
};
int main(int argc, char **argv) {
  QLocale::setDefault(QLocale::English);
  QApplication app(argc, argv);
  QPluginLoader lib(QString::fromLocal8Bit(argv[1]));
  auto obj = lib.instance();
  auto tool = qobject_cast<ToolInterface *>(obj);
  auto ext = qobject_cast<ToolExtension *>(obj);
  if (!tool || !ext) {
    qWarning() << lib.errorString();
    return 1;
  }
  Host host;
  QWidget parent;
  tool->setHost(&host);
  auto panel = ext->createInspectorTab(ext->inspectorTabs()[0].key, &parent);
  auto click = [&](QString label) {
    for (auto b : panel->findChildren<QPushButton *>())
      if (b->text() == label) {
        b->click();
        return true;
      }
    return false;
  };
  if (!click("Get selection"))
    return 2;
  auto split = panel->findChild<QSplitter *>();
  auto source = qobject_cast<QPlainTextEdit *>(split->widget(0));
  auto out = qobject_cast<QPlainTextEdit *>(split->widget(1));
  if (source->toPlainText() != host.selectedText())
    return 3;
  tool->run(tool->commands()[0].key);
  if (!tool->openWindows() || split->orientation() != Qt::Horizontal)
    return 4;
  split->window()->close();
  if (tool->openWindows() || split->orientation() != Qt::Vertical ||
      source->toPlainText() != host.selectedText())
    return 5;
  if (qEnvironmentVariableIsSet("QT_DOWNLOAD_TEST")) {
    app.setQuitOnLastWindowClosed(false);
    QTimer::singleShot(100, &app, [] {
      if (auto box =
              qobject_cast<QMessageBox *>(QApplication::activeModalWidget()))
        box->button(QMessageBox::Yes)->click();
    });
    if (!click("Download"))
      return 8;
    QTimer monitor;
    QObject::connect(&monitor, &QTimer::timeout, &app, [&] {
      for (auto label : panel->findChildren<QLabel *>()) {
        auto msg = label->text();
        qInfo() << msg;
        if (msg.contains("failed") || msg.startsWith("Ready") ||
            msg.contains("needed"))
          app.quit();
      }
    });
    monitor.start(3000);
    QTimer::singleShot(600000, &app, &QCoreApplication::quit);
    app.exec();
    if (QDir(host.dataDir("")).entryList({"*.gguf"}, QDir::Files).isEmpty())
      return 9;
  }
  if (qEnvironmentVariableIsSet("QT_REAL_TEST")) {
    if (!click("Translate"))
      return 6;
    QTimer::singleShot(150000, &app, &QCoreApplication::quit);
    QObject::connect(out, &QPlainTextEdit::textChanged, &app,
                     &QCoreApplication::quit);
    app.setQuitOnLastWindowClosed(false);
    app.exec();
    qInfo() << out->toPlainText();
    if (out->toPlainText().isEmpty())
      return 7;
  }
  tool->shutdown();
  return 0;
}
