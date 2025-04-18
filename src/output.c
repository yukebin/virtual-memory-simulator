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
print_task2_output(const AddressInfo *info, int page_fault, int frame_number, uint32_t physical_address) {
    printf("page-number=%u,page-fault=%u,frame-number=%u,physical-address=%u\n",
        info->page_number, page_fault, frame_number, physical_address);
}

// void
// print_task3_output(const AddressInfo *info, int page_fault, int frame_number, uint32_t physical_address) {
//     printf("evicted-page=%u,freed-frame=%u\n",
//         info->page_number, page_fault, frame_number, physical_address);
// }