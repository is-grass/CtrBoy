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
#include <stdio.h>

/**
 * Launches the 3DS system keyboard and writes the entered text into the given buffer
 * @param text_buf Buffer holding the optional initial text, where the resulting text will be stored
 * @param placeholder Buffer containing the placeholder text, might be NULL if no placeholder text has to be displayed
 * @param buf_size Size of the text buffer
 * @param password Enable or disable char hiding
 */
void start_keyboard(char *text_buf, char *placeholder, size_t buf_size, bool password);