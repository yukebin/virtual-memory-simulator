#ifndef OUTPUT_H
#define OUTPUT_H

#include "address.h"
#include "page_table.h"
#include "memory.h"

void print_task1_output(const AddressInfo *info);

void print_task2_output(const AddressInfo *info, int page_fault, uint32_t frame_number, uint32_t physical_address);

void print_task3_output(uint32_t evicted_page, uint32_t freed_frame);

#endif