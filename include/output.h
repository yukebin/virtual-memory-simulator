#ifndef OUTPUT_H
#define OUTPUT_H

#include "address.h"

void print_task1_output(const address_info_t *info);

void print_task2_output(const address_info_t *info, int page_fault, uint32_t frame_number, uint32_t physical_address);

void print_task3_output(uint32_t evicted_page, uint32_t freed_frame);

#endif