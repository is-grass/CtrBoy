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

/**
 * Load bootrom from file, automatically searches the correct file for the selected bootrom type
 * @param buf The buffer where the bootrom will be loaded MUST be at least 256 bytes for DMG and 2304 bytes for GBC
 * @param type The bootrom to load 1 DMG, 2 GBC
 */
u8 load_bootrom(u8 *buf, u8 type);