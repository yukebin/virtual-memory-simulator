#include <stdint.h>
#include <stdio.h>
#include "frame_manager.h"
#include "output.h"

void 
print_task1_output(const AddressInfo *info) {
    printf("logical-address=%u,page-number=%u,offset=%u\n",
           info->logical_address, info->page_number, info->offset);
}

void
print_task2_output(const AddressInfo *info, int page_fault, PageTableEntry *page_entry) {
    int32_t physical_address = page_entry->frame_number * FRAME_SIZE + info->offset;
    printf("page-number=%u,page-fault=%u,frame_number=%u,physical-address=%u\n",
        info->page_number, page_fault, page_entry->frame_number, physical_address);
}