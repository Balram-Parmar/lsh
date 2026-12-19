# lsh - a small Unix shell
#
# Usage:
#   make          build ./lsh
#   make test     build and run the integration tests
#   make clean    remove build artifacts
#   make install  install to $(PREFIX)/bin (default /usr/local)

CC       ?= cc
CFLAGS   ?= -O2 -g
CFLAGS   += -std=c99 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iinclude -D_POSIX_C_SOURCE=200809L
LDFLAGS  ?=
LDLIBS   ?=

PREFIX   ?= /usr/local
BINDIR   ?= $(PREFIX)/bin

SRC := $(wildcard src/*.c)
OBJ := $(SRC:.c=.o)
DEP := $(OBJ:.o=.d)
BIN := lsh

.PHONY: all clean test install uninstall

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)

src/%.o: src/%.c include/lsh.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c -o $@ $<

-include $(DEP)

test: $(BIN)
	sh tests/run_tests.sh ./$(BIN)

install: $(BIN)
	install -d $(DESTDIR)$(BINDIR)
	install -m 755 $(BIN) $(DESTDIR)$(BINDIR)/$(BIN)

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(BIN)

clean:
	rm -f $(BIN) $(OBJ) $(DEP)
