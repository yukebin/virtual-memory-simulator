#include <string.h>
#include "page_table.h"

void 
initialise_page_table(PageTableEntry *page_table) {
    memset(page_table, 0, NUM_PAGES * sizeof(PageTableEntry));
}

// int 
// is_page_present(PageTableEntry *page_table, uint32_t page_number) {
//     return page_table[page_number].present;
// }

// void 
// set_page_present(PageTableEntry *page_table, uint32_t page_number, int present) {
//     page_table[page_number].present = present;
// }

// uint32_t 
// get_frame_number(PageTableEntry *page_table, uint32_t page_number) {
//     return page_table[page_number].frame_number;
// }

// void 
// set_frame_number(PageTableEntry *page_table, uint32_t page_number, uint32_t frame_number) {
//     page_table[page_number].frame_number = frame_number;
// }