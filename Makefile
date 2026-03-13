SHELL := /bin/sh

CC := gcc
CPPFLAGS :=
DEPFLAGS := -MMD -MP
CFLAGS := -Wall -Wextra -Wpedantic -Werror -g -O1
LDFLAGS :=
LDLIBS :=

BUILDDIR := build
EXAMPLESDIR := examples

EXAMPLE_SRCS := $(wildcard $(EXAMPLESDIR)/*.c)
EXAMPLE_BINS := $(patsubst $(EXAMPLESDIR)/%.c,$(BUILDDIR)/$(EXAMPLESDIR)/%,$(EXAMPLE_SRCS))
EXAMPLE_DEPS := $(EXAMPLE_BINS:=.d)

all: examples

examples: $(EXAMPLE_BINS)

$(BUILDDIR)/$(EXAMPLESDIR)/%: $(EXAMPLESDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(DEPFLAGS) -MF $@.d -MT $@ $(CFLAGS) $< -o $@ $(LDFLAGS) $(LDLIBS)

clean:
	rm -rf $(BUILDDIR)

-include $(EXAMPLE_DEPS)

.PHONY: all examples clean
