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

/**
 * Print a string to a framebuffer
 * @param s String to print
 * @param x X coordinate from which the string should start
 * @param y Y coordinate from which the string should start
 * @param color Text color in RGB565 format
 * @param bgcolor Text background color in RGB565 format
 * @param buf Buffer in which the string should be printed
 * @param sc_width Actual width of the screen in pixels
 * @param buf_width Stride of the image contained in the framebuffer (handy with the citro2d image since the size must be a power of 2)
 */
void format_text_to_buf(char *s, u16 x, u16 y, u16 color, u16 bgcolor, u16 *buf, u16 sc_width, u16 buf_width);