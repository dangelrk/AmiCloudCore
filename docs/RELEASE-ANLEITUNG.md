# Release Schritt für Schritt

Die kurze Anleitung zum Abarbeiten: wer baut was, wo und in welcher
Reihenfolge. Hintergründe und Einzelheiten stehen in
[RELEASE.md](RELEASE.md). Beispiel hier: Version **0.14**.

## Das Wichtigste

- **Den Tag setzt nur der Mac, genau einmal**, nachdem dort alles gebaut und
  getestet ist. Windows setzt nie einen Tag.
- **Das GitHub-Release legt der Mac an.** Windows hängt seine Setups nur noch
  an dieses Release an.
- **Windows baut aus dem Tag**, nicht aus dem Arbeitsordner. So stecken in
  allen Dateien dieselben Quellen, auch wenn Windows erst Tage später baut.
- **Ein veröffentlichter Tag wird nie verschoben.** Fällt danach ein Fehler
  auf, gibt es eine neue Version (0.15).
- Deshalb kommt der **Windows-Probebau vor dem Tag** (Schritt 2).

| Wo | Was | Dateien am Release |
|---|---|---|
| Mac | Amiga-Archive, Server-Pakete, `.dmg` | `.lha`, `.readme`, `-Server-….tar.gz`, `.dmg` |
| Mac | Tags und GitHub-Releases | – |
| Windows | Setups | `AmiCloud-Setup-….exe`, `AmiVCS-Setup-….exe`, `AmiDevIDE-Setup-….exe` |

AmiOwnCloud hat kein Windows-Setup.

## Einmal einrichten (Windows)

Rechner wie in `AmiCloud/docs/BUILD-WINDOWS.md` einrichten. Zum Hochladen
kommt die GitHub-CLI dazu:

```sh
winget install GitHub.cli     # danach die Git-Bash neu öffnen
gh auth login                 # GitHub.com, HTTPS, Login with a web browser
```

## 1. Mac: Version hochsetzen

1. Im Core `AC_VERSION` in `libcloudcore/include/cloudcore/version.h` auf
   `0.14` setzen, committen, pushen. **Noch kein Tag.**
2. In AmiCloud, AmiOwnCloud und AmiVCS das Submodul `core/` auf diesen Commit
   setzen.
3. In AmiCloud und AmiVCS `server/includes/Version.php` auf `0.14` setzen.
4. Handbücher, `INSTALL.md` und Beispiele anpassen (Liste in
   [RELEASE.md, Abschnitt 1](RELEASE.md#1-version-hochsetzen--pflicht)).
5. Alle drei Projekte committen und pushen. **Noch kein Tag.**

AmiDevIDE hat eine eigene Version (`ide/core/include/aide/aide_version.h`) und
ist nur dran, wenn es dort Neues gibt. Dafür gelten dieselben Schritte mit der
eigenen Nummer; die Windows-Befehle stehen in Schritt 6.

## 2. Windows: Probebau

In der Git-Bash, im Ordner mit den Projekten:

```sh
for p in AmiCloud AmiVCS; do
  git -C $p pull --ff-only && git -C $p submodule update --init
done
sh AmiCloud/scripts/windows/build_all.sh AmiCloud AmiVCS
```

Die Setups liegen in `_winbuild/dist/setup/`. Installieren und kurz
ausprobieren. Klemmt etwas: beheben, committen, pushen, auf dem Mac holen und
hier noch einmal bauen. Diese Setups werden **nicht** hochgeladen.

## 3. Mac: bauen und testen

**Schritte 3 bis 5 am selben Tag**, denn die Programme tragen das Baudatum.

```sh
T=$HOME/Dev/AmiDevIDE/toolchain
for p in AmiCloud AmiOwnCloud AmiVCS; do
  (cd ~/Dev/$p && git pull --ff-only && git submodule update --init &&
   make check-guide && make pc &&
   make release VBCC=$T VC_CONFIG=$T/config/aos68k) || break
done
for p in AmiCloud AmiVCS; do (cd ~/Dev/$p && make server-test) || break; done
cd ~/Dev/AmiCloud && scripts/make_desktop_dmg.sh
```

Nach dem Taggen die Mac-Pakete (Commander, amivcs-gui, Kommandozeile) aus
frischen Klonen des Tags bauen, siehe
[RELEASE.md, Mac-Pakete](RELEASE.md#mac-pakete-amicloud-amivcs-amiowncloud).

Danach die Archive im Emulator testen ([RELEASE.md](RELEASE.md), Abschnitt 4). `git status` muss überall leer sein: Was gebaut wurde,
muss auch committet und gepusht sein.

## 4. Mac: Tag setzen

Erst wenn alles aus Schritt 2 und 3 in Ordnung ist:

```sh
V=0.14; D=$(date +%d.%m.%Y)
for p in AmiCloudCore AmiCloud AmiOwnCloud AmiVCS; do
  git -C ~/Dev/$p tag -a v$V -m "$p $V ($D)" &&
  git -C ~/Dev/$p push origin main v$V || break
done
```

## 5. Mac: GitHub-Releases anlegen

Für jedes Projekt einen Text schreiben (`notes-<Projekt>.md`, Aufbau wie beim
letzten Release). Bei AmiCloud und AmiVCS das Windows-Setup unter
„Installation“ und „Dateien“ gleich mit aufführen.

```sh
V=0.14
cd ~/Dev/AmiCloud/build/release
gh release create v$V --repo dangelrk/AmiCloud --title "AmiCloud $V" \
  --notes-file ~/notes-AmiCloud.md AmiCloud-$V.lha AmiCloud-$V.readme \
  AmiCloud-Server-$V.tar.gz AmiCloud-Desktop-$V.dmg AmiCloud-$V-macOS.dmg
cd ~/Dev/AmiVCS/build/release
gh release create v$V --repo dangelrk/AmiVCS --title "AmiVCS $V" \
  --notes-file ~/notes-AmiVCS.md AmiVCS-$V.lha AmiVCS-$V.readme \
  AmiVCS-Server-$V.tar.gz AmiVCS-$V-macOS.dmg
cd ~/Dev/AmiOwnCloud/build/release
gh release create v$V --repo dangelrk/AmiOwnCloud --title "AmiOwnCloud $V" \
  --notes-file ~/notes-AmiOwnCloud.md AmiOwnCloud-$V.lha AmiOwnCloud-$V.readme \
  AmiOwnCloud-$V-macOS.tar.gz
```

## 6. Windows: Setups bauen und anhängen

Möglichst am selben Tag, damit die Setups nicht lange fehlen. Im Ordner
AmiCloud:

```sh
git pull --ff-only && git submodule update --init
sh scripts/windows/release.sh 0.14           # baut aus dem Tag v0.14
```

Das Skript holt beide Projekte frisch in `_winbuild/release-0.14/`, prüft Tag
und Version und legt die Setups in `_winbuild/release-0.14/setups/`. Sie tragen
das Datum des Tags. Beide Setups installieren und ausprobieren, dann:

```sh
sh scripts/windows/release.sh 0.14 upload
```

Das prüft am Ende, ob die Größen am Release stimmen. Vorhandene Dateien
ersetzt es nicht.

Ist nur eines der beiden Projekte erschienen (0.15: nur AmiCloud), kommt sein
Name dazu:

```sh
sh scripts/windows/release.sh 0.15 build AmiCloud
sh scripts/windows/release.sh 0.15 upload AmiCloud
```

**AmiDevIDE** (eigene Version, hier 0.10) wird dazugeschrieben, der Probebau in
Schritt 2 heißt `build_all.sh AmiDevIDE`:

```sh
sh scripts/windows/release.sh 0.10 build AmiDevIDE
sh scripts/windows/release.sh 0.10 upload AmiDevIDE
```

Steht im Release-Text noch, dass das Setup „folgt“, den Text danach anpassen
(`gh release edit v<version> --repo dangelrk/<Projekt> --notes-file …`).

## 7. Mac: Website und Aminet

Website und Aminet wie in [RELEASE.md, Abschnitte 5a und
6](RELEASE.md#5a-web-anleitungen-aktualisieren--pflicht).

## Wenn etwas schiefgeht

- **Windows baut in Schritt 6 nicht oder das Setup ist kaputt:** Fehler auf
  `main` beheben und als 0.15 neu veröffentlichen. Den Tag nicht verschieben
  und keine Setups aus einem anderen Stand anhängen. Das Release 0.14 bleibt
  ohne Windows-Setup; das im Release-Text vermerken.
- **`release.sh`: „Tag gibt es auf dem Server nicht“:** Schritt 4 fehlt oder
  der Tag wurde nicht gepusht.
- **`release.sh`: „kein GitHub-Release“:** Schritt 5 fehlt.
- **Noch einmal bauen:** erst den Ordner `_winbuild/release-0.14` löschen.
