#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "task1.h"
#include "task2.h"
#include "task3.h"
#include "task4.h"

typedef void (*task_func)(char *file_name);

typedef struct {
    const char *name;
    task_func run;
} Task;

int 
main(int argc, char *argv[]) {
    assert(argc == 5);

    char *file_name = argv[2];
    char *task_name = argv[4];

    Task tasks[] = {
        {"task1", run_task1},
        {"task2", run_task2},
        {"task3", run_task3},
        {"task4", run_task4}
    };

    size_t task_count = sizeof(tasks) / sizeof(Task);
    for (size_t i = 0; i < task_count; i++) {
        if (strcmp(task_name, tasks[i].name) == 0) {
            tasks[i].run(file_name);
            return EXIT_SUCCESS;
        }
    }

    fprintf(stderr, "Unknown task: %s\n", task_name);
    return EXIT_FAILURE;
}