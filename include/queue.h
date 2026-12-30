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

#pragma once

#include <3ds.h>
#include <string.h>
#include <stdlib.h>

typedef struct{
    u16 element_count;
    u32 element_size;
    u16 filled_slots;
    u8 *buffer;
    LightLock lock;
}queue_t;

/**
 * Initialize a queue.
 * @param queue The queue that needs to be initialized.
 * @param element_count The number of elements that the queue can hold.
 * @param element_size The size of a single element.
 * @return True if the initialization was successful, false otherwise.
 */
bool init_queue(queue_t *queue, u16 element_count, u32 element_size);
/**
 * Push an element into a queue.
 * @param queue The queue in which the element gets pushed.
 * @param buffer The buffer containing the element to be pushed.
 */
void queue_push(queue_t *queue, const u8 *buffer);
/**
 * Pop an element from a queue.
 * @param queue The queue from which an element will be removed.
 * @param buffer The buffer in which the element will be saved.
 */
void queue_pop(queue_t *queue, u8 *buffer);
/**
 * Free all the resources of a queue.
 * @param queue The queue that needs to be freed.
 */
void destroy_queue(queue_t *queue);

/**
 * Check if a queue is full.
 * @param queue The queue that needs to be checked.
 * @return True if the queue is full, false otherwise.
 */
bool queue_is_full(queue_t *queue);
/**
 * Check if a queue is empty.
 * @param queue The queue that needs to be checked.
 * @return True if the queue is empty, false otherwise.
 */
bool queue_is_empty(queue_t *queue);