#include <assert.h>
#include "frame_manager.h"
#include "page_table.h"

void
initialise_frames(frames_t *frames) {
    frames->head = 0;
    frames->tail = 0;
    frames->size = 0;
}

bool
is_frames_full(frames_t *frames) {
    return frames->size >= NUM_FRAMES;
}

uint32_t
evict_page(frames_t *frames) {
    assert(frames->size > 0);

    uint32_t evicted_page = frames->frame_page_map[frames->head];
    frames->recently_evicted_page = evicted_page;
    frames->head = (frames->head + 1) % NUM_FRAMES;
    frames->size--;
    return evicted_page;
}

uint32_t
allocate_frame(frames_t *frames, uint32_t page_number) {
    assert(!is_frames_full(frames));
    
    uint32_t frame = frames->tail;
    frames->frame_page_map[frames->tail] = page_number;
    frames->tail = (frames->tail + 1) % NUM_FRAMES;
    frames->size++;
    
    return frame; // Return the allocated frame number
}