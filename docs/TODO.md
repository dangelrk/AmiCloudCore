# ToDo (Core, AmiCloud, AmiOwnCloud, AmiVCS, AmiDevIDE)

Die **eine** Liste offener Punkte für alle Ami-Projekte. Die Projekte
verweisen hierher, statt eigene Listen zu führen. Ideen, die (noch) nicht
beauftragt sind, stehen in der [Wunschliste](WUNSCHLISTE.md).

## Offen

### Alle Amiga-Programme

- **Nur unter OS 3.2.3 im Emulator getestet.** OS 3.1 und 3.9
  (Installer 43.x, älteres `Version`, `lha`) und echte Hardware sind
  ungetestet (RELEASE.md §7).

### AmiCloud

- **Sicherung unter `T:` kann unvollständig sein.** Reicht der Platz dort
  nicht, bleibt von einer nicht hochgeladenen Datei nur ein Teil, ohne Hinweis
  (`save_unsaved()` in `worker.c` prüft `Write()` nicht). Gilt auch für
  `OWNCLOUD:`.

### AmiOwnCloud

- **Abgleich bricht ab, wenn der Zielordner auf dem Server fehlt.**
  `amiowncloud-sync` meldet dann nur „nicht lesbar“, statt den Ordner
  anzulegen oder klar zu sagen, dass es ihn nicht gibt (seit 0.1 so).
- **AmiOwnCloudPrefs und AmiCloudPrefs zeigen das Passwort im Klartext.**
  Das Feld sollte verdeckt sein (MUIA_String_Secret).

### Release-Ablauf

- **`make server-test` braucht php und MariaDB** auf dem Bau-Rechner.
  Ausweg: `tools/servertest.py` per ssh auf dem Webserver laufen lassen
  (Wegwerf-Ordner, eigene MariaDB-Instanz); ein make-Ziel dafür fehlt.

### AmiDevIDE

- Derzeit keine offenen Punkte.

## Erledigt

- **Zeitzone in AmiOwnCloud auf dem Amiga geprüft** (13.12.2026, 0.13 mit
  AmiSSL 6.2 in Amiberry): Ein zweiter Abgleich direkt nach dem ersten
  überträgt nichts mehr („2 unverändert“).

- **Zeitzone in `amicloud-sync` und im MUI-Commander (Amiga)**, bekannt seit
  27.09.2026: Beide rufen nach dem Laden der Konfiguration
  `localfs_set_tz(cfg.gmt_offset, cfg.dst)` auf, wie `amicloud-shell`.
  `amicloud-sync` seit 0.2, der Commander seit 0.9.
- **Zeitzone in `AmiOwnCloudSync` und `amiowncloud-sync` (Amiga)**, bekannt
  seit 27.09.2026: `gmt_offset`/`dst` in beiden Konfigurationen und in
  `AmiOwnCloudPrefs`, Aufruf von `localfs_set_tz()` nach dem Laden. Nur die
  Prüfung auf dem Amiga steht noch aus (siehe oben).
