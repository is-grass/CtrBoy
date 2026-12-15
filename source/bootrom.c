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

#include "bootrom.h"

u8 load_bootrom(u8 *buf, u8 type){
    u16 br_size = 0;
    //check the requested bootrom's file exists
    if(type == 1 && access("sdmc:/CtrBoy/dmg_bios.bin", F_OK)){
        return 2;
    }
    else if(type == 2 && access("sdmc:/CtrBoy/gbc_bios.bin", F_OK)){
        return 2;
    }
    //if for some reason a non existent bootrom type is requested return error
    if(type > 2){
        return 3;
    }

    FILE *fptr;

    //open the file for the requested bootrom and set the read size
    if(type == 1){
        br_size = 256;
        fptr = fopen("sdmc:/CtrBoy/dmg_bios.bin", "rb");
    }
    else if(type == 2){
        br_size = 2304;
        fptr = fopen("sdmc:/CtrBoy/gbc_bios.bin", "rb");
    }

    if(fptr == NULL){
        return 1;
    }

    //read the file based on the previously set read size
    size_t fr_r = fread(buf, sizeof(u8), br_size, fptr);
    if(fr_r < br_size){
        fclose(fptr);
        return 1;
    }

    fclose(fptr);
    return 0;
}