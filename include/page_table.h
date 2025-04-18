#ifndef PAGE_TABLE_H
#define PAGE_TABLE_H

#include <stdint.h>

#define NUM_PAGES 1024

typedef enum {
    PAGE_HIT,
    PAGE_FAULT,
    NO_FREE_FRAMES
} PageMapStatus;

typedef struct {
    int present;           // 1 = present, 0 = not present
    uint32_t frame_number;
} PageTableEntry;

/* Function to initialise the page table. */
void initialise_page_table(PageTableEntry *page_table);

/* Function to map a virtual page to a physical frame if not already present, 
    returning the result of the mapping. */
PageMapStatus map_page(PageTableEntry *page_table, uint32_t page_number, int *frame_used);

#endif