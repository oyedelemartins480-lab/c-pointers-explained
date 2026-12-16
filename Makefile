CC     ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -g
SAN    := -fsanitize=address,undefined -fno-omit-frame-pointer

LESSONS := $(basename $(notdir $(wildcard lessons/*.c)))
BINS    := $(addprefix bin/,$(LESSONS))

all: $(BINS)

bin/%: lessons/%.c
	@mkdir -p bin
	$(CC) $(CFLAGS) $(SAN) $< -o $@

# make run N=03
run: all
	@./bin/$(N)_*

# Every lesson must run without errors or leaks, and match its saved output.
check: all
	@for l in $(LESSONS); do \
	  ./bin/$$l > bin/$$l.out || exit 1; \
	  diff -u expected/$$l.txt bin/$$l.out || exit 1; \
	  echo "ok  $$l"; \
	done

clean:
	rm -rf bin

.PHONY: all run check clean
