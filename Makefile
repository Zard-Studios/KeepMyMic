CFLAGS ?= -O2 -Wall -Wextra
PREFIX ?= /usr/local

keepmymic: keepmymic.c
	$(CC) $(CFLAGS) -o $@ $< -framework CoreAudio -framework CoreFoundation

install: keepmymic
	install -d $(PREFIX)/bin
	install -m 755 keepmymic $(PREFIX)/bin/keepmymic

clean:
	rm -f keepmymic

.PHONY: install clean
