#include "ToolApi.h"
#include <QtNetwork>
#include <QtWidgets>
using namespace qb::tools;

class Translator final : public QObject,
                         public ToolInterface,
                         public ToolExtension {
  Q_OBJECT
  Q_PLUGIN_METADATA(IID QB_TOOL_IID)
  Q_INTERFACES(qb::tools::ToolInterface qb::tools::ToolExtension)
  ToolHost *host = nullptr;
  QPointer<QWidget> dock, panel;
  QPointer<QDialog> window;
  QPlainTextEdit *source, *target, *notes, *context;
  QComboBox *direction, *tone, *model, *style;
  QCheckBox *use;
  QLabel *status;
  QSplitter *split;
  QNetworkAccessManager net;
  QPointer<QNetworkReply> job;
  bool de = QLocale().language() == QLocale::German;
  QString t(QString en, QString german) const { return de ? german : en; }
  QString tab = "quilltranslate.panel";
  QString cmd = "quilltranslate.open";

public:
  QString id() const override { return "quilltranslate"; }
  QString name() const override { return "QuillTranslate"; }
  QString version() const override { return "0.1.0"; }
  QString optionsPage() const override { return {}; }
  QString optionsTitle() const override { return {}; }
  QString optionsIcon() const override { return {}; }
  OptionsSection *createOptions(QWidget *) override { return nullptr; }
  QMenu *commandMenu(const QString &) override { return nullptr; }
  QList<ToolbarButton> toolbarButtons() const override {
    return {{cmd, "showInspector"}};
  }
  QList<InspectorTab> inspectorTabs() const override {
    return {{tab, "preferences-desktop-locale", name()}};
  }
  QList<Command> commands() const override {
    return {{cmd,
             "QuillTranslate…",
             "edit/writing-tools",
             {},
             "preferences-desktop-locale",
             name()}};
  }
  void setHost(ToolHost *h) override {
    host = h;
    net.setProxy(QNetworkProxy::NoProxy);
  }
  int openWindows() const override { return window && window->isVisible(); }
  void shutdown() override {
    if (job) {
      job->disconnect(this);
      job->abort();
      job->deleteLater();
      job = nullptr;
    }
    if (panel)
      delete panel.data();
    delete window.data();
    host = nullptr;
  }
  QWidget *createInspectorTab(const QString &, QWidget *parent) override {
    dock = new QWidget(parent);
    auto l = new QVBoxLayout(dock);
    l->setContentsMargins(0, 0, 0, 0);
    auto show =
        new QPushButton(t("Return to inspector", "Im Inspektor anzeigen"));
    l->addWidget(show);
    connect(show, &QPushButton::clicked, this, [this] { attach(); });
    if (!panel) {
      make();
      attach();
    } else
      show->show();
    return dock;
  }
  void attach() {
    if (!dock)
      return;
    dock->layout()->itemAt(0)->widget()->hide();
    dock->layout()->addWidget(panel);
    split->setOrientation(Qt::Vertical);
    panel->show();
    if (window)
      window->hide();
  }
  void run(const QString &) override {
    if (!window) {
      window = new QDialog(host->window(),
                           Qt::Window | Qt::WindowMinMaxButtonsHint |
                               Qt::WindowCloseButtonHint | Qt::WindowTitleHint);
      window->setWindowTitle(name());
      window->resize(900, 620);
      new QVBoxLayout(window);
      window->restoreGeometry(host->setting(id(), "geometry").toByteArray());
      connect(window, &QDialog::finished, this, [this] {
        if (host && window)
          host->setSetting(id(), "geometry", window->saveGeometry());
        if (panel)
          attach();
      });
    }
    if (!panel)
      make();
    window->layout()->addWidget(panel);
    if (dock)
      dock->layout()->itemAt(0)->widget()->show();
    split->setOrientation(Qt::Horizontal);
    panel->show();
    window->show();
    window->raise();
    window->activateWindow();
  }

private:
  void make() {
    panel = new QWidget;
    auto layout = new QVBoxLayout(panel);
    layout->setContentsMargins(4, 4, 4, 4);
    QHBoxLayout *row;
    auto line = [&] {
      row = new QHBoxLayout;
      layout->addLayout(row);
    };
    auto button = [&](QString text, auto fn) {
      auto b = new QPushButton(text);
      row->addWidget(b);
      connect(b, &QPushButton::clicked, panel, fn);
      return b;
    };
    auto combo = [&](QStringList items) {
      auto c = new QComboBox;
      c->addItems(items);
      row->addWidget(c, 1);
      return c;
    };
    line();
    direction = combo({"DE → EN (US)", "EN (US) → DE"});
    button("⇄", [this] {
      auto s = source->toPlainText();
      source->setPlainText(target->toPlainText());
      target->setPlainText(s);
      direction->setCurrentIndex(1 - direction->currentIndex());
      context->clear();
    });
    button(t("Window ⇄", "Fenster ⇄"), [this] {
      if (openWindows() && dock) {
        window->close();
        host->showInspectorTab(tab);
      } else
        run(cmd);
    });
    line();
    tone = combo({t("Automatic", "Automatisch"), t("Formal", "Formell"),
                  t("Informal", "Informell")});
    style = combo({t("Faithful", "Originalnah"), t("Literary", "Literarisch"),
                   t("Natural", "Natürlich"), t("Literal", "Wörtlich")});
    line();
    model = combo({"qwen3.5:2b", "qwen3.5:4b", "qwen3.5:9b", "qwen3.5:27b"});
    model->setEditable(false);
    model->setCurrentText(
        host->setting(id(), "model", "qwen3.5:2b").toString());
    model->setMinimumWidth(90);
    model->setSizeAdjustPolicy(
        QComboBox::AdjustToMinimumContentsLengthWithIcon);
    button(t("Download", "Laden"), [this] { request("pull"); });
    button("?", [this] {
      QMessageBox::information(
          panel, name(),
          t("Install and open Ollama from ollama.com/download. Start with 2b. "
            "Try 4b on 16 GB or 9b on 32 GB. Download once per model. Keep "
            "Ollama running. Only use local models.",
            "Ollama von ollama.com/download installieren und starten. Mit 2b "
            "beginnen. Bei 16 GB 4b, bei 32 GB 9b testen. Jedes Modell einmal "
            "laden. Ollama geöffnet lassen. Nur lokale Modelle verwenden."));
    });
    line();
    button(t("Get selection", "Auswahl holen"), [this] { selection(); });
    use = new QCheckBox(t("Context", "Kontext"));
    row->addWidget(use);
    context = new QPlainTextEdit;
    context->setPlaceholderText(
        t("Optional nearby sentences", "Optionale Sätze aus der Umgebung"));
    context->setMaximumHeight(80);
    context->hide();
    layout->addWidget(context);
    connect(use, &QCheckBox::toggled, context, &QWidget::setVisible);
    split = new QSplitter(Qt::Vertical);
    layout->addWidget(split, 3);
    source = new QPlainTextEdit(split);
    target = new QPlainTextEdit(split);
    source->setPlaceholderText(
        t("Type or paste text here", "Text eingeben oder einfügen"));
    target->setPlaceholderText(
        t("Translation · editable", "Übersetzung · bearbeitbar"));
    line();
    button(t("Translate", "Übersetzen"), [this] { request("translate"); });
    button(t("Stop", "Stopp"), [this] {
      if (job)
        job->abort();
    });
    button(t("Copy", "Kopieren"), [this] {
      if (!target->toPlainText().isEmpty())
        QApplication::clipboard()->setText(target->toPlainText());
    });
    button(t("Insert", "Einfügen"), [this] {
      auto s = target->toPlainText();
      if (s.isEmpty() || !host->canInsertText())
        return;
      auto selection = host->selectedText();
      if (QMessageBox::question(
              panel, name(),
              selection.isEmpty()
                  ? t("Insert at cursor?", "Am Cursor einfügen?")
                  : t("Replace current selection?\n",
                      "Aktuelle Auswahl ersetzen?\n") +
                        selection.left(120)) == QMessageBox::Yes &&
          host->selectedText() == selection)
        host->insertText(s);
    });
    line();
    button(t("Alternatives", "Varianten"), [this] { request("alternatives"); });
    button(t("Explain", "Erklären"), [this] { request("explain"); });
    button(t("Check meaning", "Sinn prüfen"), [this] { request("check"); });
    notes = new QPlainTextEdit;
    notes->setReadOnly(true);
    notes->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(notes, &QWidget::customContextMenuRequested, panel,
            [this](QPoint pos) {
              QScopedPointer<QMenu> menu(notes->createStandardContextMenu());
              auto text = notes->textCursor().selectedText();
              if (!text.isEmpty())
                menu->addAction(t("Use selection as translation",
                                  "Auswahl als Übersetzung verwenden"),
                                panel, [this, text] {
                                  target->selectAll();
                                  target->insertPlainText(text);
                                });
              menu->exec(notes->mapToGlobal(pos));
            });
    notes->setPlaceholderText(t(
        "Select a word or phrase, then choose Explain or Alternatives.",
        "Wort oder Ausdruck markieren, dann Erklären oder Varianten wählen."));
    layout->addWidget(notes, 1);
    status = new QLabel(t("Ready · local Ollama", "Bereit · lokales Ollama"));
    status->setWordWrap(true);
    layout->addWidget(status);
    connect(source, &QPlainTextEdit::textChanged, panel, [this] {
      notes->clear();
      context->clear();
      if (!target->toPlainText().isEmpty())
        status->setText(t("Source changed · review translation",
                          "Vorlage geändert · Übersetzung prüfen"));
    });
  }
  void selection() {
    QString s = host->selectedText();
    s.replace(QChar::ParagraphSeparator, '\n');
    if (s.trimmed().isEmpty()) {
      status->setText(t("Select manuscript text first.",
                        "Zuerst Text im Manuskript markieren."));
      return;
    }
    source->setPlainText(s);
    context->clear();
    if (!use->isChecked())
      return;
    QString doc;
    for (auto d : host->documents(Scope::Document))
      doc += d.text + "\n";
    auto i = doc.indexOf(s);
    if (i < 0 || doc.lastIndexOf(s) != i) {
      status->setText(t("No unique match. Add context manually.",
                        "Keine eindeutige Stelle. Kontext selbst eingeben."));
      return;
    }
    QTextBoundaryFinder f(QTextBoundaryFinder::Sentence, doc);
    f.setPosition(i);
    for (int n = 0; n < 2 && f.position() > 0; n++)
      f.toPreviousBoundary();
    auto start = qMax(qsizetype(0), f.position());
    f.setPosition(i + s.size());
    for (int n = 0; n < 2 && f.position() < doc.size(); n++)
      f.toNextBoundary();
    context->setPlainText(
        doc.mid(start, i - start).right(600) + " […] " +
        doc.mid(i + s.size(), f.position() - i - s.size()).left(600));
  }
  void request(QString mode);
};
void Translator::request(QString mode) {
  if (job)
    return;
  const auto m = model->currentText().trimmed();
  if (model->findText(m, Qt::MatchExactly) < 0)
    return;
  const bool pull = mode == "pull";
  auto src = source->toPlainText(), dst = target->toPlainText();
  if (pull) {
    if (QMessageBox::question(
            panel, name(),
            t("Download from Ollama over the internet? Several GB.",
              "Über das Internet von Ollama laden? Mehrere GB.") +
                "\n" + m) != QMessageBox::Yes)
      return;
  } else if (src.trimmed().isEmpty() ||
             (mode == "check" && dst.trimmed().isEmpty()) ||
             src.size() + context->toPlainText().size() +
                     (mode == "translate" ? 0 : dst.size()) >
                 3200) {
    status->setText(t("Provide text, up to 3200 characters combined. Review "
                      "needs a translation.",
                      "Text eingeben, zusammen bis 3200 Zeichen. Prüfung "
                      "braucht eine Übersetzung."));
    return;
  }
  host->setSetting(id(), "model", m);
  QJsonObject data{{"model", m}, {"stream", pull}};
  if (!pull) {
    QString language =
        direction->currentIndex() ? "German" : "American English";
    QString feedback = de ? "German" : "English";
    QString instruction =
        QString("Translate from ") +
        (direction->currentIndex() ? "American English" : "German") + " to " +
        language +
        ". Return ONLY the translation of the user message, without "
        "commentary. Preserve meaning, pronouns, voice and profanity. "
        "Register: " +
        QStringList{"automatic", "formal (Sie in German)",
                    "informal (du in German)"}[tone->currentIndex()] +
        ". Style: " +
        QStringList{"faithful", "literary", "natural",
                    "literal"}[style->currentIndex()] +
        ".";
    QJsonObject input{{"source", src}};
    if (use->isChecked())
      input["context"] = context->toPlainText();
    if (mode != "translate") {
      auto phrase = target->textCursor().selectedText();
      if (phrase.isEmpty())
        phrase = source->textCursor().selectedText();
      input["focus"] = phrase;
      input["translation"] = dst;
      if (mode == "check")
        instruction = "Compare source and translation. Flag changed meaning, "
                      "omissions or additions and suggest corrections in " +
                      feedback + ".";
      if (mode == "explain")
        instruction = "Explain the focus or passage in context, briefly in " +
                      feedback + ". Give usage and nuance.";
      if (mode == "alternatives")
        instruction = "Give three alternative translations into " + language +
                      " of the passage varying the focused expression. Briefly "
                      "explain the differences in " +
                      feedback + ".";
    }
    data["think"] = false;
    data["options"] =
        QJsonObject{{"num_ctx", 4096},
                    {"num_predict", 1400},
                    {"temperature", mode == "alternatives" ? 0.6 : 0.15}};
    QString passage = src;
    if (mode == "translate" && !input["context"].toString().isEmpty()) {
      instruction =
          "Background (never translate this): " + context->toPlainText() +
          "\n" + instruction +
          " Translate only what is inside <source>. Be careful who performs "
          "each action.";
      passage = "<source>" + src + "</source>";
    }
    data["messages"] = QJsonArray{
        QJsonObject{{"role", "system"}, {"content", instruction}},
        QJsonObject{
            {"role", "user"},
            {"content", mode == "translate"
                            ? passage
                            : QString::fromUtf8(QJsonDocument(input).toJson(
                                  QJsonDocument::Compact))}}};
    data["keep_alive"] = "2m";
  }
  QNetworkRequest req(
      QUrl(QString("http://127.0.0.1:11434/api/") + (pull ? "pull" : "chat")));
  req.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                   QNetworkRequest::ManualRedirectPolicy);
  req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
  req.setTransferTimeout(600000);
  for (auto c : panel->findChildren<QComboBox *>())
    c->setEnabled(false);
  context->setReadOnly(true);
  use->setEnabled(false);
  job = net.post(req, QJsonDocument(data).toJson());
  status->setText(t("Working…", "In Arbeit…"));
  if (pull)
    connect(job, &QNetworkReply::readyRead, this, [this] {
      while (job && job->canReadLine()) {
        auto obj = QJsonDocument::fromJson(job->readLine()).object();
        job->setProperty("result",
                         obj["error"].toString(obj["status"].toString()));
        double total = obj["total"].toDouble();
        status->setText(total > 0
                            ? QString("%1 %").arg(int(
                                  100 * obj["completed"].toDouble() / total))
                            : job->property("result").toString().left(120));
      }
    });
  connect(job, &QNetworkReply::finished, this, [=] {
    auto reply = job.data();
    job = nullptr;
    reply->deleteLater();
    if (!panel)
      return;
    for (auto c : panel->findChildren<QComboBox *>())
      c->setEnabled(true);
    context->setReadOnly(false);
    use->setEnabled(true);
    if (reply->error() == QNetworkReply::OperationCanceledError) {
      status->setText(t("Stopped", "Gestoppt"));
      return;
    }
    auto obj = QJsonDocument::fromJson(reply->readAll()).object();
    if (reply->error() != QNetworkReply::NoError) {
      status->setText(t("Start Ollama and download the selected model. ",
                        "Ollama starten und Modell laden. ") +
                      obj["error"].toString(reply->errorString()).left(160));
      return;
    }
    if (pull) {
      auto result = reply->property("result").toString();
      status->setText(result == "success" ? t("Installed ", "Installiert ") + m
                                          : result.left(120));
      return;
    }
    QString answer = obj["message"].toObject()["content"].toString().trimmed();
    if (answer.isEmpty() || obj["done_reason"] == "length") {
      status->setText(t("Incomplete. Try less text.",
                        "Unvollständig. Kürzeren Text versuchen."));
      return;
    }
    if (source->toPlainText() != src || target->toPlainText() != dst) {
      status->setText(
          t("Text changed. Retry.", "Text geändert. Erneut versuchen."));
      return;
    }
    if (mode == "translate") {
      if (answer.startsWith("<source>") && answer.endsWith("</source>"))
        answer = answer.mid(8, answer.size() - 17).trimmed();
      if (answer.isEmpty() ||
          (use->isChecked() &&
           (answer.contains("[…]") || answer.contains("[...]")) &&
           !src.contains("[…]") && !src.contains("[...]"))) {
        status->setText(
            t("Possible extra context. Try again without context.",
              "Möglicher Zusatztext. Ohne Kontext erneut versuchen."));
        return;
      }
      target->selectAll();
      target->insertPlainText(answer);
      notes->clear();
    } else
      notes->setPlainText(answer);
    status->setText(
        m + " · " +
        QString::number(obj["total_duration"].toDouble() / 1e9, 'f', 1) + " s");
  });
}
#include "plugin.moc"
