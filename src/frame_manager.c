#include "frame_manager.h"

int
allocate_next_free_frame(int *frame_used) {
    for (int i = 0; i < NUM_FRAMES; i++) {
        if (!frame_used[i]) {
            frame_used[i] = 1; // Mark the frame as used
            return i;          // Return the index of the allocated frame
        }
    }

    return -1; // No free frames available
}