/**
 * SPDX-License-Identifier: GPL-3.0-or-later
 * 
 * This file is part of CtrBoy
 * Copyright (C) 2026 is-grass (https://github.com/is-grass/)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.

 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.

 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "queue.h"

bool init_queue(queue_t *queue, u16 element_count, u32 element_size){
    //set the queue parameters
    queue->element_count = element_count;
    queue->element_size = element_size;
    queue->filled_slots = 0;
    //allocate a clean buffer for the queue
    u8 *tmp = (u8*)calloc(element_count, element_size);
    if(tmp == NULL){
        return false;
    }
    queue->buffer = tmp;
    //init the queue's lock
    LightLock_Init(&queue->lock);

    return true;
}

void destroy_queue(queue_t *queue){
    LightLock_Lock(&queue->lock);
    //free the queue's buffer
    free(queue->buffer);
    LightLock_Unlock(&queue->lock);
}


void queue_push(queue_t *queue, const u8 *buffer){
    LightLock_Lock(&queue->lock);
    //check if the queue is full
    if(!(queue->element_count == queue->filled_slots)){
        //copy the buffer to the last slot of the buffer
        memcpy(queue->buffer+(queue->filled_slots*queue->element_size), buffer, queue->element_size);
        queue->filled_slots++;
    }
    LightLock_Unlock(&queue->lock);
}
void queue_pop(queue_t *queue, u8 *buffer){
    LightLock_Lock(&queue->lock);
    //check if the queue is empty
    if(!(queue->filled_slots == 0)){
        //copy the first element of the queue in the buffer
        memcpy(buffer, queue->buffer, queue->element_size);
        queue->filled_slots--;
        //shift remaining elements left by one slot
        memmove(queue->buffer, queue->buffer+queue->element_size, queue->filled_slots*queue->element_size);
    }
    LightLock_Unlock(&queue->lock);
}


bool queue_is_full(queue_t *queue){
    LightLock_Lock(&queue->lock);
    bool full = queue->element_count == queue->filled_slots;
    LightLock_Unlock(&queue->lock);
    return full;
}
bool queue_is_empty(queue_t *queue){
    LightLock_Lock(&queue->lock);
    bool empty = queue->filled_slots == 0;
    LightLock_Unlock(&queue->lock);
    return empty;
}