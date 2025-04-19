#include <limits.h>
#include "tlb.h"

void
initialise_tlb(tlb_t *tlb) {
    for (int i = 0; i < TLB_SIZE; i++) {
        tlb->entries[i].valid = false;
    }
    tlb->time = 0;
    tlb->size = 0;
}

bool
tlb_lookup(tlb_t *tlb, uint32_t page_number, uint32_t *frame_number) {
    tlb->time++;
    for (int i = 0; i < TLB_SIZE; i++) {
        tlb_entry_t *entry = &tlb->entries[i];
        if (entry->valid && entry->page_number == page_number) {
            entry->last_access_time = tlb->time;
            *frame_number = tlb->entries[i].frame_number;
            return true;
        }
    }
    return false;
}

uint32_t
tlb_insert(tlb_t *tlb, uint32_t page_number, uint32_t frame_number) {
    tlb->time++;

    /* Try to find a free slot. */
    for (int i = 0; i < TLB_SIZE; i++) {
        tlb_entry_t *entry = &tlb->entries[i];
        if (!entry->valid) {
            entry->page_number = page_number;
            entry->frame_number = frame_number;
            entry->last_access_time = tlb->time;
            entry->valid = true;
            if (tlb->size < TLB_SIZE) tlb->size++;
            return UINT32_MAX;  // No eviction happened
        }
    }

    /* If no free slot, find the least recently used entry. */
    int lru_index = 0;
    uint64_t min_time = tlb->entries[0].last_access_time;

    for (int i = 1; i < TLB_SIZE; i++) {
        if (tlb->entries[i].last_access_time < min_time) {
            min_time = tlb->entries[i].last_access_time;
            lru_index = i;
        }
    }

    /* Remove the page. */
    uint32_t removed_page = tlb->entries[lru_index].page_number;

    tlb->entries[lru_index].page_number = page_number;
    tlb->entries[lru_index].frame_number = frame_number;
    tlb->entries[lru_index].last_access_time = tlb->time;
    tlb->entries[lru_index].valid = true;

    return removed_page;
}

bool
tlb_flush_page(tlb_t *tlb, uint32_t page_number) {
    for (int i = 0; i < TLB_SIZE; i++) {
        tlb_entry_t *entry = &tlb->entries[i];
        if (entry->page_number == page_number) {
            entry->valid = false; tlb->size--;
            return true;
        }
    }
    return false;
}