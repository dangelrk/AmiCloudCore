# Wunschliste

Ideen für AmiCloud, AmiOwnCloud, AmiVCS und AmiDevIDE, die noch **nicht**
beauftragt sind. Wird eine davon angegangen, wandert sie in einen Plan und
nach Abschluss in die Versionsgeschichte. Offene Fehler und Pflichtpunkte
stehen in der [ToDo-Liste](TODO.md).

Aufwand grob: **S** = ein Abend, **M** = einige Tage, **L** = größeres Vorhaben.

## Übergreifend

- **Programme lokalisieren (locale.library).** Kataloge (`.cd`/`.ct`,
  CatComp-Format) für alle Amiga-Programme, Englisch als eingebaute
  Sprache oder Deutsch als eingebaute Sprache mit englischem Katalog;
  PC-Programme über Qt Linguist. Danach öffnen die Hilfe-Menüs das Handbuch
  in der Sprache der Locale, und die Installer-Texte werden zweisprachig.
  Aufwand L. Voraussetzung: englische Handbücher (seit 0.12).
- **Englische Installations- und Bauanleitungen** (`docs/INSTALL.md`,
  `docs/BUILD.md`, `AmiDevIDE/INSTALL.md`). Aufwand M.
- **Englische Website** (planet-rk.de/ami/) mit den englischen Handbüchern.
  Aufwand M.
- **CI mit GitHub Actions**: Toolchain bauen (zwischengespeichert), alle
  Projekte für Amiga und PC bauen, `check-guide`, AmiDevIDE-ctest auf
  macOS, Linux und Windows, `server-test` mit MariaDB im Container.
  Entlastet jedes Release. Aufwand M.
  Stand 23.12.2026: zurückgestellt; Linux wird zuerst lokal gebaut und
  getestet ([PC-ENTWICKLUNG.md](PC-ENTWICKLUNG.md)). Für öffentliche Repos
  sind die Standard-Runner kostenlos. Danach möglich: Bau bei jedem Push,
  beim Release-Tag AppImages (Qt) und `.tar.gz` (Kommandozeile). Vorlage für
  einen Ubuntu-Bau mit Qt 6: `.github/workflows/build.yml` in Thumbarium
  (baut und testet nur, erzeugt keine Pakete).

## AmiCloud / AmiOwnCloud

- **Selektiver Abgleich und Ausschlussmuster** (`.syncignore`, z. B.
  `#?.info`, `#?.bak`, `T/`). Aufwand M.
- **Bandbreitenbegrenzung und Fortsetzen abgebrochener Übertragungen**
  (HTTP-Range beim Download, Chunked Upload beim Server bzw. WebDAV-Chunking
  bei Nextcloud). Aufwand M–L.
- **ARexx-Port für die Commodities** (`AmiCloudSync`, `AmiOwnCloudSync`):
  Abgleich anstoßen, Status abfragen, aus Skripten oder Directory Opus.
  Aufwand S–M.
- **Freigabelinks vom Amiga aus**: öffentliche Links anlegen und in die
  Zwischenablage legen, als Menüpunkt im Commander und als Befehl
  (`amicloud share`). AmiCloud-Server kann Links schon (ADR 05). Aufwand M.

## AmiVCS

- **Annotierte Tags** (mit Nachricht, Autor, Datum): neuer Objekttyp in
  Client, Pack-Format und Server (`ObjectDecoder.php`). Leichte Tags gibt
  es ab 0.13. Aufwand M.
- **Pull-Requests bzw. Merge-Anfragen in der WebUI**: Branch-Vergleich,
  Kommentare, Zusammenführen ohne Konflikte auf dem Server. Aufwand L.
- **Flaches Klonen** (nur der neueste Stand ohne Historie) für Amigas mit
  kleiner Platte. Aufwand M.
- **Umbenennungserkennung** für `log --follow` und Blame. Aufwand M.

## AmiDevIDE

- **`amivcs` im Bootstrap mitbauen** und nach `toolchain/bin` legen, statt
  den Pfad von Hand einzutragen. AmiVCS ist inzwischen öffentlich.
  Aufwand S.
- **Blame in der IDE** (Qt und MUI): Randspalte mit Commit und Autor je
  Zeile über `amivcs blame --porcelain-out`. Aufwand M. Voraussetzung:
  AmiVCS 0.13.
- **Debugging im Emulator**: Haltepunkte und Einzelschritt aus der IDE,
  z. B. über den GDB-Stub von FS-UAE bzw. Amiberry oder einen kleinen
  Remote-Debugger auf dem Amiga. Aufwand L.
- **Vorlage für einen Handler / ein Dateisystem** (DOS-Pakete, Mountlist).
  Fehleranfällig, braucht einen eigenen Test im Emulator. Aufwand M.
