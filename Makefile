# Directory structure
# - tasks/: contains taskX.c implementations
# - build/: contains object files and the final executable
# - cases/: contains test cases
# - src/:   contains shared module implementations
# - include/: contains shared .h files

EXE = translate
CC = clang
CFLAGS = -Wall -Wextra -Werror -Wno-newline-eof -Wno-unused-parameter -pedantic -std=c11 -O3 -ferror-limit=1 -Itasks -Iinclude
LDFLAGS = -lm

# Automatically find all .c files
SRC := $(shell find . -name '*.c')
OBJ := $(patsubst %.c, build/%.o, $(SRC))

.PHONY: all build clean run format

all: build

build: $(EXE)

$(EXE): $(OBJ)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Pattern rule: .c -> build/.o
build/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build $(EXE)

run: build
	./$(EXE)

format:
	find . -name "*.c" -o -name "*.h" | xargs clang-format -style=file -i./translate -f cases/task1/spec.txt -t task1
