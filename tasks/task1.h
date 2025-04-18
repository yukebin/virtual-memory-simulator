#ifndef TASK1_H
#define TASK1_H

void run_task1(char *file_name);
void extract_page_and_offset(uint32_t logical_address, uint32_t *page_number, uint32_t *offset);

#endif