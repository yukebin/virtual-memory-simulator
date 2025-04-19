#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <limits.h>

#include "address.h"
#include "page_table.h"
#include "frame_manager.h"
#include "output.h"
#include "tlb.h"

void 
run_task4(char *file_name) {
    FILE *file_pointer = fopen(file_name, "r");
    assert(file_pointer);

    page_table_t page_table;
    frames_t frames;
    tlb_t tlb;

    initialise_page_table(page_table);
    initialise_frames(&frames);
    initialise_tlb(&tlb);

    uint32_t logical_address;
    while (fscanf(file_pointer, "%u", &logical_address) == 1) {
        address_info_t info = get_address_info(logical_address);
        print_task1_output(&info);

        uint32_t frame_number;
        bool tlb_hit = tlb_lookup(&tlb, info.page_number, &frame_number);

        if (tlb_hit) {
            uint32_t physical_address = translate_logical_to_physical(info, frame_number);
            printf("tlb-hit=1,page-number=%u,frame=%u,physical-address=%u\n",
                   info.page_number, frame_number, physical_address);
            continue;
        } else {
            printf("tlb-hit=0,page-number=%u,frame=none,physical-address=none\n",
                   info.page_number);
        }

        paging_status_t status = map_page_to_frame(page_table, info.page_number, &frames);

        if (status == NO_FREE_FRAMES) {
            uint32_t evicted_page = frames.recently_evicted_page;
            uint32_t freed_frame = page_table[evicted_page].frame_number;
            print_task3_output(evicted_page, freed_frame);

            if (tlb_flush_page(&tlb, evicted_page)) {
                printf("tlb-flush=%u,tlb-size=%d\n", evicted_page, tlb.size);
            }
        }

        frame_number = page_table[info.page_number].frame_number;

        uint32_t removed_page = tlb_insert(&tlb, info.page_number, frame_number);
        if (removed_page == UINT32_MAX) {
            printf("tlb-remove=none,tlb-add=%u\n", info.page_number);
        } else {
            printf("tlb-remove=%u,tlb-add=%u\n", removed_page, info.page_number);
        }

        uint32_t physical_address = translate_logical_to_physical(info, frame_number);
        int page_fault = (status != PAGE_HIT);
        print_task2_output(&info, page_fault, frame_number, physical_address);
    }

    fclose(file_pointer);
}
