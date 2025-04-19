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
run_task3(char *file_name) {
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
        
        paging_status_t paging_status = map_page_to_frame(page_table, info.page_number, &frames);
        if (paging_status == NO_FREE_FRAMES) {
            uint32_t evicted_page = frames.recently_evicted_page;
            uint32_t frame_number = page_table[evicted_page].frame_number;
            print_task3_output(evicted_page, frame_number);
        }

        /* Map NO_FREE_FRAMES to PAGE_FAULT for printing purposes. */
        paging_status_t print_status = (paging_status == NO_FREE_FRAMES) ? PAGE_FAULT : paging_status;

        uint32_t physical_address = translate_logical_to_physical(info, 
            page_table[info.page_number].frame_number);

        print_task2_output(&info, print_status, 
            page_table[info.page_number].frame_number, 
            physical_address);
    }

    fclose(file_pointer);
}