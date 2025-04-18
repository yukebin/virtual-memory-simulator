#ifndef FRAME_MANAGER_H
#define FRAME_MANAGER_H

#define NUM_FRAMES    256
#define FRAME_SIZE   4096
#define NO_FREE_FRAMES -1

int allocate_next_free_frame(int *frame_used);

#endif