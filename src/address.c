#include <stdio.h>
#include "address.h"

#define LOGICAL_MASK 0x3FFFFF         // 22 bits: mask to ignore upper 10 bits
#define OFFSET_BITS  12
#define OFFSET_MASK  ((1 << OFFSET_BITS) - 1)   // 0xFFF
#define PAGE_MASK    ((1 << 10) - 1)            // 0x3FF

AddressInfo get_address_info(uint32_t logical_address) {
    uint32_t masked = logical_address & LOGICAL_MASK;
    AddressInfo info;
    info.logical_address = logical_address;
    info.page_number = (masked >> OFFSET_BITS) & PAGE_MASK; // PAGE_MASK is for safe shifting
    info.offset = masked & OFFSET_MASK;
    return info;
}

void print_task1_output(const AddressInfo *info) {
    printf("logical-address=%u,page-number=%u,offset=%u\n",
           info->logical_address, info->page_number, info->offset);
}