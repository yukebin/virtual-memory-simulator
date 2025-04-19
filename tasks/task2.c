#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

#include "address.h"
#include "page_table.h"
#include "frame_manager.h"
#include "output.h"
#include "task2.h"

void 
run_task2(char *file_name) {
    FILE *file_pointer = fopen(file_name, "r");
    assert(file_pointer);

    page_table_t page_table;
    frames_t frames;
    initialise_page_table(page_table);
    initialise_frames(&frames);

    uint32_t logical_address;
    while (fscanf(file_pointer, "%u", &logical_address) == 1) {
        address_info_t info = get_address_info(logical_address);
        print_task1_output(&info);
        
        paging_status_t page_fault = map_page_to_frame(page_table, info.page_number, &frames);
        uint32_t physical_address = translate_logical_to_physical(info, 
                                        page_table[info.page_number].frame_number);
        
        print_task2_output(&info, page_fault, 
            page_table[info.page_number].frame_number, 
            physical_address);
    }

    fclose(file_pointer);
}