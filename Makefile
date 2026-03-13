SHELL := /bin/sh

CC := gcc
CPPFLAGS :=
CFLAGS := -Wall -Wextra -Wpedantic -Werror -g -O1
LDFLAGS :=
LDLIBS :=

BUILDDIR := build
EXAMPLESDIR := examples

EXAMPLE_SRCS := $(wildcard $(EXAMPLESDIR)/*.c)
EXAMPLE_BINS := $(patsubst $(EXAMPLESDIR)/%.c,$(BUILDDIR)/$(EXAMPLESDIR)/%,$(EXAMPLE_SRCS))

all: examples

examples: $(EXAMPLE_BINS)

$(BUILDDIR)/$(EXAMPLESDIR)/%: $(EXAMPLESDIR)/%.c sv.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@ $(LDFLAGS) $(LDLIBS)

clean:
	rm -rf $(BUILDDIR)

.PHONY: all examples clean
