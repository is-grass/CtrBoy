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
#include <sys/stat.h>

#pragma pack(push, 1)
typedef struct{
    u32 null_prefix;
    u32 bios_magic;
    u8 magic_ending_null;
    u8 bios_type;
}bios_footer_t;
#pragma pack(pop)

/**
 * Save a state
 * @param path The path to which the state should be saved
 * @param gb The current Walnut-CGB emulator context
 * @param apu The current minigb-apu context
 * @param sram Pointer to the SRAM for the current game (MUST be 32KB)
 * @return 0 if the state was successfully saved, otherwise 1
 */
u8 save_state(char *path, u8 *gb, u8 *apu, u8 *sram, u8 bios);
/**
 * Load a state
 * @param gb A Walnut-CGB emulator context
 * @param apu A minigb-apu context
 * @param sram Buffer in which the state's sram should be loaded (MUST be 32KB)
 * @return 0 if the state was successfully loaded, 1 if error during loading from file, 2 if the state file doesn't exist
 */
u8 load_state(char *path, u8 *gb, u8 *apu, u8 *sram, u8 bios);