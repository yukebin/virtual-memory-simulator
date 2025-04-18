#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "page_table.h"
#include "output.h"
#include "task2.h"

#define NUM_FRAMES 256

void run_task2(char *file_name) {
    FILE *file_pointer = fopen(file_name, "r");
    assert(file_pointer);

    PageTableEntry page_table[NUM_PAGES];
    initialise_page_table(page_table);
    int frame_used[NUM_FRAMES] = {0};

    uint32_t logical_address;
    while (fscanf(file_pointer, "%u", &logical_address) == 1) {
        AddressInfo info = get_address_info(logical_address);
        int page_fault = 0;
        if(!page_table[info.page_number].present) {
            page_table[info.page_number].present = 1;
            page_fault = 1;
            for (int i = 0; i < NUM_FRAMES; i++) {
                if (!frame_used[i]) {
                    page_table[info.page_number].frame_number = i;
                    frame_used[i] = 1; // allocated
                    break;
                }
            }
        }
        
        print_task1_output(&info);
        print_task2_output(&info, page_fault, &page_table[info.page_number]);
    }

    fclose(file_pointer);
}