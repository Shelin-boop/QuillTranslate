#include "ToolApi.h"
#include "local.h"
#include <QtNetwork>
#include <QtWidgets>
using namespace qb::tools;

class Translator final : public QObject,
                         public ToolInterface,
                         public ToolExtension,
                         public ToolLicenses {
  Q_OBJECT
  Q_PLUGIN_METADATA(IID QB_TOOL_IID)
  Q_INTERFACES(
      qb::tools::ToolInterface qb::tools::ToolExtension qb::tools::ToolLicenses)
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
  QThread *worker = nullptr;
  QString result;
  std::atomic_bool stop{false};
  QString reservation;
  bool de = QLocale().language() == QLocale::German;
  QString t(QString en, QString german) const { return de ? german : en; }
  QString tab = "quilltranslate.panel";
  QString cmd = "quilltranslate.open";

public:
  QString licenseText() const override {
    QString text;
    for (const auto key : {"llama", "qwen"}) {
      QFile f(QString(":/quilltranslate/") + key + "-license.txt");
      if (f.open(QIODevice::ReadOnly))
        text += QString(key) + "\n" + QString::fromUtf8(f.readAll()) + "\n";
    }
    return text;
  }
  QString id() const override { return "quilltranslate"; }
  QString name() const override { return "QuillTranslate"; }
  QString version() const override { return "0.1.1"; }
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
  void setHost(ToolHost *h) override { host = h; }
  int openWindows() const override { return window && window->isVisible(); }
  void shutdown() override {
    stop = true;
    if (worker) {
      worker->disconnect(this);
      worker->wait();
      delete worker;
      worker = nullptr;
    }
    if (host && !reservation.isEmpty())
      host->modelUnloaded(reservation);
    reservation.clear();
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
    model = combo({});
    for (const auto &m : models)
      model->addItem(QString::fromUtf8(m.label));
    model->setCurrentIndex(
        qBound(0, host->setting(id(), "localSize", 0).toInt(), 3));
    model->setMinimumWidth(90);
    model->setSizeAdjustPolicy(
        QComboBox::AdjustToMinimumContentsLengthWithIcon);
    button(t("Download", "Laden"), [this] { request("pull"); });
    button("?", [this] {
      QMessageBox::information(
          panel, name(),
          t("The translation engine is included. Download one model here. Try "
            "2B for 8 GB of memory or 4B for 16 GB. Text stays on this "
            "computer.",
            "Die Übersetzung ist eingebaut. Hier einmal ein Modell laden. Bei "
            "8 GB Arbeitsspeicher 2B wählen, bei 16 GB 4B. Der Text bleibt auf "
            "diesem Computer."));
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
      stop = true;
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
    status = new QLabel(
        t("Ready · on this computer", "Bereit · auf diesem Computer"));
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
  void busy(bool on) {
    if (!panel)
      return;
    for (auto c : panel->findChildren<QComboBox *>())
      c->setEnabled(!on);
    context->setReadOnly(on);
    use->setEnabled(!on);
  }
  void download(Model spec, const QString &path, const QString &label) {
    QString size = QString::number(spec.bytes / 1e9, 'f', 2) + " GB";
    if (QStorageInfo(QFileInfo(path).absolutePath()).bytesAvailable() <
        spec.bytes + 50000000) {
      status->setText(t("More free disk space needed. ",
                        "Mehr freier Speicherplatz nötig. ") +
                      size);
      return;
    }
    if (QMessageBox::question(
            panel, name(),
            label + " · " + size + "\n" +
                t("Download Qwen3.5 language data once? The text stays on your "
                  "computer. No other program is needed.",
                  "Sprachdaten für Qwen3.5 einmalig laden? Der Text bleibt auf "
                  "diesem Computer. Kein weiteres Programm nötig.") +
                "\nregistry.ollama.ai · Apache 2.0") != QMessageBox::Yes)
      return;
    auto file = std::make_shared<QSaveFile>(path);
    if (!file->open(QIODevice::WriteOnly)) {
      status->setText(file->errorString());
      return;
    }
    auto hash =
        std::make_shared<QCryptographicHash>(QCryptographicHash::Sha256);
    QNetworkRequest req(QUrl(
        QString("https://registry.ollama.ai/v2/library/qwen3.5/blobs/sha256:") +
        spec.digest));
    req.setTransferTimeout(120000);
    busy(true);
    status->setText(t("Downloading…", "Download läuft…"));
    job = net.get(req);
    job->setReadBufferSize(4 * 1024 * 1024);
    auto reply = job.data();
    auto drain = [reply, file, hash, spec] {
      while (reply->bytesAvailable() > 0) {
        auto chunk = reply->read(1024 * 1024);
        if (chunk.isEmpty() || file->pos() + chunk.size() > spec.bytes ||
            file->write(chunk) != chunk.size())
          return false;
        hash->addData(chunk);
      }
      return true;
    };
    connect(reply, &QNetworkReply::readyRead, this,
            [this, drain, reply, file, spec] {
              if (!drain()) {
                file->cancelWriting();
                reply->abort();
                return;
              }
              if (panel)
                status->setText(
                    QString("%1 %").arg(file->pos() * 100 / spec.bytes));
            });
    connect(reply, &QNetworkReply::finished, this,
            [this, reply, file, hash, drain, spec, label] {
              job = nullptr;
              reply->deleteLater();
              busy(false);
              bool ok = reply->error() == QNetworkReply::NoError && drain() &&
                        file->pos() == spec.bytes &&
                        hash->result().toHex() == spec.digest && file->commit();
              if (!panel)
                return;
              if (ok)
                status->setText(t("Ready · ", "Bereit · ") + label);
              else if (stop)
                status->setText(t("Stopped", "Gestoppt"));
              else
                status->setText(
                    t("Download failed. Retry. ",
                      "Download fehlgeschlagen. Erneut versuchen. ") +
                    (reply->error() ? reply->errorString()
                                    : t("File check failed.",
                                        "Dateiprüfung fehlgeschlagen.")));
            });
  }
  void request(QString mode);
};
void Translator::request(QString mode) {
  if (job || worker || model->currentIndex() < 0)
    return;
  stop = false;
  int index = model->currentIndex();
  auto spec = models[index];
  QString m = model->currentText();
  host->setSetting(id(), "localSize", index);
  QDir dir(host->dataDir(id()));
  if (dir.path() == "." || !dir.mkpath(".")) {
    status->setText(
        t("Cannot open model folder.", "Modellordner nicht verfügbar."));
    return;
  }
  auto path = dir.filePath(QString(spec.digest) + ".gguf");
  if (QFileInfo(path).size() != spec.bytes) {
    download(spec, path, m);
    return;
  }
  auto src = source->toPlainText(), dst = target->toPlainText();
  if (mode == "pull") {
    status->setText(t("Already installed · ", "Bereits installiert · ") + m);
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
  {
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
    QString passage = src;
    if (mode == "translate" && !input["context"].toString().isEmpty()) {
      instruction =
          "Background (never translate this): " + context->toPlainText() +
          "\n" + instruction +
          " Translate only what is inside <source>. Be careful who performs "
          "each action.";
      passage = "<source>" + src + "</source>";
    }
    if (mode != "translate")
      passage = QString::fromUtf8(
          QJsonDocument(input).toJson(QJsonDocument::Compact));
    auto key = id() + ":" + QString::number(index);
    auto decision =
        host->requestModelLoad(key, m, spec.bytes + 768LL * 1024 * 1024, "ram");
    if (!decision.allowed) {
      status->setText(
          decision.reason + " " +
          t("Close other programs or try a smaller model.",
            "Andere Programme schließen oder kleineres Modell wählen."));
      return;
    }
    reservation = key;
    busy(true);
    status->setText(t("Working offline…", "Offline in Arbeit…"));
    QElapsedTimer timer;
    timer.start();
    int threads = qBound(1, host->aiThreads(), 8);
    worker = QThread::create(
        [=] { result = generate(path, instruction, passage, threads, &stop); });
    connect(worker, &QThread::finished, this, [=] {
      auto answer = result;
      result.clear();
      worker->deleteLater();
      worker = nullptr;
      host->modelUnloaded(reservation);
      reservation.clear();
      busy(false);
      if (!panel)
        return;
      if (stop) {
        status->setText(t("Stopped", "Gestoppt"));
        return;
      }
      if (answer.isEmpty()) {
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
      status->setText(m + " · " +
                      QString::number(timer.elapsed() / 1000.0, 'f', 1) + " s");
    });
    worker->start();
  }
}
#include "plugin.moc"
