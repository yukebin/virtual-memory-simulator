#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#include "address.h"
#include "output.h"
#include "task1.h"

void 
run_task1(char *file_name) {
    FILE *file_pointer = fopen(file_name, "r");
    assert(file_pointer);

    uint32_t logical_address;
    while (fscanf(file_pointer, "%u", &logical_address) == 1) {
        address_info_t info = get_address_info(logical_address);
        print_task1_output(&info);
    }

    fclose(file_pointer);
}