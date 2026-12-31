/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Ronny Krueger
 */
#ifndef PREFSSECRET_H
#define PREFSSECRET_H

/*
 * prefssecret.h -- the text behind a password field that shows asterisks
 * (prefsgui_field_password()). No Amiga types in the edit logic, so
 * common/tests/ can run it on the host.
 */

#include <stddef.h>
#include <string.h>

#ifdef PLATFORM_AMIGA
#include <utility/hooks.h>
#endif

#define PREFS_SECRET_MAX 256

typedef struct {
    char text[PREFS_SECRET_MAX];
    int  len;
    int  max;               /* longest text, without the NUL */
#ifdef PLATFORM_AMIGA
    struct Hook hook;       /* must live as long as the gadget */
#endif
} PrefsSecret;

static void prefs_secret_init(PrefsSecret *s, const char *initial, size_t max)
{
    if (max > PREFS_SECRET_MAX - 1) max = PREFS_SECRET_MAX - 1;
    memset(s->text, 0, sizeof(s->text));
    if (initial) strncpy(s->text, initial, max);
    s->len = (int)strlen(s->text);
    s->max = (int)max;
}

/* `work` is what the gadget would contain after the edit: asterisks, plus
 * whatever was just typed or pasted, which ends at the cursor `pos`.
 * Applies the same edit to the secret and masks `work` again. `replaced`:
 * the character before the cursor was overwritten (a typed asterisk could
 * not be told from the mask otherwise). `undo` is refused: the gadget's
 * undo buffer only knows asterisks. Returns 0, with nothing changed, if
 * the edit is not understood. */
static int prefs_secret_edit(PrefsSecret *s, char *work, int pos, int replaced, int undo)
{
    int n = (int)strlen(work), from, ins, i;
    int del = 0;

    if (undo || n > s->max || pos < 0 || pos > n) return 0;
    if (n > s->len) {                    /* typed or pasted */
        ins = n - s->len;
        from = pos - ins;
    } else if (n < s->len) {             /* deleted at the cursor */
        ins = 0;
        from = pos;
        del = s->len - n;
    } else if (replaced && pos > 0) {
        ins = del = 1;
        from = pos - 1;
    } else {                             /* cursor moved, or nothing */
        ins = 0;
        from = pos;
    }
    if (from < 0) return 0;
    for (i = 0; i < n; i++)              /* everything else must be mask */
        if (work[i] != '*' && (i < from || i >= from + ins)) return 0;

    /* several asterisks at once are a copy of the mask (paste, somebody
     * else's undo), not a password */
    if (ins > 1 && (int)strspn(work + from, "*") >= ins) return 0;

    memmove(s->text + from + ins, s->text + from + del, (size_t)(s->len - from - del) + 1);
    memcpy(s->text + from, work + from, (size_t)ins);
    memset(work, '*', (size_t)n);
    s->len = n;
    return 1;
}

#endif /* PREFSSECRET_H */
