#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "page_table.h"
#include "frame_manager.h"
#include "output.h"
#include "task2.h"

void run_task2(char *file_name) {
    FILE *file_pointer = fopen(file_name, "r");
    assert(file_pointer);

    PageTableEntry page_table[NUM_PAGES];
    initialise_page_table(page_table);
    int frame_used[NUM_FRAMES] = {0};

    uint32_t logical_address;
    while (fscanf(file_pointer, "%u", &logical_address) == 1) {
        AddressInfo info = get_address_info(logical_address);
        print_task1_output(&info);
        
        int page_fault = fetch_page_frame(page_table, info.page_number, frame_used);
        uint32_t physical_address = translate_logical_to_physical(info, page_table[info.page_number].frame_number);
        
        print_task2_output(&info, page_fault, 
            page_table[info.page_number].frame_number, 
            physical_address);
    }

    fclose(file_pointer);
}