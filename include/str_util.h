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

#include <string.h>
#include <stdbool.h>

/**
 * Check if a string has a given prefix
 * @param string The string to check
 * @param prefix The prefix that should be searched
 * @return Wheter or not the prefix was found: true found, false not found
 */
bool str_startswith(char* string, char* prefix);

/**
 * Check if a string has a given suffix
 * @param string The string to check
 * @param suffix The suffix that should be searched
 * @return Wheter or not the suffix was found: true found, false not found
 */
bool str_endswith(char* string, char* suffix);