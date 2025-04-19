# Directory structure
# - tasks/: contains taskX.c implementations
# - build/: contains object files and the final executable
# - cases/: contains test cases
# - src/:   contains shared module implementations
# - include/: contains shared .h files

EXE = translate
CC = clang
CFLAGS = -Wall -O3 -std=c11 -Iinclude -Itasks
LDFLAGS = -lm

SRC = main.c \
      src/address.c src/page_table.c src/frame_manager.c src/output.c src/tlb.c \
      tasks/task1.c tasks/task2.c tasks/task3.c tasks/task4.c

$(EXE): $(SRC)
	$(CC) $(CFLAGS) -o $(EXE) $(SRC) $(LDFLAGS)

clean:
	rm -f $(EXE)