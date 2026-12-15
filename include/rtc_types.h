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

#pragma pack(push, 1)

typedef struct{
    u32 rtc_s;
    u32 rtc_m;
    u32 rtc_h;
    u32 rtc_dl;
    u32 rtc_dh;

    u32 latch_s;
    u32 latch_m;
    u32 latch_h;
    u32 latch_dl;
    u32 latch_dh;

    u64 timestamp;
}rtc_footer;

#pragma pack(pop)