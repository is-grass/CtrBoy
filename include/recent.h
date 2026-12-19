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
#include <stdio.h>
#include <sys/stat.h>

/**
 * Create or update the recent games list
 * @param rom_path
 * @return 0 if successful 1 if an error occurred
 */
u8 write_recent(char *rom_path);
/**
 * Read the recent games list from the SD card
 * @param paths The 2D buffer in which the list will be loaded
 * @param count A variable to which the number of entries in the list will be saved
 * @return 0 if successful, 1 if an error occurred, 2 if the recent list does not exist
 */
u8 read_recent(char paths[22][262], u8 *count);