#ifndef FRAME_MANAGER_H
#define FRAME_MANAGER_H

#include <stdint.h>
#include <stdbool.h>

#define NUM_FRAMES 256

typedef struct {
    uint32_t frame_page_map[NUM_FRAMES];
    uint32_t recently_evicted_page;
    int head; // Points to the next page to be dequeued (oldest)
    int tail; // Points to the next empty frame (newest)
    int size; // Number of frames currently in use
} frames_t;

/* Initialise the frames. */
void initialise_frames(frames_t *frames);

/* Returns true if the frames are full, otherwise false. */
bool is_frames_full(frames_t *frames);

/* Evicts and returns the oldest page from the frame manager. */
uint32_t evict_page(frames_t *frames);

/* Allocates a frame for a page number and returns the frame number. */
uint32_t allocate_frame(frames_t *frames, uint32_t page_number);

#endif