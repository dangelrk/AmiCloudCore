# Plan: Release 0.12 / IDE 0.7 und danach Tags, Blame, Projektvorlagen

Stand 13.12.2026, Fassung 2 (Befunde der Prüfung durch einen Subagenten eingearbeitet, siehe Abschnitt „Änderungen in Fassung 2“ am Ende; sie gehen den Abschnitten davor vor). Auftrag des Nutzers: Punkte 1, 3 und 16 der
Ideenliste, danach 4, 5 und 13, der Rest in eine Wunschliste.

**Entscheidungen des Nutzers (13.12.2026):**

- Die Programme selbst werden **später** lokalisiert (locale.library,
  Kataloge). Jetzt nur Dokumentation und Installer.
- ReadMes (Schublade und Aminet) sind **zweisprachig**, wie bei vielen
  Amiga-Programmen: erst Englisch, dann Deutsch, in einer Datei.
- AmigaGuide-Handbücher als **zwei Dateien** (deutsch, englisch).
- Der **Installer stellt die Sprache zur Wahl**.

**Arbeitsweise:** lokale Commits je Arbeitspaket auf `main` und lokale
Tags. **Push, GitHub-Releases, Aminet-Upload und Website-Upload nur nach
ausdrücklichem OK des Nutzers.** Den Test im Emulator (Abschnitt 4 der
Release-Checkliste, amiagent-MCP) gibt es in dieser Sitzung nicht. Er
bleibt beim Nutzer oder entfällt mit Hinweis.

---

## Teil A – Release 0.12 (AmiCloud, AmiOwnCloud, AmiVCS) und IDE 0.7

Reihenfolge: A3 (Aufräumen) → A16 (Englisch) → A1 (Release). So stecken
die englischen Handbücher schon im Release.

### A3. Gemeinsame TODO-Liste und Wunschliste

- Neu: `AmiCloudCore/docs/TODO.md`, die **eine** Liste offener Punkte für
  Core, AmiCloud, AmiOwnCloud und AmiVCS. Abschnitte je Projekt, Abschnitt
  „Erledigt“. Inhalt heute:
  - Zeitzone AmiOwnCloud → **Erledigt** (Code geprüft:
    `amiowncloud-sync` main.c:125, `amiowncloud-sync-cx` main.c:158,
    Feld GMT-Offset in `amiowncloud-prefs`). Offen bleibt nur die Prüfung
    auf dem Amiga (zweiter Abgleich überträgt nichts), als Testpunkt.
  - Aus RELEASE.md §7: make-Ziel für AmiSuite, OS 3.1/3.9 und echte
    Hardware ungetestet.
- `AmiCloud/TODO.md` und `AmiOwnCloud/TODO.md` werden zu einem Verweis
  (zwei Zeilen) auf die Liste im Core (Link auf GitHub), damit alte
  Links nicht ins Leere zeigen.
- AmiDevIDE nutzt den Core nicht. Es bekommt **keine** eigene TODO-Datei.
  Seine offenen Punkte stehen im Abschnitt AmiDevIDE der Liste im Core,
  ein Satz in `AmiDevIDE/README.md` verweist darauf.
- Neu: `AmiCloudCore/docs/WUNSCHLISTE.md` mit den nicht beauftragten
  Ideen (2, 6–12, 14, 15 aus der Ideenliste, dazu Lokalisierung der
  Programme, englische Website, Blame in der IDE, annotierte Tags,
  Handler-Vorlage). Je Punkt: Nutzen, grober Aufwand, Abhängigkeiten.
- RELEASE.md korrigieren: §3 nennt noch `~/Dev/alt/amiga` als Toolchain.
  Seit 0.11 wird mit `~/Dev/AmiDevIDE/toolchain` gebaut
  (`VBCC=…/toolchain VC_CONFIG=…/toolchain/config/aos68k`). Die
  englischen Handbücher kommen in §1 (Versionszeilen) und in eine neue
  Pflichtzeile „englisches Handbuch nachziehen“.

### A16. Englische Dokumentation

**Was übersetzt wird:**

| Datei | Neu |
|---|---|
| `AmiCloud/docs/user/AmiCloud.guide` | `AmiCloud_english.guide` |
| `AmiCloud/docs/user/AmiCloud-Handbuch.html` | `AmiCloud-Manual.html` |
| `AmiOwnCloud/docs/user/AmiOwnCloud.guide` | `AmiOwnCloud_english.guide` |
| `AmiOwnCloud/docs/user/AmiOwnCloud-Handbuch.html` | `AmiOwnCloud-Manual.html` |
| `AmiVCS/docs/user/AmiVCS.guide` | `AmiVCS_english.guide` |
| `AmiVCS/docs/user/AmiVCS-Handbuch.html` | `AmiVCS-Manual.html` |
| `AmiDevIDE/ide/amiga/AmigaIDE.guide` | `AmigaIDE_english.guide` |
| `*/install/amiga/ReadMe` (4×) | zweisprachig in derselben Datei |
| `*/install/amiga/aminet.readme` (4×) | Englisch bleibt, deutscher Teil dazu |

Nicht übersetzt (Wunschliste): `docs/INSTALL.md`, `docs/BUILD.md`,
Designdokumente, die Website, `AmiDevIDE/INSTALL.md`. `AmiDevIDE/README.md`
ist schon englisch.

**Namen:** Der deutsche Guide behält seinen Namen, damit Hilfe-Menüs und
`HELP:`-Verweise der Programme unverändert gehen. Die englische Fassung
heißt `<Name>_english.guide`. Das ist ein verbreitetes Amiga-Muster, kommt
ohne Unterordner aus und läuft durch die vorhandene Schleife
`docs/user/*.guide` in `dist-amiga` und `check-guide`. Die Programme öffnen
weiter den deutschen Guide, bis sie lokalisiert sind (Wunschliste).

**Übersetzungsregeln** (für die Übersetzer-Agenten):
- gleiche Nodes in gleicher Reihenfolge, gleiche Node-Namen (die Namen sind
  Kennungen, keine Überschriften; Links bleiben gültig), nur Titel und
  Text übersetzen;
- Programmnamen, Tooltypes, Konfigurationsschlüssel, Befehle, Meldungen
  der Programme **unverändert** lassen. Die Programme sind deutsch, eine
  Meldung steht wörtlich deutsch im Text, beim ersten Vorkommen mit
  englischer Erklärung in Klammern;
- Latin-1/ASCII wie das Original, Zeilen ≤ 78 Zeichen, `$VER` mit
  eigenem Namen (`AmiCloud_english.guide`) und derselben Versionszählung;
- Hinweis am Anfang: „The programs' user interface is in German; this
  manual quotes their messages verbatim.“
- HTML: Struktur, CSS und Anker gleich, `lang="en"`.

**Prüfung:**
- `make check-guide` prüft beide Guides (geht automatisch über das Glob).
- Neu `core/tools/guide-parity.py DE EN`: gleiche Node-Liste, gleiche
  Link-Ziele je Node, gleiche Codeblöcke (`@{b}`-freie Zeilen mit
  Befehlen). Aufruf aus `check-guide`, wenn es ein `_english`-Gegenstück
  gibt. Für AmiDevIDE ein Aufruf in `amiga_release.py`.
- Ein Prüf-Agent liest je Handbuch Stichproben gegen das Original
  (Sachfehler, ausgelassene Absätze, falsch übersetzte Befehle).

**Installer (Commodore Installer, 4 Projekte):**
- Am Anfang `askchoice` „Sprache der Dokumentation / Documentation
  language: Deutsch / English / beide“. Die Vorgabe richtet sich nach
  `@language` (Installer setzt es aus der Locale; „deutsch“ → Deutsch,
  sonst English).
- Kopiert wird das gewählte Handbuch nach `HELP:` (bzw. dorthin, wohin das
  Projekt es heute kopiert), dazu sein Icon. Bei „beide“ beide.
- Die Texte des Installers bleiben vorerst deutsch (gehören zu den
  Programmen, kommen mit der Lokalisierung). Ausnahme: die Sprachfrage
  selbst ist zweisprachig.
- Shell-Variante `Install-<P>.shell`: `RequestChoice` (OS 3.2 C:) bzw.
  `Ask` als Rückfall, gleiche drei Antworten.
- Uninstall entfernt beide Guides, falls vorhanden.
- `icons.spec`: Icon für den englischen Guide.

**ReadMes (Schublade und Aminet):** erst der vollständige englische Teil,
dann eine Linie, dann der deutsche Teil. Aminet: nur ASCII
(Umlaute als ae/oe/ue), Zeilen ≤ 78. Der Satz „Documentation and user
interface are in German“ wird zu „Documentation in English and German,
user interface in German (localization planned)“.

**Website:** `build.py` übernimmt nur die deutschen Handbücher. Die
englischen HTML-Handbücher werden zusätzlich verlinkt, wenn `build.py`
das mit wenigen Zeilen kann (Prüfung beim Bauen). Sonst Wunschliste.

### A1. Release 0.12 / IDE 0.7

Nach `AmiCloudCore/docs/RELEASE.md`:
1. `AC_VERSION` → `0.12` (Core), Core committen.
2. Submodule in AmiCloud, AmiOwnCloud, AmiVCS auf denselben Core-Commit.
3. Versionsgeschichten (Guides und HTML, deutsch und englisch) und
   Versionszeilen von Hand: Was ist neu in 0.12 → AmiSSL 6.2 (OpenSSL 4)
   ist Pflicht, klare Meldung bei zu altem AmiSSL, englische Handbücher,
   Sprachwahl im Installer, MUI-Kopfzeile in amivcs-gui (AmiVCS).
4. `make check-guide`, `make pc`, `make release
   VBCC=~/Dev/AmiDevIDE/toolchain VC_CONFIG=~/Dev/AmiDevIDE/toolchain/config/aos68k`
   in allen drei Projekten. Neue vbcc-Warnungen ansehen. Platzhalter-grep.
5. `make server-release` für AmiCloud und AmiVCS. **`make server-test`
   geht hier nicht**: php und MariaDB fehlen auf diesem Mac. Hinweis an
   den Nutzer (Server hat sich seit 0.11 nicht geändert; das prüfe ich
   per `git diff v0.11 -- server/`).
6. AmiSuite-Archiv von Hand (RELEASE.md §3).
7. AmiCloud Desktop .dmg (`scripts/make_desktop_dmg.sh`), falls Qt aus
   Homebrew vorhanden ist. Den Selbsttest gegen einen Server nur mit
   Zugangsdaten vom Nutzer.
8. AmiDevIDE: `AMIGAIDE_VERSION_STRING` → `0.7`, Versionsgeschichte,
   `amiga_release.py`, `make_mac_dmg.sh`, ctest.
9. Website: `python3 website/build.py` (nur bauen).
10. Lokale Commits, lokale annotierte Tags `v0.12` (vier Repos) und
    `v0.7` (AmiDevIDE).
11. **Halt**: Release-Texte (notes.md je Projekt) liegen bereit.
    Push, `gh release create`, Aminet, Website erst nach OK.

---

## Teil B – AmiVCS 0.13: Tags (4) und Blame (5)

### B4. Tags

**Umfang:** leichte Tags (lightweight), ein Ref `refs/tags/<name>` → Commit.
Annotierte Tags mit Nachricht bräuchten einen neuen Objekttyp
(Client, Pack-Format, `ObjectDecoder.php`). → Wunschliste.

**Bibliothek (`libcloudvcs`):**
- Tags liegen in derselben `packed-refs` (FFS-freundlich, kein neues
  Dateiformat). Neu in `refs.h`: `VCS_TAG_PREFIX "refs/tags/"`.
- **Alle** Stellen, die `packed-refs` als Branch-Liste lesen, filtern auf
  `refs/heads/`: `branch`-Liste, `log --all`, Branch-Graph in GUI und IDE,
  Clone (Standard-Branch), Pull/Push, merge, switch. Diese Stellen werden
  vor dem Bau per grep vollständig erfasst (Prüfpunkt für den Agenten).
- Neuer Name-Check `vcs_tag_name_ok()` = Regeln von `vcs_branch_name_ok()`.
- Revisionsauflösung (`checkout`, `diff`, `log`, `merge`, `blame`):
  Reihenfolge Branch → Tag → (Kurz-)OID, wie git. Bei Gleichnamigkeit gewinnt
  der Branch, mit Hinweis.
- Ein Tag ist unveränderlich: `tag <name>` auf einen bestehenden Namen ist
  ein Fehler, außer mit `-f`.

**CLI:**
```
amivcs tag                      Tags auflisten (sortiert, mit Kurz-OID)
amivcs tag <name> [<rev>]       Tag anlegen (Vorgabe HEAD)
amivcs tag -f <name> [<rev>]    vorhandenes Tag versetzen (nur lokal)
amivcs tag -d <name>            Tag löschen (nur lokal)
amivcs push --tags              zusätzlich alle lokalen Tags hochladen
amivcs push --delete-tag <name> Tag auf dem Server löschen
```
- `clone` und `pull` holen alle Tags des Servers. Ein lokal anders
  gesetztes Tag wird nicht überschrieben (Warnung).
- `--porcelain-out`: Datensatz `tag <name> <oid>` für `tag` und `log`
  (Dekoration), damit IDE und GUI sie anzeigen.
- `log` zeigt Tags in der Dekoration: `(HEAD -> main, tag: v0.1)`.

**Server:**
- `RefStore::validRefName` erlaubt `refs/tags/<name>`, gleiche Regeln.
- Tags auf dem Server sind unveränderlich: Anlegen nur mit `old = ''`,
  Löschen nur mit dem aktuellen `old` und `new = ''`, Versetzen → 409
  „tags are immutable“. Prüfen, ob Löschen (`new = ''`) heute überhaupt
  unterstützt wird; sonst ergänzen (DELETE statt UPDATE).
- Schreibrecht wie beim Branch-Push.
- WebUI: neue Ansicht `v=tags` (Name, Commit, Datum, Zip-Download je Tag);
  Tags als Plaketten im Verlauf und in der Commit-Ansicht; `RepoReader::branches()`
  filtert sicher auf `refs/heads/`; Code-Ansicht `?ref=tags/<name>`.
- Keine Schemaänderung nötig (`refs.name` ist schon VARBINARY(191)).
  Server-API-Version erhöhen, damit ein alter Client einen Server ohne
  Tag-Unterstützung erkennt: `push --tags` gegen einen alten Server →
  klare Meldung.

**GUI:** Qt und MUI zeigen Tags im Verlauf (Plakette bzw. `[v0.1]` im
Text). Qt: Kontextmenü „Tag anlegen…“ / „Tag löschen“. MUI: Menüpunkt
„Tag anlegen…“ (Stringrequester) im Verlaufsfenster.

**Tests:** libcloudvcs-Test `test_refs` (Tags und Branches gemischt,
Filter), Erweiterung von `scripts/test_server.sh` (tag, push --tags,
clone holt Tags, Versetzen abgelehnt, löschen). AmiDevIDE `tst_vcs`:
Parser kennt den Datensatz `tag`.

### B5. Blame

**Bibliothek:** `cloudvcs/blame.h`
```c
typedef struct { VcsOid commit; long orig_line; } VcsBlameLine;
int vcs_blame(repo, const VcsOid *start, const char *path,
              VcsBlameLine **out, long *nlines);
```
Algorithmus wie git, ohne Umbenennungserkennung:
- Alle Zeilen der Datei in `start` sind offen. Commits in topologischer
  Reihenfolge rückwärts (vorhandene Historiendurchläufe nutzen).
- Für Commit C mit Eltern P1..Pn: Datei in C gegen jede Elternfassung mit
  dem vorhandenen Myers-Diff (`diff.c`). Eine offene Zeile, die in einem
  Elternteil unverändert ist, wandert zum ersten solchen Elternteil (mit
  ihrer Zeilennummer dort). Was in keinem Elternteil vorkommt, gehört C.
- Fehlt die Datei im Elternteil (neu angelegt oder umbenannt), gehört der
  Rest C.
- Abbruch, sobald keine Zeile mehr offen ist.
- Speicher: auf dem Amiga liegen je Schritt nur zwei Fassungen der Datei
  im Speicher. Binärdateien (NUL-Byte) → Fehler „binary file“.
- Fortschritt über den vorhandenen Fortschrittsweg (lange Historien).

**CLI:** `amivcs blame [<rev>] [--] <path>`. Ausgabe für 77 Zeichen:
```
3f2a91c0 Ronny Kr 2026-11-19   12| Zeile
```
(8 Zeichen OID, 8 Zeichen Autor, Datum, Zeilennummer, Text gekürzt
auf die Restbreite; `--wide` ohne Kürzung). `--porcelain-out`: Datensatz
`blame <zeile> <oid> <orig_zeile>` plus einmal je Commit
`commit <oid> <autor> <datum> <betreff>`.
Pfad in Amiga-Namen wie bei `diff` (Umwandlung nach UTF-8 macht amivcs).

**Server/WebUI:** Ansicht `v=blame&path=…&ref=…`, PHP-Umsetzung desselben
Algorithmus über `RepoReader` und `Diff.php`. Schutz: höchstens
`blame_max_commits` (Vorgabe 2000) Commits durchlaufen, danach wird der
Rest dem ältesten erreichten Commit zugeschrieben, mit Hinweis.
Link „Blame“ in der Datei-Ansicht.

**GUI:** Qt: in der Dateiliste des Verlaufs „Blame“ → eigenes Fenster
(Tabelle, Klick auf Zeile springt zum Commit). MUI: Listview-Fenster
mit denselben Spalten. Beides über die CLI-Porcelain-Ausgabe? Nein:
amivcs-gui linkt `libcloudvcs` direkt (wie bisher) und ruft
`vcs_blame()`. Die IDE-Anbindung → Wunschliste.

**Tests:** `test_blame.c` (lineare Historie, Merge mit Zeilen aus beiden
Seiten, gelöschte und wieder eingefügte Zeile, neue Datei, leere Datei,
Binärdatei). Server: Vergleich PHP-Blame mit CLI-Blame im
`test_server.sh` für ein Testrepo.

**Doku:** Handbuch (deutsch und englisch) Abschnitte „Tags“ und „Blame“,
Versionsgeschichte 0.13.

---

## Teil C – AmiDevIDE 0.8: Projektvorlagen (13)

**Ausgangslage:** Vorlagen gibt es doppelt und unterschiedlich: Qt hat die
Vorlage Shared Library (qrc, `ProjectTemplates.cpp`), beide Oberflächen
haben eigene Minimal-Quellen (`NewProjectWizard.cpp` und
`mainwindow.c` kMinimalCSource/Asm/Basic, „verbatim“ gepflegt).

**Ziel nach CLAUDE.md (Logik in `ide/core/`):**
- Die Vorlagen liegen als Dateien unter `ide/templates/<id>/` mit einer
  `template.json`: id, Name (de/en), Beschreibung, Ausgabeart
  (Programm/Shared Library), benötigte SDKs (Registry-IDs, z. B.
  `ndk-3.2`, `mui-3.8`), Dateien (Pfad im Projekt, Quelle ja/nein).
- Generator `tools/gen_templates.py` erzeugt daraus
  `ide/core/src/aide_templates_data.c` (eingebettete Daten). Die Datei
  wird **eingecheckt** (der native Amiga-Build hat kein Python); ein Test
  prüft, dass sie zu `ide/templates/` passt. Eintrag in
  `ide/core/sources.mk`.
- Core-API `aide_template_list()`, `aide_template_apply(project, id,
  root)` (schreibt Dateien, die es noch nicht gibt, setzt Quellen, Ausgabeart
  und SDK-Auswahl). Qt: `ProjectTemplates.cpp` und `NewProjectWizard`
  werden zu dünnen Aufrufern, die qrc-Vorlagen entfallen. MUI:
  `write_template_source_if_missing` ruft den Core.
- Neues-Projekt-Dialog: Auswahl der Vorlage (Qt: Liste mit Beschreibung,
  MUI: Cycle + Textfeld).

**Vorlagen (alle in C/vbcc, außer ACE):**
1. `minimal-c`, `minimal-asm`, `minimal-basic` (die heutigen, unverändert)
2. `shared-library` (die heutige, umgezogen)
3. `cli-tool`: ReadArgs-Template, `$VER`, Rückgabewerte, Ctrl-C
4. `mui-app`: Application/Window, Menü (Über/Beenden), Button und
   String-Gadget, sauberes Aufräumen; SDKs NDK 3.2 + MUI 3.8
5. `commodity`: Broker, Hotkey, Ein/Aus/Beenden über Exchange, CX_PRIORITY
   und CX_POPKEY als Tooltypes
6. `ace-window`: ACE-BASIC-Programm mit Fenster und Menü
Handler/Filesystem-Vorlage → Wunschliste (fehleranfällig, braucht eigenen
Test im Emulator).

**Tests:** `tst_templates` (Liste, Anwenden in ein leeres Verzeichnis, nichts
überschreiben, SDK-Auswahl). Zusätzlich: wenn `toolchain/` vorhanden ist,
baut der Test jede Vorlage mit dem generierten Makefile und `vc` und prüft
mit `tst_hunkreader`-Mitteln, dass ein ladbares Hunk-Programm entsteht. Ein
Start im FS-UAE ist optional (`emulator/acd_emu.py`), falls ein
Kickstart vorhanden ist.

**Doku:** `AmigaIDE.guide` und `AmigaIDE_english.guide`: Abschnitt
„Vorlagen“; Versionsgeschichte 0.8.

---

## Prüfung durch Subagenten

1. **Diesen Plan** prüfen: Lücken, Widersprüche zu RELEASE.md und
   CLAUDE.md, übersehene Stellen (besonders: wo `packed-refs` als
   Branchliste gelesen wird; Installer-Syntax für `askchoice`/`@language`).
2. **Übersetzungen**: je Handbuch ein Übersetzer-Agent, danach Stichproben
   durch einen Prüf-Agenten plus `guide-parity.py`.
3. **Teil B und C**: ein Review-Agent über den fertigen Diff (Korrektheit,
   Amiga-Fallen wie vbcc-Warnung 153, Rename auf FFS, Latin-1).

---

## Änderungen in Fassung 2 (Prüfung vom 13.12.2026)

**Teil A**
- Fehler aus 0.11 gefunden: `dist-amiga` schrieb die Programmversion in
  die `$VER` der Guides (0.11), installiert waren aus 0.8–0.10 Guides mit
  1.3–1.5. Der Installer hielt die alten für neuer und behielt sie.
  Behoben: Die sed-Zeile ersetzt nur noch das Datum, jeder Guide behält
  seine eigene Version. RELEASE.md §1: Guide-Versionen (beide Sprachen)
  von Hand erhöhen. 0.12: AmiCloud/AmiOwnCloud 1.7, AmiVCS 0.12.
- Installer: Die Sprachfrage kommt hinter die Teileauswahl und nur, wenn
  „Handbuch“ gewählt ist (`askchoice`, Vorgabe aus `@language`). Shell-
  Variante: zwei Ja/Nein-Fragen (`Ask`), kein `RequestChoice` (fehlt vor
  OS 3.5). AmiDevIDE installiert den Guide nach `#appdir`, HELP: nur auf
  Nachfrage. `amiga_release.py` ist auf `AmigaIDE.guide` festgelegt und
  muss den englischen Guide eigens behandeln.
- `AmiOwnCloud_english.guide.info` hat genau 30 Zeichen (FFS-Grenze):
  Namen nicht verlängern.
- `make server-test` geht hier nicht (kein php/MariaDB): beim Nutzer.

**Teil B (Tags)**
- **Alte Clients schützen:** `action=refs` liefert weiter nur Branches.
  Tags nur auf ausdrückliche Anfrage (`action=refs&tags=1`). Sonst
  übernimmt ein 0.12-Client beim Clone Tags als Branches (remote.c:576ff).
- **Keine neue API-Version.** Ein alter Server lehnt `refs/tags/…` mit 400
  „Invalid ref name“ ab; daraus macht der Client die Meldung „Server kennt
  keine Tags (AmiVCS-Server 0.13 nötig)“. Ein alter Server, der
  `tags=1` nicht kennt, liefert nur Branches: Der Client filtert die
  Antwort ohnehin nach Präfix.
- **Bestehender Fehler: Löschen eines Refs** schreibt `oid=''` statt zu
  löschen (RefStore.php:56). Danach scheitert jede Neuanlage (UNIQUE).
  Wird behoben: echtes `DELETE … WHERE oid = old`; Migration räumt
  vorhandene Zeilen mit `oid=''` auf.
- Zwei Prüfungen statt einer: `validBranchRef`, `validTagRef`. Der
  Standard-Branch (Repos.php:169) darf kein Tag sein.
- Filterstellen (vollständige Liste aus der Prüfung): repo.c 1214ff
  (`log --all`: Tags dürfen Startpunkte sein), 1259ff (Dekoration),
  1337ff, 1355ff; remote.c 560–590 (Clone); libcloudvcsgui session.c:66
  (zentral); MUI gui.c 883ff; Qt mainwindow.cpp 139, 762; CLI main.c
  283ff (`pc_branches`); Server RepoReader.php 162ff, 197, GraphLayout.php
  81, Repos.php 107; AmiDevIDE aide_vcs.c 293/306, HistoryDock.cpp 116,
  vcspanel.c 413/451.
- Revisionen: Den einzigen Resolver `vcs_repo_resolve_rev` (repodiff.c)
  um Tags erweitern; `diff`/`show` profitieren sofort. Neu: `log <rev>`
  und `checkout <tag|commit>` (losgelöster HEAD, `vcs_head_set_detached`
  gibt es schon). `merge <tag>` → Wunschliste.
- Pull holt Tags: neuer Code (Objekte je Tag holen, Refs abgleichen,
  Warnung bei Abweichung).
- WebUI: eigener Parameter `tag=<name>` statt `ref=tags/<name>` (ein
  Branch darf „tags/x“ heißen).
- Server-Teile sind hier nicht testbar (kein php): PHP-Syntax nur
  per Durchsicht, `test_server.sh` erweitern, Lauf beim Nutzer.

**Teil B (Blame)**
- Reihenfolge **topologisch**, nicht nach mtime: erreichbare Commits
  sammeln (begrenzt), Kinderzahl je Commit zählen, ein Commit wird erst
  bearbeitet, wenn alle Kinder ihre offenen Zeilen übergeben haben.
- Neue öffentliche Funktion „Inhalt von Pfad X im Commit Y“ (heute nur
  `side_content`, static in repodiff.c).
- Grenzen von diff.c: Dateien > 512 KB gelten als binär; ab
  `VCS_DIFF_MAX_D` (1500) meldet Myers den ganzen Bereich als ersetzt →
  Blame schreibt diese Zeilen dem neueren Commit zu. In Doku und Tests.
- `blame.c` in alle Buildlisten (libcloudvcs Makefile.pc/.amiga-cross,
  amivcs, amivcs-gui-mui, `make build-amiga-script`).
- Große Puffer `static` bzw. auf dem Heap (Stack 64 KB).

**Teil C**
- Ausgangslage korrigiert: Beide IDEs legen bewusst ein **leeres** Projekt
  an (Nutzerwunsch, mainwindow.c:1585ff, MainWindow.cpp:910ff);
  `kMinimal*` füllt nur gelistete, fehlende Quellen beim ersten Speichern.
  Die Vorlage Shared Library gibt es nur in Qt. → Vorlagenwahl mit
  „Leeres Projekt“ als Vorgabe.
- Generator unter `ide/core/tools/` (Muster gen_basic_keywords.sh).
- SDK-IDs `ndk-3.2`, `mui-3.8` gibt es. Vorlagen-Build in ctest
  überspringt sich ohne Toolchain (wie tst_sfdindex).
