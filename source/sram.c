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

#include "sram.h"
#include "str_util.h"

u8 save_sram(char *path, u32 max_p_lenght, size_t savesize, u8 *ram, void (*save_rtc)(FILE *fptr, bool force)){
    //check if the allocated string is big enough and if it is change the extension from the rom's one to .sav
    u32 len = strlen(path);
    if(str_endswith(path, ".gb") && max_p_lenght > len + 1){
        memcpy(&path[len-2], "sav", 4);
    }
    else if(str_endswith(path, ".gb") && max_p_lenght < len + 1){
        return 1;
    }
    else if(str_endswith(path, ".gbc")){
        memcpy(&path[len-3], "sav", 4);
    }

    if(savesize > 0){
        //create the file to save the sram
        FILE *fptr = fopen(path, "wb");
        if(fptr == NULL){
            return 1;
        }

        //write the right amount of data to the file
        size_t wb = fwrite(ram, sizeof(u8), savesize, fptr);
        save_rtc(fptr, false);
        if(wb < savesize){
            fclose(fptr);
            remove(path);
            return 1;
        }

        int fc = fclose(fptr);
        if(fc < 0){
            remove(path);
            return 1;
        }
    }

    return 0;
}

u8 load_sram(char *path, u32 max_p_lenght, size_t savesize, u8 *ram){
    //check if the allocated string is big enough and if it is change the extension from the rom's one to .sav
    u32 len = strlen(path);
    if(str_endswith(path, ".gb") && max_p_lenght > len + 1){
        memcpy(&path[len-2], "sav", 4);
    }
    else if(str_endswith(path, ".gb") && max_p_lenght < len + 1){
        return 1;
    }
    else if(str_endswith(path, ".gbc")){
        memcpy(&path[len-3], "sav", 4);
    }

    //check if the file exists
    if(!access(path, F_OK)){
        //open the file
        FILE *fptr = fopen(path, "rb");
        if(fptr == NULL){
            return 1;
        }

        size_t rb = fread(ram, sizeof(u8), savesize, fptr);
        if(rb < savesize){
            fclose(fptr);
            return 1;
        }

        int fc = fclose(fptr);
        if(fc < 0){
            return 1;
        }
    }
    else{
        return 2;
    }
    return 0;
}