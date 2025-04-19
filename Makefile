# Directory structure
# - tasks/: contains taskX.c implementations
# - build/: contains object files and the final executable
# - cases/: contains test cases
# - src/:   contains shared module implementations
# - include/: contains shared .h files

EXE = translate
CC = clang

WARN_FLAGS = -Wall -Wextra -Werror -pedantic
CFLAGS = $(WARN_FLAGS) -std=c11 -O3 -ferror-limit=1 \
         -Wno-newline-eof -Wno-unused-parameter -Itasks -Iinclude
LDFLAGS = -lm

SRC := $(shell find . -name '*.c')
OBJ := $(patsubst %.c, build/%.o, $(SRC))

.PHONY: all build clean run format test

all: build

build: $(EXE)

$(EXE): $(OBJ)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build $(EXE)

run: build
	./$(EXE)

test: clean build
	./$(EXE) -f cases/task1/spec.txt -t task1

format:
	find . -name "*.c" -o -name "*.h" | xargs clang-format -style=file -i
