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

#include "touch.h"

bool sprite_touched(C2D_Sprite *sprite){
    touchPosition t_pos;
    hidScanInput();
    hidTouchRead(&t_pos);

    return (t_pos.px >= sprite->params.pos.x && t_pos.px <= sprite->params.pos.x + sprite->params.pos.w) &&
           (t_pos.py >= sprite->params.pos.y && t_pos.py <= sprite->params.pos.y + sprite->params.pos.h);
}