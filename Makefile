PREFIX ?= /usr/local

CFLAGS += -std=c99

SRCDIR = src
WRKDIR = build

SRC = $(wildcard $(SRCDIR)/*.c)
OBJ = ${patsubst $(SRCDIR)/%.c, $(WRKDIR)/%.o, $(SRC)}

all: berry

$(WRKDIR)/%.o: $(SRCDIR)/%.c | $(WRKDIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(WRKDIR):
	mkdir -p $(WRKDIR)

berry: $(OBJ)
	$(CC) -o $@ $(OBJ) $(LDFLAGS)

clean:
	rm -rf $(WRKDIR) berry

install:
	mkdir -p $(DESTDIR)$(PREFIX)/bin
	install -Dm755 berry $(DESTDIR)$(PREFIX)/bin/berry

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/berry

.PHONY: all clean install uninstall
