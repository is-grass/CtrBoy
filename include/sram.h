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
#include <unistd.h>
#include <string.h>

/**
 * Save the game's SRAM to the SD card
 * @param path The path of the save file to be created
 * @param max_p_lenght The size of the path buffer in bytes
 * @param savesize The size of the game's save in bytes
 * @param ram The buffer containing the SRAM
 * @param save_rtc Function to save the RTC data to the file if needed
 * @return 0 if successful, 1 if an error occurred
 */
u8 save_sram(char *path, u32 max_p_lenght, size_t savesize, u8 *ram, void (*save_rtc)(FILE *fptr, bool force));
/**
 * Load the game's SRAM
 * @param path The path of the save file to be loaded
 * @param max_p_lenght The size of the path buffer in bytes
 * @param savesize The size of the game's save in bytes
 * @param ram The buffer in which the SRAM gets loaded
 * @return 0 if successful, 1 if an error occurred, 2 if the save file does not exist
 */
u8 load_sram(char *path, u32 max_p_lenght, size_t savesize, u8 *ram);