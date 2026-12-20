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

typedef struct{
    char *string;
    u32 scrolling_offset;
    u64 scroll_time;
}scrolling_text_t;

/**
 * Init a scrolling text struct
 * @param text The scrolling text struct to be inited
 * @param string The string to be displayed, can be NULL
 */
 void init_text(scrolling_text_t *text, char *string);
/**
 * Scroll the text in a scrolling text struct
 * @param text The scrolling text struct that contains the text
 * @return The pointer to the scrolled text
 */
 char *scroll_text(scrolling_text_t *text);