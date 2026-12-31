# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Ronny Krueger
#
# Host unit test for the password field's edit logic (prefssecret.h), with
# AddressSanitizer and UndefinedBehaviorSanitizer.   make / make SAN= / make clean

CC      ?= cc
SAN     ?= -fsanitize=address,undefined -fno-omit-frame-pointer
CFLAGS   = -std=c99 -g -O1 -Wall -Wextra $(SAN) -I../include/common
OBJDIR   = obj
BIN      = $(OBJDIR)/test_prefssecret

.PHONY: all run clean
all: run
run: $(BIN)
	$(BIN)
$(BIN): test_prefssecret.c ../include/common/prefssecret.h | $(OBJDIR)
	$(CC) $(CFLAGS) -o $@ test_prefssecret.c
$(OBJDIR):
	mkdir -p $@
clean:
	rm -rf $(OBJDIR)
