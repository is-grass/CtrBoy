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
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <stdlib.h>
#include <stdio.h>

/**
 * Check if a directory exists
 * @param path The directory to check
 * @return True if the directory exists otherwise false
 */
bool dir_exists(const char *path);
/**
 * Recursive mkdir creates a directory and all it's parents
 * @param path The directory to be created
 * @param mode The permissions of the directory and all the created parents
 */
void mkdir_rcv(char *path, mode_t mode);
/**
 * List the contents of a directory, saves them in entries with prefix "D " if the entry is a directory and "R " if the entry is a file with extension .gb/.gbc
 * @param path The path of the directory to list the contents of
 * @param offsets The buffer where the offset of each entry get saved
 * @param entries The buffer where the entry names are saved
 * @return The size in bytes of offset, equal to <items_num>*4
 */
s32 list_dircont(char *path, u32** offsets, char** entries);