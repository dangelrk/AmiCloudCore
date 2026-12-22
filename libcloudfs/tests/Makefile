# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Ronny Krueger
#
# Host unit tests for libcloudfs.
#   make         build and run
#   make clean

CC      ?= cc
SAN     ?= -fsanitize=address,undefined -fno-omit-frame-pointer
ROOT     = ../..
CFLAGS   = -std=c99 -D_DEFAULT_SOURCE -g -O1 -Wall -Wextra $(SAN) \
           -I../include/cloudfs -I$(ROOT)/libcloudcore/include/cloudcore
ifeq ($(OS),Windows_NT)
CFLAGS  += -DPLATFORM_WIN
endif
OBJDIR   = obj
BIN      = $(OBJDIR)/test_localfs

.PHONY: all run clean
all: run
run: $(BIN)
	$(BIN)
$(BIN): test_localfs.c ../src/localfs_pc.c | $(OBJDIR)
	$(CC) $(CFLAGS) -o $@ test_localfs.c ../src/localfs_pc.c
$(OBJDIR):
	mkdir -p $@
clean:
	rm -rf $(OBJDIR)
