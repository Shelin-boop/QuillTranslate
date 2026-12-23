# QuillTranslate · First steps / Erste Schritte

[Deutsch](#deutsch) · 0.1.1 RC2 · Windows 11 x64 and Linux x86-64

## English

### Your first translation

1. Save your work. In Quillbinder, open **Help → Add-ons and Updates → Install Update or Add-on**. Choose the **.qbpkg** for your system. Leave it packed. This independent test build is unsigned. Only accept the warning for a file you trust. Restart Quillbinder.
2. The translation engine is included. If you tried the previous release, you can quit Ollama. QuillTranslate works on its own. You can leave the old program installed if you use it elsewhere.
3. Choose **Edit → Writing Tools → QuillTranslate** or open the translation tab in the inspector. Use **Window ⇄** to move the same text between these views. Drag the external window to a second screen if you like.
4. Choose **Standard · 4B** for 16 GB of memory or **Compact · 2B** for 8 GB. Click **Download** and confirm once. This saves the language data on your computer (2.65 GB or 2.01 GB respectively). The address **registry.ollama.ai** in the confirmation identifies the file provider. No account or other app is needed. Wait for **Ready**, then translate offline. RC2 keeps its own copy even if you tried RC1.
5. Choose **DE → EN (US)** and type *Er muss nicht gehen.* Click **Translate**. A good result is *He doesn't have to go.* If you get *He mustn't go*, the meaning has changed. **Stop** cancels a long wait.
6. For a manuscript, select a short passage and click **Get selection**. For optional context, tick **Context** first. Check the nearby sentences shown and edit them if necessary. A repeated passage may need manual context. Editing the source clears the context box. For pasted text, enter context after pasting. Leave the checkbox off for the source alone.

### Trying a more powerful computer

**Start small, then compare.** The 2b model is experimental. It once reversed “Könnten Sie mir helfen?” to “May I assist you?” The speaker is asking for help. Even 4b can miss idioms. A larger model cannot replace your judgment.

The number before **b** describes model size. A larger model can help with nuance, but it can also make mistakes. Use these as starting points. You can keep several downloads and switch between them.

| Computer | Try first | When to move up |
|---|---|---|
| Older laptop or unsure | 2b | Stay here if switching between apps feels slow. |
| 16 GB of memory | 4b | Compare it with 2b on a paragraph you know well. |
| 32 GB of memory | 9B | Try this for difficult dialogue. Allow 5.63 GB of disk space. |
| 64 GB or more | 27B | Allow 16.55 GB of disk space. Start with one sentence. |

In Windows, find memory under **Settings → System → About → Installed RAM**. On Linux, look under **System Settings → About**. RC2 uses the computer’s main processor. A more powerful graphics card alone will not speed up this build. The 9B and 27B choices are experimental and untested.

**A two-minute comparison.** Copy the first result somewhere safe. Choose the next size in the model menu, click **Download** once, then **Translate** with exactly the same text and settings. The first run may take longer while the model opens. Compare who did what, which words were negated and how the characters sound. Try *She had the car repaired.* The German should mean she arranged the repair (*Sie ließ das Auto reparieren*). *Sie hatte das Auto repariert* says she did it herself.

**If writing feels sluggish**, click **Stop**, choose your previous model and translate again. No second download is needed for an installed model. Try shorter paragraphs. If a download stops, check your internet connection and free disk space, then click Download again.

### Reviewing a translation

- Select a word or phrase and choose **Explain** or **Alternatives**. Clear any selection in the translation first if you want to examine a source word. To adopt a full alternative, highlight just that sentence in the notes, right-click and choose **Use selection as translation**. This replaces the whole result. Use Ctrl+Z in the result to undo.
- **Check meaning** asks the same model for a second reading. It can miss its own mistakes. Review context, pronouns and *du/Sie* yourself. **Formal** and **Informal** guide the model.
- **Copy** puts the translation on the clipboard. **Insert** uses the current manuscript cursor or replaces the current selection after confirmation. Check the destination first. The output is plain text. Save anything important before closing Quillbinder. RC2 has no persistent translation history.
- Work in short passages. The limit is 3,200 characters including context and, for review, the result. The interface follows the system locale. The model runs on your computer. Only downloading a model requires internet access.

## Deutsch

### Die erste Übersetzung

1. Arbeit speichern. In Quillbinder unter **Hilfe** den Bereich für Erweiterungen und Updates öffnen und die Installation eines Updates oder einer Erweiterung wählen. Die passende **.qbpkg** auswählen, ohne sie zu entpacken. Diese unabhängige Testversion ist nicht signiert. Die Warnung nur bei vertrauenswürdiger Quelle bestätigen. Quillbinder neu starten.
2. Die Übersetzung ist bereits eingebaut. Wer die vorherige Version ausprobiert hat, kann Ollama schließen. QuillTranslate läuft selbstständig. Falls Sie Ollama anderweitig nutzen, können Sie es installiert lassen.
3. **QuillTranslate** über die Schreibwerkzeuge im Menü **Bearbeiten** oder im Inspektor öffnen. **Fenster ⇄** wechselt zwischen beiden Ansichten. Das eigene Fenster lässt sich auf einen zweiten Bildschirm ziehen.
4. Bei 16 GB Arbeitsspeicher **Standard · 4B**, bei 8 GB **Compact · 2B** wählen. **Laden** anklicken und einmal bestätigen. Die Sprachdaten benötigen 2,65 GB bzw. 2,01 GB auf der Festplatte. Die Adresse **registry.ollama.ai** im Hinweis zeigt, woher die Datei kommt. Sie brauchen kein Konto und kein weiteres Programm. Sobald **Bereit** erscheint, funktioniert die Übersetzung offline. RC2 speichert auch nach einem Test mit RC1 eine eigene Kopie.
5. **DE → EN (US)** wählen, *Er muss nicht gehen.* eingeben und **Übersetzen** anklicken. *He doesn't have to go* gibt den Sinn wieder. *He mustn't go* wäre ein Verbot. Mit **Stopp** lässt sich der Vorgang abbrechen.
6. Für Text aus dem Manuskript eine kurze Passage markieren und **Auswahl holen** anklicken. Wer die Sätze davor und danach einbeziehen möchte, setzt vorher das Häkchen bei **Kontext**. Den angezeigten Ausschnitt prüfen und bei Bedarf ändern. Kommt die Passage mehrfach vor, den Kontext selbst ergänzen. Änderungen am Ausgangstext löschen das Kontextfeld. Bei eingefügtem Text den Kontext daher zuletzt eingeben.

### Mehr Leistung nutzen

**Erst ausprobieren, dann vergleichen.** Das Modell 2b ist experimentell. Im Test wurde aus „Könnten Sie mir helfen?“ ein Hilfsangebot („May I assist you?“). Auch 4b kann Redewendungen übersehen. Prüfen Sie die Aussage selbst.

Die Zahl vor dem **b** gibt die Modellgröße an. Ein größeres Modell kann Feinheiten besser erfassen, macht aber ebenfalls Fehler. Mehrere Modelle können installiert bleiben.

| Computer | Empfehlung zum Ausprobieren |
|---|---|
| Älterer Laptop oder Ausstattung unbekannt | Mit 2b anfangen. |
| 16 GB Arbeitsspeicher | 4b mit 2b vergleichen. |
| 32 GB Arbeitsspeicher | 9B an einem schwierigen Dialog ausprobieren. Für den Download 5,63 GB einplanen. |
| Ab 64 GB | 27B mit einem Satz testen. Für den Download 16,55 GB einplanen. |

Unter Windows steht der Arbeitsspeicher unter **Einstellungen → System → Info → Installierter RAM**. Unter Linux hilft meist **Systemeinstellungen → Info**. RC2 nutzt den Hauptprozessor. Eine schnellere Grafikkarte allein bringt hier keinen Vorteil. 9B und 27B sind noch ungetestet.

**Ein kurzer Vergleich.** Erste Übersetzung kopieren und aufheben. Im Modellmenü die nächste Größe auswählen, einmal **Laden** anklicken und denselben Text mit denselben Einstellungen erneut übersetzen. Der erste Durchgang kann länger dauern. Wer tut was? Stimmen die Verneinungen? Klingt die Figur noch wie vorher? Ein guter Test ist *She had the car repaired.* Richtig wäre *Sie ließ das Auto reparieren.* Bei *Sie hatte das Auto repariert* hätte sie selbst geschraubt.

**Wenn der Computer langsam wird**, auf **Stopp** klicken, das vorige Modell wählen und erneut übersetzen. Bereits geladene Modelle müssen nicht erneut heruntergeladen werden. Kürzere Absätze helfen ebenfalls. Bei einem abgebrochenen Download Internetverbindung und freien Speicherplatz prüfen, dann erneut auf Laden klicken.

### Übersetzung prüfen

- Einen Ausdruck markieren und **Erklären** oder **Varianten** wählen. Eine Markierung in der Übersetzung hat Vorrang. Um eine Variante zu übernehmen, im Hinweisfeld nur den gewünschten Satz markieren und per Rechtsklick **Auswahl als Übersetzung verwenden** wählen. Das ersetzt das gesamte Ergebnis. Strg+Z im Ergebnis macht es rückgängig.
- **Sinn prüfen** fragt dasselbe Modell erneut. Auch dabei können Fehler unentdeckt bleiben. Kontext, Pronomen und Anrede selbst prüfen. **Formell** und **Informell** geben die gewünschte Anrede vor.
- **Kopieren** legt den Text in die Zwischenablage. **Einfügen** setzt ihn nach Bestätigung an die aktuelle Cursorposition oder ersetzt die aktuelle Markierung im Manuskript. Ziel vorher prüfen. Die Ausgabe ist reiner Text. Vor dem Schließen sichern, da RC2 keinen dauerhaften Verlauf speichert.
- Maximal 3.200 Zeichen einschließlich Kontext und bei der Prüfung auch des Ergebnisses verwenden. Die Oberfläche richtet sich nach der Systemsprache. Die Übersetzung läuft auf diesem Computer. Eine Internetverbindung ist nur für den Download nötig.
