#ifndef ADDRESS_H
#define ADDRESS_H

#include <stdint.h>

/* Struct to store logical address and its parts. */
typedef struct {
    uint32_t logical_address;
    uint32_t page_number;
    uint32_t offset;
} AddressInfo;

/* Function to parse a logical address into page number and offset. */
AddressInfo get_address_info(uint32_t logical_address);

/* Function to print the Task 1 output line */
void print_task1_output(const AddressInfo *info);

#endif