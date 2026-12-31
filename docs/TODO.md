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

- **Einmaliger Hänger beim Hochladen, ungeklärt** (31.12.2026, Emulator):
  `amicloud-worker` blieb bei einer 900-KB-Datei stehen, vor dem ersten
  gesendeten Byte (letzte Log-Zeile `main: dispatching cmd=3`). Über 70
  weitere Läufe waren in Ordnung, auch im Quelltext fand sich nichts. Tritt
  es wieder auf: Bildschirmfoto (Guru?) und Zustand des Worker-Tasks festhalten.

### AmiDevIDE

- Derzeit keine offenen Punkte.

## Erledigt

- **Sicherung unter `T:` bei Platzmangel** (31.12.2026, beide Laufwerke): Eine
  nur zum Teil gesicherte Datei heißt jetzt `incomplete-<Name>`; eine ältere
  vollständige Fassung bleibt dabei erhalten.
- **Abgleich: Zielordner fehlt auf dem Server** (31.12.2026): Der Erstabgleich
  legt auch die Oberordner an. Fehlt der Ordner später oder lässt er sich
  nicht anlegen, sagt die Meldung genau das statt „nicht lesbar“.
- **Passwort in den Prefs-Programmen verdeckt** (31.12.2026): AmiCloudPrefs,
  AmiOwnCloudPrefs und AmiOwnCloudSyncPrefs zeigen Sternchen (GadTools mit
  Edit-Hook, `prefssecret.h`). In der Datei steht es weiter im Klartext.
- **Server-Test ohne php und MariaDB auf dem Bau-Rechner** (31.12.2026):
  `make server-test-ssh SERVER_SSH=<host>`, siehe RELEASE.md.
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
