#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Ronny Krueger
#
# guide-parity.py -- checks that two language versions of an AmigaGuide
# manual have the same structure: the same nodes in the same order, and in
# every node the same link targets (in order) and the same @prev/@next/
# @toc. Only titles and text may differ. Catches a translation that lost a
# node or a link, or a German manual that got a new section the English one
# does not have yet.
#
# Usage: python3 core/tools/guide-parity.py docs/user/X.guide docs/user/X_english.guide
#        ("make check-guide" calls it for every *_english.guide)
import re, sys

LINK = re.compile(r'@\{"[^"]*"\s+link\s+("?)([^"\s}]+)\1', re.I)
NAV = re.compile(r'^@(prev|next|toc)\s+("?)([^"\s]+)\2', re.I)


def structure(path):
    txt = open(path, 'rb').read().decode('latin-1')
    nodes, cur = [], None
    for line in txt.split('\n'):
        m = re.match(r'@node\s+("?)([^"\s]+)\1', line, re.I)
        if m:
            cur = [m.group(2).lower(), [], {}]
            nodes.append(cur)
            continue
        if cur is None:
            continue
        if re.match(r'@endnode', line, re.I):
            cur = None
            continue
        m = NAV.match(line)
        if m:
            cur[2][m.group(1).lower()] = m.group(3).lower()
        cur[1].extend(t.lower() for _, t in LINK.findall(line))
    return nodes


def main():
    if len(sys.argv) != 3:
        print(__doc__ or "usage: guide-parity.py A.guide B.guide")
        return 2
    a, b = structure(sys.argv[1]), structure(sys.argv[2])
    ok = True
    na, nb = [n[0] for n in a], [n[0] for n in b]
    if na != nb:
        ok = False
        print(f"nodes differ: {len(na)} vs {len(nb)}")
        for x in [x for x in na if x not in nb]:
            print(f"  only in {sys.argv[1]}: {x}")
        for x in [x for x in nb if x not in na]:
            print(f"  only in {sys.argv[2]}: {x}")
        if set(na) == set(nb):
            print("  same nodes, different order")
    bmap = {n[0]: n for n in b}
    for name, links, nav in a:
        other = bmap.get(name)
        if not other:
            continue
        if links != other[1]:
            ok = False
            print(f"node {name}: links differ")
            print(f"  {sys.argv[1]}: {' '.join(links)}")
            print(f"  {sys.argv[2]}: {' '.join(other[1])}")
        if nav != other[2]:
            ok = False
            print(f"node {name}: @prev/@next/@toc differ: {nav} vs {other[2]}")
    print("OK" if ok else "FEHLER")
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
