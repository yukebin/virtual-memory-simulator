#include <string.h>
#include <stdbool.h>
#include "page_table.h"

static bool handle_eviction_if_needed(page_table_entry_t *page_table, frames_t *frames);
static void update_page_table_entry(page_table_entry_t *entry, uint32_t frame_number);

void 
initialise_page_table(page_table_entry_t *page_table) {
    memset(page_table, 0, NUM_PAGES * sizeof(page_table_entry_t));
}

paging_status_t
map_page_to_frame(page_table_entry_t *page_table, uint32_t page_number, frames_t *frames) {
    if (page_table[page_number].present) {
        return PAGE_HIT;
    }

    /* Handle eviction if necessary. */
    bool evicted = handle_eviction_if_needed(page_table, frames);

    /* Allocate a frame for the page. */
    uint32_t frame_number = allocate_frame(frames, page_number);

    /* Update the page table entry. */
    update_page_table_entry(&page_table[page_number], frame_number);

    /* Return the appropriate status. */
    return evicted ? NO_FREE_FRAMES : PAGE_FAULT;
}

/* Helper function to handle eviction if frames are full. */
static bool 
handle_eviction_if_needed(page_table_entry_t *page_table, frames_t *frames) {
    if (is_frames_full(frames)) {
        uint32_t evicted_page = evict_page(frames);
        page_table[evicted_page].present = 0;
        return true;
    }
    return false;
}

/* Helper function to update a page table entry. */
static void 
update_page_table_entry(page_table_entry_t *entry, uint32_t frame_number) {
    entry->present = 1;
    entry->frame_number = frame_number;
}