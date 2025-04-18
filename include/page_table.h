#ifndef PAGE_TABLE_H
#define PAGE_TABLE_H

#include <stdint.h>
#include "frame_manager.h"

#define NUM_PAGES 1024

typedef enum {
    PAGE_HIT,
    PAGE_FAULT,
    NO_FREE_FRAMES
} paging_status_t;

typedef struct {
    int present; // 1 = present, 0 = not present
    uint32_t frame_number;
} page_table_entry_t;

typedef page_table_entry_t page_table_t[NUM_PAGES];

/* Function to initialise the page table. */
void initialise_page_table(page_table_entry_t *page_table);

/* Function to map a virtual page to a physical frame if not already present, */
paging_status_t map_page_to_frame(page_table_entry_t *page_table, uint32_t page_number, frames_t *frames);

#endif