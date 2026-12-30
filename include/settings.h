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

typedef struct{
    u8 dmg_palette;
    u8 scale;
    u8 bios;
    u8 retroachievements;
    u8 ra_encore;
    u8 ra_spectator;
    char base_path[262];
    char save_path[262];
    char state_path[262];
    char screenshot_path[262];
}settings_t;

/**
 * Read the settings from sdmc:/CtrBoy/settings.toml, basic parsing no quotes
 * @param settings The active settings object
 * @returns 0 if successful, 1 if file error, 2 if file non existent
 */
u8 read_settings(settings_t *settings);
/**
 * Write the current settings to sdmc:/CtrBoy/settings.toml
 * @param settings The active settings object
 * @returns 0 if successful, 1 if file error
 */
u8 write_settings(settings_t *settings);