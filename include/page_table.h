#ifndef PAGE_TABLE_H
#define PAGE_TABLE_H

#include <stdint.h>

#define NUM_PAGES 1024

typedef struct {
    int present;           // 1 = present, 0 = not present
    uint32_t frame_number;
} PageTableEntry;

void initialise_page_table(PageTableEntry *page_table);

// int is_page_present(PageTableEntry *page_table, uint32_t page_number);
// void set_page_present(PageTableEntry *page_table, uint32_t page_number, int present);
// uint32_t get_frame_number(PageTableEntry *page_table, uint32_t page_number);
// void set_frame_number(PageTableEntry *page_table, uint32_t page_number, uint32_t frame_number);

#endif