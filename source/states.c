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

#include "states.h"
#include "rtc_types.h"

//save state section sizes
static u32 gb_size = 49972;
static u16 apu_size = 312;
static u32 sram_size = 32768;

s8 state_bios_type(char *path){

    bios_footer_t bios_f;
    struct stat st;
    int st_r = stat(path, &st);

    //check if the file exists
    if(st_r < 0){
        return -1;
    }

    //if the file is smaller or bigger than expected return an error
    if((st.st_size < gb_size+apu_size+sram_size+sizeof(bios_footer_t)+sizeof(rtc_footer)) || (st.st_size > gb_size+apu_size+sram_size+sizeof(bios_footer_t)+sizeof(rtc_footer))){
        return -1;
    }

    FILE *fptr = fopen(path, "rb");

    if(fptr == NULL){
        return -1;
    }

    //Account for the rtc footer in the last 48 bytes
    int fs_r = fseek(fptr, st.st_size - 58, SEEK_SET);
    if(fs_r < 0){
        fclose(fptr);
        return -1;
    }

    //read the bios footer
    size_t fr_r = fread(&bios_f, sizeof(u8), sizeof(bios_f), fptr);
    if(fr_r < sizeof(bios_f)){
        fclose(fptr);
        return -1;
    }

    fclose(fptr);

    //check if the bios footer is malformed if not return the bios type
    if(bios_f.null_prefix == 0 && bios_f.bios_magic == 0x736f6962 && bios_f.magic_ending_null == 0){
        return bios_f.bios_type;
    }

    //if the footer is malformed return an error
    return -1;
}

u8 save_state(char *path, u8 *gb, u8 *apu, u8 *sram, u8 bios){
    FILE *fptr = fopen(path, "wb");
    if(fptr == NULL){
        return 1;
    }
    //save the emulator context
    size_t gbfw_s = fwrite(gb, sizeof(u8), gb_size, fptr);
    if(gbfw_s < gb_size){
        fclose(fptr);
        remove(path);
        return 1;
    }

    //save the apu context
    size_t apufw_s = fwrite(apu, sizeof(u8), apu_size, fptr);
    if(apufw_s < apu_size){
        fclose(fptr);
        remove(path);
        return 1;
    }
    
    //save the sram
    size_t sramfw_s = fwrite(sram, sizeof(u8), sram_size, fptr);
    if(sramfw_s < sram_size){
        fclose(fptr);
        remove(path);
        return 1;
    }

    //save the bios type
    bios_footer_t bios_f = {
        .null_prefix = 0,
        .bios_magic = 0x736f6962,
        .magic_ending_null = 0,
        .bios_type = bios
    };

    size_t biosfw_s = fwrite(&bios_f, sizeof(u8), sizeof(bios_f), fptr);

    if(biosfw_s < sizeof(bios_f)){
        fclose(fptr);
        remove(path);
        return 1;
    }

    int fc_s = fclose(fptr);
    if(fc_s < 0){
        remove(path);
        return 1;
    }

    return 0;
}

u8 load_state(char *path, u8 *gb, u8 *apu, u8 *sram, u8 bios){
    //check if the file exists
    if(access(path, F_OK)){
        return 2;
    }

    //check the saved bios type against the current one
    s8 f_bios = state_bios_type(path);

    if(f_bios < 0 || f_bios != bios){
        return 3;
    }

    FILE *fptr = fopen(path, "rb");
    if(fptr == NULL){
        return 1;
    }
    
    //load the emulator context
    size_t gbfr_s = fread(gb, sizeof(u8), gb_size, fptr);
    if(gbfr_s < gb_size){
        fclose(fptr);
        return 1;
    }
    
    //load the apu context
    size_t apufr_s = fread(apu, sizeof(u8), apu_size, fptr);
    if(apufr_s < apu_size){
        fclose(fptr);
        return 1;
    }
 
    //load the sram
    size_t sramfr_s = fread(sram, sizeof(u8), sram_size, fptr);
    if(sramfr_s < sram_size){
        fclose(fptr);
        return 1;
    }

    int fc_s = fclose(fptr);
    if(fc_s < 0){
        return 1;
    }

    return 0;
}