# QuillTranslate · First steps / Erste Schritte

[Deutsch](#deutsch) · 0.1 RC1 · Windows 11 x64 and Linux x86-64

## English

### Your first translation

1. Save your work. In Quillbinder, open **Help → Add-ons and Updates → Install Update or Add-on**. Choose the **.qbpkg** for your system. Leave it packed. This independent test build is unsigned. Only accept the warning for a file you trust. Restart Quillbinder.
2. Install and start [Ollama](https://ollama.com/download). It runs the translator on your computer. Leave it running. Windows offers an installer. On Linux, Ollama's official installation currently requires a terminal and may ask for administrator access. No compilation is required.
3. Choose **Edit → Writing Tools → QuillTranslate** or open the translation tab in the inspector. Use **Window ⇄** to move the same text between these views. Drag the external window to a second screen if you like.
4. Choose **qwen3.5:4b** for 16 GB or **qwen3.5:2b** for 8 GB and click **Download** once. Allow several GB of space per model. The number can restart at zero as the next part downloads. Wait for **Installed**. You can now translate offline with that model.
5. Choose **DE → EN (US)** and type *Er muss nicht gehen.* Click **Translate**. A good result is *He doesn't have to go.* If you get *He mustn't go*, the meaning has changed. **Stop** cancels a long wait.
6. For a manuscript, select a short passage and click **Get selection**. For optional context, tick **Context** first. Check the nearby sentences shown and edit them if necessary. A repeated passage may need manual context. Editing the source clears the context box. For pasted text, enter context after pasting. Leave the checkbox off for the source alone.

### Trying a more powerful computer

**Start small, then compare.** The 2b model is experimental. It once reversed “Könnten Sie mir helfen?” to “May I assist you?” The speaker is asking for help. Even 4b can miss idioms. A larger model cannot replace your judgment.

The number before **b** describes model size. A larger model can help with nuance, but it can also make mistakes. Use these as starting points. You can keep several downloads and switch between them.

| Computer | Try first | When to move up |
|---|---|---|
| Older laptop or unsure | 2b | Stay here if switching between apps feels slow. |
| 16 GB of memory | 4b | Compare it with 2b on a paragraph you know well. |
| 32 GB or a powerful graphics card with enough system memory | 9b | Try this for difficult dialogue. |
| 64 GB or more | 27b | Optional large download. Test a short passage before a longer scene. |

In Windows, find memory under **Settings → System → About → Installed RAM**. On Linux, look under **System Settings → About**. Ollama uses supported graphics cards automatically. Leave the graphics settings alone. The 9b and 27b choices have not been tested here.

**A two-minute comparison.** Copy the first result somewhere safe. Choose the next size in the model menu, click **Download** once, then **Translate** with exactly the same text and settings. The first run may take longer while the model opens. Compare who did what, which words were negated and how the characters sound. Try *She had the car repaired.* The German should mean she arranged the repair (*Sie ließ das Auto reparieren*). *Sie hatte das Auto repariert* says she did it herself.

**If writing feels sluggish**, click **Stop**, choose your previous model and translate again. No second download is needed for an installed model. Try shorter paragraphs. If an error mentions Ollama, check that it is running and that the selected model finished downloading.

### Reviewing a translation

- Select a word or phrase and choose **Explain** or **Alternatives**. Clear any selection in the translation first if you want to examine a source word. To adopt a full alternative, highlight just that sentence in the notes, right-click and choose **Use selection as translation**. This replaces the whole result. Use Ctrl+Z in the result to undo.
- **Check meaning** asks the same model for a second reading. It can miss its own mistakes. Review context, pronouns and *du/Sie* yourself. **Formal** and **Informal** guide the model.
- **Copy** puts the translation on the clipboard. **Insert** uses the current manuscript cursor or replaces the current selection after confirmation. Check the destination first. The output is plain text. Save anything important before closing Quillbinder. RC1 has no persistent translation history.
- Work in short passages. The limit is 3,200 characters including context and, for review, the result. The interface follows the system locale. The add-on sends text to local Ollama on this computer. Use the listed local models and a trusted installation.

## Deutsch

### Die erste Übersetzung

1. Arbeit speichern. In Quillbinder unter **Hilfe** den Bereich für Erweiterungen und Updates öffnen und die Installation eines Updates oder einer Erweiterung wählen. Die passende **.qbpkg** auswählen, ohne sie zu entpacken. Diese unabhängige Testversion ist nicht signiert. Die Warnung nur bei vertrauenswürdiger Quelle bestätigen. Quillbinder neu starten.
2. [Ollama](https://ollama.com/download) installieren, starten und im Hintergrund laufen lassen. Unter Windows gibt es ein Installationsprogramm. Unter Linux erfordert die offizielle Installation derzeit ein Terminal und eventuell Administratorrechte. Sie müssen nichts kompilieren.
3. **QuillTranslate** über die Schreibwerkzeuge im Menü **Bearbeiten** oder im Inspektor öffnen. **Fenster ⇄** wechselt zwischen beiden Ansichten. Das eigene Fenster lässt sich auf einen zweiten Bildschirm ziehen.
4. Bei 16 GB **qwen3.5:4b**, bei 8 GB **qwen3.5:2b** auswählen und einmal **Laden** anklicken. Pro Modell sind mehrere GB Speicherplatz nötig. Beim nächsten Teil des Downloads kann die Anzeige wieder bei null beginnen. Nach **Installiert** funktioniert die Übersetzung mit diesem Modell auch ohne Internet.
5. **DE → EN (US)** wählen, *Er muss nicht gehen.* eingeben und **Übersetzen** anklicken. *He doesn't have to go* gibt den Sinn wieder. *He mustn't go* wäre ein Verbot. Mit **Stopp** lässt sich der Vorgang abbrechen.
6. Für Text aus dem Manuskript eine kurze Passage markieren und **Auswahl holen** anklicken. Wer die Sätze davor und danach einbeziehen möchte, setzt vorher das Häkchen bei **Kontext**. Den angezeigten Ausschnitt prüfen und bei Bedarf ändern. Kommt die Passage mehrfach vor, den Kontext selbst ergänzen. Änderungen am Ausgangstext löschen das Kontextfeld. Bei eingefügtem Text den Kontext daher zuletzt eingeben.

### Mehr Leistung nutzen

**Erst ausprobieren, dann vergleichen.** Das Modell 2b ist experimentell. Im Test wurde aus „Könnten Sie mir helfen?“ ein Hilfsangebot („May I assist you?“). Auch 4b kann Redewendungen übersehen. Prüfen Sie die Aussage selbst.

Die Zahl vor dem **b** gibt die Modellgröße an. Ein größeres Modell kann Feinheiten besser erfassen, macht aber ebenfalls Fehler. Mehrere Modelle können installiert bleiben.

| Computer | Empfehlung zum Ausprobieren |
|---|---|
| Älterer Laptop oder Ausstattung unbekannt | Mit 2b anfangen. |
| 16 GB Arbeitsspeicher | 4b mit 2b vergleichen. |
| 32 GB oder leistungsfähige Grafikkarte mit ausreichend Arbeitsspeicher | 9b an einem schwierigen Dialog ausprobieren. |
| Ab 64 GB | 27b versuchsweise für kurze Abschnitte verwenden. Der Download ist groß. |

Unter Windows steht der Arbeitsspeicher unter **Einstellungen → System → Info → Installierter RAM**. Unter Linux hilft meist **Systemeinstellungen → Info**. Ollama nutzt unterstützte Grafikkarten automatisch. An der Grafikkarte muss nichts umgestellt werden. 9b und 27b wurden hier noch nicht getestet.

**Ein kurzer Vergleich.** Erste Übersetzung kopieren und aufheben. Im Modellmenü die nächste Größe auswählen, einmal **Laden** anklicken und denselben Text mit denselben Einstellungen erneut übersetzen. Der erste Durchgang kann länger dauern. Wer tut was? Stimmen die Verneinungen? Klingt die Figur noch wie vorher? Ein guter Test ist *She had the car repaired.* Richtig wäre *Sie ließ das Auto reparieren.* Bei *Sie hatte das Auto repariert* hätte sie selbst geschraubt.

**Wenn der Computer langsam wird**, auf **Stopp** klicken, das vorige Modell wählen und erneut übersetzen. Bereits geladene Modelle müssen nicht erneut heruntergeladen werden. Kürzere Absätze helfen ebenfalls. Bei einer Fehlermeldung prüfen, ob Ollama läuft und das gewählte Modell fertig geladen ist.

### Übersetzung prüfen

- Einen Ausdruck markieren und **Erklären** oder **Varianten** wählen. Eine Markierung in der Übersetzung hat Vorrang. Um eine Variante zu übernehmen, im Hinweisfeld nur den gewünschten Satz markieren und per Rechtsklick **Auswahl als Übersetzung verwenden** wählen. Das ersetzt das gesamte Ergebnis. Strg+Z im Ergebnis macht es rückgängig.
- **Sinn prüfen** fragt dasselbe Modell erneut. Auch dabei können Fehler unentdeckt bleiben. Kontext, Pronomen und Anrede selbst prüfen. **Formell** und **Informell** geben die gewünschte Anrede vor.
- **Kopieren** legt den Text in die Zwischenablage. **Einfügen** setzt ihn nach Bestätigung an die aktuelle Cursorposition oder ersetzt die aktuelle Markierung im Manuskript. Ziel vorher prüfen. Die Ausgabe ist reiner Text. Vor dem Schließen sichern, da RC1 keinen dauerhaften Verlauf speichert.
- Maximal 3.200 Zeichen einschließlich Kontext und bei der Prüfung auch des Ergebnisses verwenden. Die Oberfläche richtet sich nach der Systemsprache. Der Text geht an Ollama auf diesem Computer. Nur die aufgeführten lokalen Modelle mit einer vertrauenswürdigen Installation verwenden.
