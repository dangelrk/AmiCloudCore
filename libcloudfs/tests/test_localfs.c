/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Ronny Krueger
 */
/* Unit test for localfs_remove(): files and EMPTY directories, on every
 * system. Works in obj/, also builds with MinGW (make SAN=). */
#include "localfs.h"
#include <stdio.h>

static int g_ok, g_fail;
#define CHECK(c, what) do { if (c) g_ok++; else { g_fail++; printf("FEHLER: %s (Zeile %d)\n", what, __LINE__); } } while (0)

#define DIR_  "obj/t-remove"
#define FILE_ DIR_ "/datei"

int main(void)
{
    FILE *f;

    CHECK(localfs_mkdir(DIR_), "Ordner anlegen");
    f = fopen(FILE_, "wb");
    CHECK(f != NULL, "Datei anlegen");
    if (f) fclose(f);

    CHECK(!localfs_remove(DIR_), "voller Ordner wird nicht geloescht");
    CHECK(localfs_exists(FILE_), "Datei darin ist noch da");
    CHECK(localfs_remove(FILE_), "Datei loeschen");
    CHECK(!localfs_exists(FILE_), "Datei ist weg");
    CHECK(localfs_remove(DIR_), "leeren Ordner loeschen");
    CHECK(!localfs_exists(DIR_), "Ordner ist weg");
    CHECK(!localfs_remove(DIR_), "Fehlendes meldet einen Fehler");

    printf("test_localfs: %d ok, %d fehlgeschlagen\n", g_ok, g_fail);
    return g_fail != 0;
}
