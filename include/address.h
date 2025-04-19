#ifndef ADDRESS_H
#define ADDRESS_H

#include <stdint.h>

/* Struct to store logical address and its parts. */
typedef struct {
    uint32_t logical_address;
    uint32_t page_number;
    uint32_t offset;
} address_info_t;

/* Function to parse a logical address into page number and offset. */
address_info_t get_address_info(uint32_t logical_address);

/* Function to translate logical to physical address. */
uint32_t translate_logical_to_physical(address_info_t logical_address, uint32_t frame_number);

#endif