/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Ronny Krueger
 *
 * test_prefssecret.c -- prefssecret.h against a small model of what
 * Intuition does to a string gadget: random edits on a plain text and, the
 * same ones, on the masked field; both must always hold the same text.
 */
#include "prefssecret.h"

#include <stdio.h>
#include <stdlib.h>

static int g_bad;
#define CHECK(c) do { if (!(c)) { printf("  %s:%d: %s\n", __FILE__, __LINE__, #c); g_bad++; } } while (0)

static void splice(char *s, int at, int del, const char *ins)
{
    int l = (int)strlen(ins);
    memmove(s + at + l, s + at + del, strlen(s + at + del) + 1);
    memcpy(s + at, ins, (size_t)l);
}

static int only_stars(const char *s) { return strspn(s, "*") == strlen(s); }

int main(void)
{
    static const char chars[] = "ab*Z9 \xE4-";
    PrefsSecret sec;
    char plain[600], gad[600], old[600];
    int round, step;

    srand(1);
    for (round = 0; round < 2000; round++) {
        int max = 1 + rand() % 40, pos;
        prefs_secret_init(&sec, round % 3 ? "ge*heim" : "", (size_t)max);
        strcpy(plain, sec.text);
        memset(gad, '*', strlen(plain)); gad[strlen(plain)] = '\0';
        pos = 0;
        for (step = 0; step < 60; step++) {
            int n = (int)strlen(plain), k, ok, repl = 0, i;
            char ins[8];
            strcpy(old, gad);
            switch (rand() % 6) {
            case 0: case 1:                          /* type or paste 1..5 characters */
                k = rand() % 4 ? 1 : 1 + rand() % 5;
                if (n + k > max) continue;
                for (i = 0; i < k; i++) ins[i] = chars[rand() % (int)(sizeof(chars) - 1)];
                ins[k] = '\0';
                if (k > 1 && only_stars(ins)) ins[0] = 'x';   /* refused, see below */
                splice(plain, pos, 0, ins); splice(gad, pos, 0, ins); pos += k;
                break;
            case 2:                                  /* delete forward */
                k = n - pos ? rand() % (n - pos + 1) : 0;
                splice(plain, pos, k, ""); splice(gad, pos, k, "");
                break;
            case 3:                                  /* delete backward */
                k = pos ? rand() % (pos + 1) : 0;
                pos -= k; splice(plain, pos, k, ""); splice(gad, pos, k, "");
                break;
            case 4:                                  /* replace mode */
                if (pos >= n) continue;
                ins[0] = chars[rand() % (int)(sizeof(chars) - 1)]; ins[1] = '\0';
                splice(plain, pos, 1, ins); splice(gad, pos, 1, ins); pos++; repl = 1;
                break;
            default:
                pos = rand() % (n + 1);
                break;
            }
            ok = prefs_secret_edit(&sec, gad, pos, repl, 0);
            CHECK(ok);
            CHECK(strcmp(sec.text, plain) == 0);
            CHECK(sec.len == (int)strlen(plain));
            CHECK(only_stars(gad) && strlen(gad) == strlen(plain));
            if (g_bad) return 1;
        }
    }

    /* refused, and nothing changed */
    prefs_secret_init(&sec, "geheim", 10);
    strcpy(gad, "x*****y"); CHECK(!prefs_secret_edit(&sec, gad, 7, 0, 0));
    strcpy(gad, "******");  CHECK(!prefs_secret_edit(&sec, gad, 0, 0, 1));
    strcpy(gad, "***********"); CHECK(!prefs_secret_edit(&sec, gad, 11, 0, 0));
    strcpy(gad, "********"); CHECK(!prefs_secret_edit(&sec, gad, 1, 0, 0));
    CHECK(strcmp(sec.text, "geheim") == 0);
    strcpy(gad, "*********"); CHECK(!prefs_secret_edit(&sec, gad, 3, 0, 0));   /* pasted mask */
    CHECK(strcmp(sec.text, "geheim") == 0);
    /* clear */
    strcpy(gad, ""); CHECK(prefs_secret_edit(&sec, gad, 0, 0, 0));
    CHECK(sec.len == 0 && sec.text[0] == '\0');
    /* longer than the field */
    prefs_secret_init(&sec, "0123456789", 4);
    CHECK(strcmp(sec.text, "0123") == 0);

    printf(g_bad ? "test_prefssecret: %d Fehler\n" : "test_prefssecret: in Ordnung\n", g_bad);
    return g_bad != 0;
}
