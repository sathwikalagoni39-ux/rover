CC ?= cc
WARN = -std=c17 -Wall -Wextra -Werror
LIB = fw/lib/status.c fw/lib/status.h

.PHONY: test demo
test: build/test_status
	./build/test_status

demo: build/status_demo
	./build/status_demo

build/test_status: tests/test_status.c $(LIB) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) -Ifw/lib fw/lib/status.c $< $(LDFLAGS) -o $@

build/status_demo: tools/status_demo.c $(LIB) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) -Ifw/lib fw/lib/status.c $< $(LDFLAGS) -o $@

build:
	mkdir -p $@
