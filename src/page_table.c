#include <string.h>
#include "frame_manager.h"
#include "page_table.h"

void 
initialise_page_table(PageTableEntry *page_table) {
    memset(page_table, 0, NUM_PAGES * sizeof(PageTableEntry));
}

int
fetch_page_frame(PageTableEntry *page_table, uint32_t page_number, int *frame_used) {
    if (page_table[page_number].present) {
        return PAGE_HIT;
    }
    
    /* Allocate a new frame for the page. */
    int frame_number = allocate_next_free_frame(frame_used);
    if (frame_number == NO_FREE_FRAMES) {
        return NO_FREE_FRAMES;
    }
    
    /* Update the page table entry. */
    page_table[page_number].present = 1;
    page_table[page_number].frame_number = frame_number;
    
    return PAGE_FAULT;
}