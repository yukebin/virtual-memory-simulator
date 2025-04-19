#ifndef TLB_H
#define TLB_H

#include <stdint.h>
#include <stdbool.h>

#define TLB_SIZE 32

typedef struct {
    uint32_t page_number;
    uint32_t frame_number;
    uint64_t last_access_time; // For LRU replacement policy
    bool valid;
} tlb_entry_t;

typedef struct {
    tlb_entry_t entries[TLB_SIZE];
    uint64_t time;  // Global time for LRU replacement
    int size;
} tlb_t;

void initialise_tlb(tlb_t *tlb);
bool tlb_lookup(tlb_t *tlb, uint32_t page_number, uint32_t *frame_number);
uint32_t tlb_insert(tlb_t *tlb, uint32_t page_number, uint32_t frame_number);
bool tlb_flush_page(tlb_t *tlb, uint32_t page_number);

#endif