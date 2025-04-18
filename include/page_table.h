#ifndef PAGE_TABLE_H
#define PAGE_TABLE_H

#include <stdint.h>

#define NUM_PAGES 1024
#define PAGE_HIT 0
#define PAGE_FAULT 1

typedef struct {
    int present;           // 1 = present, 0 = not present
    uint32_t frame_number;
} PageTableEntry;

/* Function to initialise the page table. */
void initialise_page_table(PageTableEntry *page_table);

/* Function to fetch the page frame from the page table. 
 * Returns PAGE_HIT if the page is already in memory,
 * PAGE_FAULT if a page fault occurs, and 
 * NO_FREE_FRAMES if there are no free frames available.
 */
int fetch_page_frame(PageTableEntry *page_table, uint32_t page_number, int *frame_used);

#endif