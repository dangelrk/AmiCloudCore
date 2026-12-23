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

- **`AMICLOUD:` hängt bei abgelehnten Zugangsdaten.** Lehnt der Server die
  Anmeldung ab (401), kommt ein Zugriff auf das Laufwerk (Testskript mit
  `Info`, `Dir`, `Type`) nicht zurück, auch nicht mit Ctrl-C. Gefunden am
  23.12.2026 mit 0.14 in Amiberry; der Handler-Code ist seit 0.13 unverändert.
  Mit gültigen Zugangsdaten läuft alles.

### AmiOwnCloud

- **Abgleich bricht ab, wenn der Zielordner auf dem Server fehlt.**
  `amiowncloud-sync` meldet dann nur „nicht lesbar“, statt den Ordner
  anzulegen oder klar zu sagen, dass es ihn nicht gibt (seit 0.1 so).
- **AmiOwnCloudPrefs und AmiCloudPrefs zeigen das Passwort im Klartext.**
  Das Feld sollte verdeckt sein (MUIA_String_Secret).

### Release-Ablauf

- **AmiSuite-Gesamtarchiv ohne make-Ziel.** Wird von Hand gebaut
  (RELEASE.md §3). Ein Ziel `make suite` im Projekt AmiCloud wäre sinnvoll.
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
