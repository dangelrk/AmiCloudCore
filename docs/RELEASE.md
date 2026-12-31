# Release-Checkliste (AmiCloud, AmiOwnCloud, AmiVCS)

**Zum Abarbeiten:** [RELEASE-ANLEITUNG.md](RELEASE-ANLEITUNG.md) – die
Schritte in der richtigen Reihenfolge, mit Mac- und Windows-Teil. Hier stehen
die Einzelheiten dazu.

Gilt für alle drei Projekte, die diesen Core als Submodul `core/` benutzen.
Erstes Release: **v0.1 vom 31.10.2026** (Tags in allen vier Repos,
GitHub-Releases bei AmiCloud, AmiOwnCloud und AmiVCS). Zweites Release:
**v0.2 vom 31.10.2026** (Sync-Datensicherheit, Mindest-CPU 68020). Drittes Release:
**v0.3 vom 01.11.2026** (Umlaute, Virenprüfung, Konflikte behalten beide
Fassungen, Schutz vor Massenlöschung, Ordnerauswahl, JSON unabhängig vom
Locale, schrittweiser Abgleich, erstes Mac-Programm AmiCloud Desktop). Viertes Release: **v0.4 vom 01.11.2026** (SetDate in den Handlern,
WebDAV erkennt Server-Änderungen auch bei gleichem ETag, Autosync-Intervall
der Commodity, Server-Paket im Amiga-Archiv). Fünftes Release: **v0.5 vom 01.11.2026**
(kein erneuter Anmeldeversuch mit abgelehnten Zugangsdaten). Sechstes Release: **v0.6 vom 02.11.2026**
(AmiVCS: UTF-8-Namen, Schnittstelle für Programme wie die AmigaIDE,
unstage, git-artiges Auschecken, Sperrdatei, Clone-Fix; AmiCloud und
AmiOwnCloud unverändert bis auf die Versionsnummer). Siebtes Release: **v0.7 vom 02.11.2026**
(Namen, die sich nur in Groß-/Kleinschreibung unterscheiden: Handler zeigen
sie als `name_2`, Abgleich/Downloads überspringen sie, auch bei Umlauten;
AmiVCS-Clone räumt bei solchen Namen auf; Commander verschiebt nur nach
erfolgreicher Kopie). Achtes Release: **v0.8 vom 07.11.2026** (Handbücher
überarbeitet, Installer erkennt ein falsches Arbeitsverzeichnis). Neuntes Release: **v0.9 vom 07.11.2026**
(leere Dateien in den Handlern, Branchnamen mit Umlauten beim Push,
Server-Wettlauf Löschen/Hochladen, Hinweis auf den experimentellen Status). Zehntes Release: **v0.10 vom 08.11.2026**
(AmiVCS: Remote-URL und Login pro Repository, Identität wie bei git,
AmiVCSConfig statt AMIVCSPrefs; alle Amiga-GUI-Programme merken ihre
Fensterposition; verständliche Meldung bei TLS-Fehlern durch eine falsche
Amiga-Uhr; Haftungsausschluss in den Aminet-Readmes). Elftes Release: **v0.11 vom 19.11.2026**
(Dateinamen über 30 Zeichen auf FFS: Handler lehnen ab, Abgleich überspringt,
AmiVCS-Amiga-Modus; AmiVCS: Diff und Merge, gesperrte Dateien brechen nichts
mehr ab, Fortschritt beim Stagen; mindestens AmiSSL 5.27; gebaut mit der
Toolchain aus `~/Dev/AmiDevIDE/toolchain`). Danach **v0.13 vom 13.12.2026**
(AmiSSL 6.2, englische Handbücher, AmiVCS mit Tags und Blame; 0.12 wurde nicht
veröffentlicht) und **v0.14 vom 23.12.2026** (Verwaltungskonto `admin` auf den
Servern, eigene Icons und Laufwerkssymbole, Programmsymbole und
Windows-Setups der PC-Programme). **v0.15 vom 31.12.2026** (Laufwerke
hängen nicht mehr bei abgelehnter Anmeldung, ehrliche Fehler beim Hochladen,
Passwort als Sternchen; AmiVCS nur mit den Korrekturen aus `http_amiga.c`)
und **v0.16 vom 31.12.2026** (falsche Amiga-Uhr wird erkannt und in einem
Fenster gemeldet statt „Keine Diskette“; gleichzeitige Zugriffe auf die
Laufwerke warten, statt mit „Objekt nicht gefunden“ zu scheitern).

**Vorgemerkt für v0.17** (Stand 31.12.2026, noch nicht veröffentlicht):
AmiCloud Commander (MUI) mit Startfenster, Anzeige der Netzwerkschritte und
Abbrechen; im Core dafür `http_step_hook` in `http_amiga.c` (ohne Hook ändert
sich für Laufwerke, Abgleich und Shell nichts). In den vier
AmiCloud-Handbüchern steht der Eintrag schon als „0.17 (in Vorbereitung)“ bzw.
„(in preparation)“: beim Release durch das Datum ersetzen und die
`$VER` beider Guides auf 1.11 setzen. AmiOwnCloud: Guide
und Handbuch mit „getestet unter Windows 11“ und dem ZIP sind schon in `main`.

## 1. Version hochsetzen – Pflicht

Die Version der Programme steht in `libcloudcore/include/cloudcore/version.h`,
die der Server in `server/includes/Version.php` (AmiCloud und AmiVCS). **Im
selben Projekt immer beide gleich hochsetzen**; `make server-release` bricht
sonst ab. Alle drei Projekte erscheinen zusammen: Auch wenn sich im
Projekt selbst nichts geändert hat, bringt der Core oft Korrekturen mit
(`git diff v<alt>..v<neu>` im Core ansehen).

```c
#define AC_VERSION "0.2"         /* version.revision, beides Zahlen */
```

- Daraus bauen alle Programme ihre `$VER`-Angabe (auch die Handler), und
  `make release` benennt die Archive danach.
- **Das Datum wird nicht gepflegt.** Es ist immer der Tag des Bauens: Die
  Makefiles übergeben `-DAC_BUILD_DATE=TT.MM.JJJJ`, und `make release`
  baut alle Amiga-Programme neu. Ein Release trägt also den Tag, an dem es
  gebaut und getaggt wird. **Bauen und Taggen am selben Tag.** Ein
  anderes Datum erzwingt `make release DATE=TT.MM.JJJJ`. Ohne make (das
  native `Build-Amiga`) steht `__DATE__` im Format „Oct 31 2026“ drin.
- **Ohne höhere Version gilt ein Update als „gleiche Version“.** Die Installer
  vergleichen installierte und neue Programme per `$VER`. Bei gleicher Version
  ersetzen sie nur stillschweigend, bei älterer Archivversion behalten sie
  die installierte Datei.
- Zwei Zahlen, kein Buchstabe und kein dritter Teil (`0.2`, `1.0`, `0.10`).
  `getversion` und `Version … FILE` vergleichen Version und Revision als
  Zahlen, `0.10` ist also neuer als `0.9`.
- Nicht automatisch erfasst, bei Bedarf von Hand anpassen:
  - Beispiele mit Archivnamen: `AmiOwnCloud/docs/INSTALL.md` und
    `AmiOwnCloud-Handbuch.html` (`AmiOwnCloud-0.1.lha`),
    `AmiVCS/docs/INSTALL.md` und `AmiVCS-Handbuch.html` (`AmiVCS-0.1.lha`),
    `AmiVCS-Handbuch.html` und `AmiVCS-Manual.html` (`AmiVCS-Setup-0.16.exe`),
    `AmiCloud-Handbuch.html` und `AmiCloud-Manual.html`
    (`AmiCloud-Desktop-0.16.dmg`, `AmiCloud-Setup-0.16.exe`).
  - Versionszeilen in den Handbüchern: `AmiCloud.guide` und
    `AmiCloud-Handbuch.html` („Programme 0.1 (2026)“), `AmiVCS.guide`
    und `AmiVCS-Handbuch.html` („Programmversion 0.1“),
    `AmiOwnCloud.guide` (Tabelle mit Programm, Version und Datum).
  - **`$VER` der Guides nie senken.** Der Installer behält Dateien mit höherer
    Version. `AmiCloud.guide` und `AmiOwnCloud.guide` führen deshalb eine eigene
    Handbuch-Version (1.3 ab 07.11.2026) und zählen nur aufwärts.
    `AmiVCS.guide` trägt die Programmversion. **Die Version in der `$VER`-Zeile
    jedes Guides von Hand erhöhen** (seit 0.12 setzt `make dist-amiga` nur
    noch das Datum ein; 0.11 schrieb die Programmversion hinein, sodass ein
    installierter Guide 1.5 als „neuer“ stehen blieb).
  - **Englische Handbücher** (seit 0.12): `docs/user/<P>_english.guide` und
    `docs/user/<P>-Manual.html` (AmiDevIDE: `ide/amiga/AmigaIDE_english.guide`).
    Jede Änderung am deutschen Handbuch auch dort, gleiche `$VER`-Version.
    `make check-guide` prüft mit `core/tools/guide-parity.py`, dass beide
    dieselben Nodes und Links haben (Text prüft es nicht).
  - ReadMe in der Schublade (`install/amiga/ReadMe`, englisch und deutsch)
    und `aminet.readme` (englisch mit deutschem Abschnitt) zweisprachig
    pflegen.
  - Beispielantworten von `status` (`"version":"0.14"`): `docs/INSTALL.md`
    (AmiCloud, AmiVCS), `AmiCloud/docs/api/API.md`, die vier AmiVCS-Handbücher.

## 2. Core zuerst, dann Submodule

1. Änderungen im Core (`~/Dev/AmiCloudCore`) committen und pushen.
2. In **jedem** der drei Projekte das Submodul auf denselben Commit setzen:
   ```sh
   git -C core fetch origin && git -C core checkout <core-sha>
   ```
3. Den Submodul-Stand in jedem Projekt committen. Alle drei sollen denselben
   Core-Commit referenzieren.

Dateien nie nur in `core/` der Projekte ändern oder kopieren, ohne sie im
Core zu committen: Sonst ist der Submodul-Stand nicht reproduzierbar.

## 3. Bauen

Toolchain aus AmiDevIDE (seit 0.11, `~/Dev/AmiDevIDE/toolchain`, gebaut mit
`cmake --build build --target acd-toolchain`):

```sh
T=$HOME/Dev/AmiDevIDE/toolchain
make release VBCC=$T VC_CONFIG=$T/config/aos68k
```

in jedem der drei Projekte. Ergebnis: `build/release/<Projekt>-<version>.lha`
und `.readme`. Dabei prüft `lha t` das Archiv, falls Lhasa installiert ist.

Außerdem vor dem Release:

- `make check-guide`: AmigaGuide-Handbücher (Nodes, Links, Latin-1).
- `make pc`: Host-Build kompiliert noch.
- Haben sich Makefiles geändert (Quellen, Include-Pfade), dann
  `make build-amiga-script` und `make verify-amiga-script` ausführen und das
  geänderte `Build-Amiga` mitcommitten.
- vbcc-Warnungen: Einige Dutzend alte Warnungen sind normal, neue ansehen.
- Prüfen, dass in der Schublade keine Platzhalter übrig sind:
  `grep -l '@[A-Z_]*@' build/dist/*/Install-* build/dist/*/ReadMe` muss leer
  sein.

### Server-Pakete (AmiCloud, AmiVCS)

```sh
make server-release   # -> build/release/<Projekt>-Server-<version>.tar.gz
make server-test      # baut das Paket und prüft es (vor dem Hochladen)
```

Enthält `server/` (ohne `config.php`), `LICENSE`, die Zusatzdateien aus
`SERVER_EXTRA` und eine `INSTALL.md`. Die setzt sich zusammen aus
`install/server/README.md` (Inhalt, Aktualisieren, Migrationen je Version,
`@VERSION@`) und dem Server-Abschnitt aus `docs/INSTALL.md`
(`SERVER_DOC_HEADING` im Projekt-Makefile). Kommt eine neue Migration dazu,
in `install/server/README.md` eintragen, ab welcher Version sie nötig ist.
Werkzeug: `tools/serverpack.py`.

Das Server-Paket steckt außerdem in der Amiga-Schublade unter `Server/`
(samt `install/amiga/Server/ReadMe`, Latin-1), damit es mit dem
Aminet-Archiv mitkommt.

`make server-test` (Werkzeug `tools/servertest.py`) prüft zuerst den
Inhalt: `server/` genau wie im Repo, keine `config.php`, keine macOS-Reste,
alles root:root, `php -l` ohne Fehler. Dann installiert es das Paket so,
wie die `INSTALL.md` es beschreibt, in einem Wegwerf-Verzeichnis:
- eigene MariaDB, nur über Socket erreichbar,
- `sql/schema.sql` einspielen,
- DB-Benutzer mit genau den Rechten aus der GRANT-Zeile,
- `config.php` aus `config.php.example`,
- normaler Testbenutzer per `bin/*-admin.php` (das Verwaltungskonto `admin` darf keine Clients bedienen),
- `php -S`.

Gegen diesen Server läuft `SERVER_TEST` aus dem Projekt-Makefile:
- AmiCloud: `test_api.sh` und `test_changes.py` aus dem Paket,
- AmiVCS: `scripts/test_server.sh`, ein Rundlauf mit der PC-CLI (braucht
  `make pc`).

Voraussetzungen sind `php` mit `pdo_mysql` und MariaDB
(`mariadb-install-db`, `mariadbd`, `mariadb`). Mit `SERVERTEST_KEEP=1`
bleibt das Verzeichnis nach einem Fehler zur Fehlersuche stehen.

Fehlen php und MariaDB auf dem Bau-Rechner, läuft derselbe Test per ssh
auf einem Linux-Rechner, der sie hat:

```sh
make server-test-ssh SERVER_SSH=<host>
```

Paket und Tests liegen dort in einem neuen Ordner unter `/tmp`; er bleibt
stehen, sein Name steht am Ende der Ausgabe. Die Datenbank ist eine eigene
Instanz, eine vorhandene Installation bleibt unberührt. Das geht nur mit
AmiCloud: der Test von AmiVCS braucht die PC-CLI.

### AmiCloud Desktop (macOS)

Nur im Projekt AmiCloud, auf einem Mac mit Qt 6 aus Homebrew:

```sh
scripts/make_desktop_dmg.sh   # -> build/release/AmiCloud-Desktop-<version>.dmg
```

Das Skript bricht ab, wenn das Bundle noch auf Homebrew verweist. Vorher
den Selbsttest gegen einen Testserver laufen lassen (CMake-Ziel
`amicloud-desktop-selftest`, Umgebung `AC_TEST_SERVER/USER/PASS`). Die .dmg
kommt an das AmiCloud-Release. Linux ist noch nicht gebaut
([PC-ENTWICKLUNG.md](PC-ENTWICKLUNG.md)).

### Mac-Pakete (AmiCloud, AmiVCS, AmiOwnCloud)

Commander, amivcs-gui und die Kommandozeilenprogramme, Qt (`bin/`) im PATH:

```sh
V=0.14
for p in AmiCloud AmiVCS AmiOwnCloud; do
  git clone --recurse-submodules -b v$V https://github.com/dangelrk/$p /tmp/mac-$p &&
  ~/Dev/AmiCloudCore/tools/make_mac_package.sh /tmp/mac-$p ~/Dev/$p/build/release || break
done   # -> <Projekt>-<version>-macOS.dmg, bei AmiOwnCloud .tar.gz
```

Der frische Klon ist nötig, damit keine Objektdateien mit anderer
Mindestversion hineingeraten (Vorgabe: das macOS des Bau-Rechners, denn nur
darauf wird getestet; wer eine ältere braucht, baut selbst mit
`MACOSX_DEPLOYMENT_TARGET`). Das Skript bricht ab, wenn ein Programm auf
Bibliotheken außerhalb von System und Bundle verweist.

### Windows-Setups (AmiCloud, AmiVCS, AmiDevIDE)

Auf dem Windows-Rechner (Einrichtung: `AmiCloud/docs/BUILD-WINDOWS.md`), im
Projekt AmiCloud:

```sh
sh scripts/windows/build_all.sh AmiCloud AmiVCS   # Probebau vor dem Tag
sh scripts/windows/release.sh <version>           # nach dem Tag: baut daraus
sh scripts/windows/release.sh <version> upload    # an das Release hängen
```

`release.sh` baut in frischen Clones des Tags und mit dessen Datum. Ein Setup
nie aus dem Arbeitsordner an ein Release hängen: Es trägt dieselbe
Versionsnummer, kann aber neuere Quellen enthalten. Erstes Release mit
Windows-Setups ist v0.14. Nur eines der beiden:
`release.sh <version> build AmiCloud` und `… upload AmiCloud`. AmiDevIDE: `release.sh <version> build AmiDevIDE`
und `… upload AmiDevIDE`; am Tag v0.9 fehlt das Setup-Skript noch.

## 4. Im Emulator testen

Amiberry mit `~/Documents/Amiberry/Configurations/A1200.uae` (OS 3.2.3).
Zugriff über die amiagent-MCP-Tools.

- Archive über das Volume `Setup:` (= `~/Amiga/Setup`) übertragen, auf dem
  Amiga mit `lha x` auspacken. Dafür einen eigenen Ordner nehmen, **nicht
  `RAM:t`**, denn das ist `T:`.
- Installer im agent-Shell mit vollem Pfad starten,
  `SYS:System/Installer Install-<P> APPNAME <P> MINUSER AVERAGE DEFUSER AVERAGE`
  (vorher `CD` in die Schublade).
- **Update-Test** über die vorhandene Installation in allen drei Modi:
  - Einsteiger: zeigt nur Meldungen mit `(all)`.
  - Geübter Benutzer: neuere installierte Programme bleiben und werden am
    Ende genannt.
  - Experte: fragt bei jedem vorhandenen Programm mit beiden Versionen.
  - Zum Testen eine „neuere“ Datei vortäuschen:
    `Echo "$VER: amicloud-sync 9.9 (01.01.2030)" >C:amicloud-sync`.
    Echte Datei vorher sichern und danach zurückkopieren.
- Prüfen, dass vorhandene Icons erhalten bleiben (Datum der `.info`-Datei
  unverändert).
- Shell-Variante `Execute Install-<P>.shell` in einem interaktiven Shell-
  Fenster testen. Bei `NewShell … FROM` erscheint die Ausgabe erst
  verzögert. `amiga_type` mit `\n` schickt kein Return, also
  `amiga_key return` verwenden.
- Danach ENV-, ENVARC- und Startup-Dateien des Emulators wieder in den
  Ausgangszustand bringen.

### Fallstricke der Skriptsprachen

- AmigaDOS ersetzt **`$name_mit_unterstrich` nicht**. In Shell-Skripten
  Variablennamen ohne `_` verwenden (oder `${name}`).
- In `.KEY`-Skripten `.BRA {` und `.KET }` setzen, sonst kollidieren `<`
  und `>` mit Umleitungen.
- Installer: `message` erscheint im Einsteigermodus nur mit `(all)`.
  `getversion` liefert `version*65536+revision`, bei fehlender Datei oder
  fehlender `$VER`-Angabe 0. Das Installer-Fenster zeigt nur etwa 10
  zentrierte Zeilen. Lange Erklärungen gehören in `(help …)`.
- `lha` 40.43 (OS 3.2) bricht bei Verzeichniseinträgen (`-lhd-`) ab.
  `lhapack.py` schreibt deshalb keine.

## 5. Commit, Tag, GitHub-Release

Commits und Push nur, wenn der Nutzer es ausdrücklich will.

1. Core committen und pushen, Submodule nachziehen (Abschnitt 2), dann die
   Projekte committen.
2. Annotierte Tags in **allen vier** Repos, nur auf dem Mac und erst nach dem
   Windows-Probebau. Ein veröffentlichter Tag wird nicht verschoben:
   ```sh
   git tag -a v<version> -m "<Projekt> <version> (<datum>)"
   git push origin main v<version>
   ```
3. GitHub-Releases (die Repos sind seit 08.11.2026 öffentlich):
   ```sh
   gh release create v<version> --repo dangelrk/<Projekt> \
     --title "<Projekt> <version>" --notes-file notes.md \
     build/release/<Projekt>-<version>.lha build/release/<Projekt>-<version>.readme
   ```
   `AmiCloud-Desktop-<version>.dmg` kommt
   zusätzlich an das AmiCloud-Release, `<Projekt>-Server-<version>.tar.gz`
   an AmiCloud bzw. AmiVCS. `<Projekt>-Setup-<version>.exe` hängt danach der
   Windows-Rechner an (`release.sh … upload`).
   Release-Text auf Deutsch, Aufbau wie bei v0.1: Kurzbeschreibung,
   Installation, Aktualisieren, Dateien. Zusätzlich: **Was ist neu.**
   Der Core bekommt nur einen Tag, kein Release.
4. Assets prüfen: `gh release view v<version> --repo dangelrk/<Projekt>`.
   Die Größen müssen zu den lokalen Archiven passen.

## 5a. Web-Anleitungen aktualisieren – Pflicht

Bei jeder neuen Version gehören die bebilderten Anleitungen mit dazu. Sie
nennen die Versionsnummer jedes Programms. Ablauf und Upload stehen in
`AmiCloud/website/README.md`:

```sh
python3 ~/Dev/AmiCloud/website/build.py
```

Der Bau übernimmt Versionsnummern und Handbuchtexte selbst und warnt, wenn die
Bilder aus einer älteren Version stammen. Geänderte Oberflächen neu aufnehmen,
die Texte in `website/src/` durchsehen. Hochgeladen wird nur auf Zuruf.

## 6. Aminet

Regeln: wiki.aminet.net/Uploading_instructions und
wiki.aminet.net/The_Readme_file.

- **Dateien:** `make release` legt neben den GitHub-Dateien mit Version
  (`<Projekt>-<version>.lha/.readme`) einen Aminet-Satz ohne Version an:
  `build/release/aminet-<version>/<Projekt>.lha` und `<Projekt>.readme`.
  Aminet will einen Namen für alle Versionen; die Version steht nur im
  Readme. Ein Update geht unter demselben Namen hoch, dafür ist kein
  `Replaces:` nötig.
- **Readme** (`install/amiga/aminet.readme`, `@VERSION@` setzt
  `make release` ein). `make release` prüft es mit
  `tools/aminet-readme-check.awk`:
  - `Short:` als erste Zeile, höchstens 40 Zeichen, ohne Version und
    ohne Plattform,
  - `Uploader:`, `Type:` und `Architecture:` vorhanden,
  - `Distribution:` nur `Aminet` oder `NoCD`,
  - Zeilen höchstens 78 Zeichen, nur LF.
- `Uploader:` im Format `amitools@planet-rk.de (Ronny Krueger)`.
- `Requires:` nennt die Aminet-Archive der Pflichtbibliotheken:
  `util/libs/AmiSSL-v6-OS3.lha`, `util/libs/mui38usr.lha` (nur wo MUI
  gebraucht wird). TCP/IP-Stack, 68020 und die optionalen
  `codesets.library` (`util/libs/codesets-6.22.lha`) und `xvs.library`
  (`util/virus/xvslibrary.lha`) stehen im Abschnitt Requirements.
  AmiVCS braucht weder codesets noch xvs.
- Die Quellen sind öffentlich: Die Readmes nennen unter License die
  GitHub-Adresse (`Source code: https://github.com/dangelrk/<Projekt>`) und
  enthalten einen Abschnitt Disclaimer (keine Gewährleistung, keine Haftung
  für Datenverlust). Nur ASCII.
  Der Server liegt in AmiCloud und AmiVCS als Schublade `Server` bei.
- Nur `.lha` und `.readme` hochladen. Ein Gesamtarchiv (früher
  AmiSuite) gibt es seit 0.14 nicht mehr, weil die Programme eigene Versionen
  bekommen können.
- **Hochladen** per FTP (das Web-Formular ist derzeit außer Betrieb):
  ```sh
  cd build/release/aminet-<version>
  curl -T <Projekt>.lha    --user anonymous:amitools@planet-rk.de ftp://main.aminet.net/new/
  curl -T <Projekt>.readme --user anonymous:amitools@planet-rk.de ftp://main.aminet.net/new/
  ```

## 7. Noch offen bzw. ungetestet

Steht in der gemeinsamen [ToDo-Liste](TODO.md).
