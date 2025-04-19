#include <stdio.h>
#include "address.h"

#define LOGICAL_MASK 0x3FFFFF         // 22 bits: mask to ignore upper 10 bits
#define OFFSET_BITS  12
#define OFFSET_MASK  ((1 << OFFSET_BITS) - 1)   // 0xFFF
#define PAGE_MASK    ((1 << 10) - 1)            // 0x3FF

address_info_t 
get_address_info(uint32_t logical_address) {
    uint32_t masked = logical_address & LOGICAL_MASK;
    address_info_t info;
    info.logical_address = logical_address;
    info.page_number = (masked >> OFFSET_BITS) & PAGE_MASK; // PAGE_MASK is for safe shifting
    info.offset = masked & OFFSET_MASK;
    return info;
}

uint32_t
translate_logical_to_physical(address_info_t logical_address, uint32_t frame_number) {
    return (frame_number << OFFSET_BITS) | logical_address.offset;
}