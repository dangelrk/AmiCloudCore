# AmiCloudCore

*Shared C libraries and build tooling for the Amiga cloud projects
[AmiCloud](https://github.com/dangelrk/AmiCloud),
[AmiOwnCloud](https://github.com/dangelrk/AmiOwnCloud) and
[AmiVCS](https://github.com/dangelrk/AmiVCS). Portable C99 for AmigaOS 3.x
(vbcc, bsdsocket + AmiSSL) and macOS/Linux/Windows (libcurl).*

AmiCloudCore enthält den gemeinsamen Unterbau der drei Projekte. Es ist
kein eigenständiges Programm, sondern wird in jedem Projekt als
Git-Submodul unter `core/` eingebunden:

```sh
git clone --recurse-submodules https://github.com/dangelrk/AmiCloud.git
# bzw. in einem bereits geklonten Projekt:
git submodule update --init
```

## Inhalt

| Verzeichnis | Inhalt |
|---|---|
| `libcloudcore/` | Grundtypen und Hilfsfunktionen ohne Netz/Dateisystem: Konfigurationsdateien (`key=value`), Dateieinträge (`entry.h`), MD5, Base64, Zeitumrechnung Amiga/UTC (`cloudtime`), Fortschrittsanzeige, UI-Hooks, Workbench-Start (`wbstartup`), JSON-Parser (Parson, MIT) |
| `libcloudhttp/` | HTTP(S)-Transport: Amiga über bsdsocket.library + AmiSSL 6 (`http_amiga.c`), PC über libcurl (`http_pc.c`). Darauf die Protokoll-Clients: `cmd.c` (AmiCloud-REST-API) und `webdavcmd.c` (WebDAV für OwnCloud/Nextcloud) |
| `libcloudfs/` | Lokales Dateisystem und Wildcards, je eine Amiga- (dos.library) und PC-Variante (POSIX) |
| `libcloudsync/` | Transportneutraler Zwei-Wege-Abgleich mit persistentem Abgleichsstand (`syncstate`); Transport AmiCloud-REST oder WebDAV (`webdav.c`) |
| `common/` | Von mehreren Programmen genutzter Anwendungscode: Dateilisten-Logik der Commander (`panel.c`), GadTools-Baukasten der Prefs-Editoren (`prefsgui.c`), lokale Dateisuche (`search.c`), vbcc-Aufrufstümpfe für muimaster.library (`mui_stubs.c`, nur Amiga/MUI) |
| `mk/project.mk` | Gemeinsame Top-Level-Buildlogik der Projekte (`make pc`, `qt`, `amiga`, `dist-amiga`, `release`, `check-guide`, `fsuae`, `install`, `clean`, `help`) |
| `tools/gen-build-amiga.py` | Erzeugt das native AmigaOS-Buildskript `Build-Amiga` eines Projekts aus dessen `Makefile.amiga-cross`-Dateien und prüft es auf Wunsch mit dem Host-vbcc (`--verify`) |
| `tools/check-guide.py` | Prüft ein AmigaGuide-Handbuch (Nodes, Links, `@prev`/`@next`, Latin-1, Zeilenlänge) – `make check-guide` im Projekt |
| `tools/run-fsuae.sh` | Kopiert `bin/amiga/` in den Freigabeordner des Emulators FS-UAE und startet ihn – `make fsuae` im Projekt (Einstellungen per `FSUAE_CONFIG`/`FSUAE_SHARED`) |
| `tools/mkicon.py` | Schreibt Workbench-Icons (`.info`, klassisches 4-Farben-Format für 640x256 und 640x512, Programme auch in Farbe) für die Installationsschublade nach `install/amiga/icons.spec` – Teil von `make dist-amiga` |
| `tools/mkappicon.py` | Programmsymbole der PC-Programme (`.icns`, `.ico`, PNG) aus einer SVG-Datei (nur macOS, Pillow) |
| `tools/lhapack.py` | LHA-Packer (`-lh5-`, Level-2-Köpfe) in reinem Python, weil macOS keinen LHA-Packer hat; Archive lassen sich mit Lhasa und dem `lha` von AmigaOS 3.2 auspacken – Teil von `make dist-amiga`/`make release` |

Jede Bibliothek hat ein `Makefile.pc` (statische Bibliothek
`libcloud*.a`) und ein `Makefile.amiga-cross` (vbcc-Objekte). Die
Amiga-Programme der Projekte übersetzen die Bibliotheksquellen direkt mit
und linken die Objekte, da es auf dem Host kein `oml` gibt.

## Nutzung in einem Projekt

Das Top-Level-`Makefile` eines Projekts legt nur fest, welche Programme
es gibt, und bindet dann die gemeinsame Logik ein:

```make
PROJECT    = AmiCloud
PC_DIRS    = apps/amicloud apps/amicloud-shell apps/amicloud-sync
QT_DIRS    = apps/amicloud-commander-qt
AMIGA_DIRS = apps/amicloud apps/amicloud-commander-mui handler/cloudhandler
DIST_EXTRA = handler/cloudhandler/mount/AMICLOUD:Storage/DOSDrivers

include core/mk/project.mk
```

Die Programme erwarten die Bibliotheken unter `../../core/<lib>`, die
Build-Ausgaben landen im Projekt unter `bin/<system>/` und
`lib/<system>/`. Die vollständige Bauanleitung (PC und Amiga, Cross-
Compile mit vbcc und nativ) steht jeweils in `docs/BUILD.md` der
Projekte.

## Eigenständig prüfen

```sh
make pc                           # libcloud*.a nach lib/pc/ (braucht libcurl)
export VBCC=/pfad/zu/vbcc
make amiga                        # alle Objekte mit dem vbcc-Cross-Compiler
make amiga VC_CONFIG=/pfad/aos68k # falls $VBCC/config/aos68k fremde absolute Pfade enthält
make clean
```

## Hinweise für Entwickler

- Änderungen an AmiCloudCore betreffen alle drei Projekte. Nach einem
  Commit hier muss in jedem Projekt der Submodul-Stand aktualisiert werden
  (`git -C core pull && git add core && git commit`).
- Werden Quelldateien einer Bibliothek hinzugefügt oder entfernt, müssen
  die `Makefile.amiga-cross` der Programme angepasst und `Build-Amiga`
  neu erzeugt werden (`make verify-amiga-script` im Projekt).
- Kommentare verweisen auf Planungsdokumente aus der Zeit vor der
  Aufteilung in eigene Repositories. Sie liegen in den Projekten unter
  `docs/design/`; der Verweis nennt das Projekt, z. B.
  „AmiOwnCloud docs/design/07_Sync_Metadaten.md“.

## Lizenz

GNU General Public License v3 oder später, siehe [LICENSE](LICENSE).
Parson (JSON-Parser) steht unter der MIT-Lizenz, siehe
[THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

Copyright (C) 2026 Ronny Krueger
