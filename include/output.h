#ifndef OUTPUT_H
#define OUTPUT_H

#include "address.h"
#include "page_table.h"
#include "memory.h"

void print_task1_output(const AddressInfo *info);

void print_task2_output(const AddressInfo *info, int page_fault, PageTableEntry *page_entry);

#endif