#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include "task1.h"

#define LOGICAL_MASK 0x3FFFFF         // 22 bits: mask to ignore upper 10 bits
#define PAGE_BITS    10
#define OFFSET_BITS  12
#define OFFSET_MASK  ((1 << OFFSET_BITS) - 1)   // 0xFFF
#define PAGE_MASK    ((1 << PAGE_BITS) - 1)     // 0x3FF

void extract_page_and_offset(uint32_t logical_address, uint32_t *page_number, uint32_t *offset);

void
run_task1(char *file_name) {
    FILE *file_pointer = fopen(file_name, "r");
    assert(file_pointer);

    uint32_t logical_address;
    while (fscanf(file_pointer, "%u", &logical_address) == 1) {
        uint32_t page_number, offset;
        extract_page_and_offset(logical_address, &page_number, &offset);
        printf("logical-address=%u,page-number=%u,offset=%u\n", logical_address, page_number, offset);
    }
}

void
extract_page_and_offset(uint32_t logical_address, uint32_t *page_number, uint32_t *offset) {
    uint32_t masked = logical_address & LOGICAL_MASK;  // for safety
    *page_number = (masked >> 12) & PAGE_MASK;         // & PAGE_MASK for safety
    *offset = masked & OFFSET_MASK;
}