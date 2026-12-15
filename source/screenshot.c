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

#include <png.h>
#include "screenshot.h"

u8 save_png(char *path, u16 *fb, u16 width, u16 height, u16 stride){
    FILE *fptr = fopen(path, "wb");
    if(fptr == NULL){
        return 1;
    }

    //create a libpng write struct for the screenshot
    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);

    if (!png){
       return 1;
    }

    //create an info struct
    png_infop info_ptr = png_create_info_struct(png);
    if (!info_ptr)
    {
       png_destroy_write_struct(&png, NULL);
       return 1;
    }

    //error handling
    if (setjmp(png_jmpbuf(png)))
    {
       png_destroy_write_struct(&png, &info_ptr);
       fclose(fptr);
       return 1;
    }

    //disable index checking since we don't need it
    png_set_check_for_invalid_index(png, 0);
    //pass the screenshot's file pointer to libpng
    png_init_io(png, fptr);

    //set a lower compression level to speed up image creation
    png_set_compression_level(png, 1);

    //set image header data
    png_set_IHDR(png, info_ptr, width, height,
       8, PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE,
       PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);

    //write the info struct to the png file
    png_write_info(png, info_ptr);

    //temporary row buffer
    u8 row[width*3];
    for (int y = 0; y < height; y++){
        //convert each row in RGB888 and save it to the row buffer
        for(int x = 0; x < width; x++){
            u8 r5 = (fb[x + y*stride] & 0xf800) >> 11;
            u8 g6 = (fb[x + y*stride] & 0x07e0) >> 5;
            u8 b5 = fb[x + y*stride] & 0x001f;

            u8 r8 = (r5 * 527 + 23) >> 6;
            u8 g8 = (g6 * 259 + 33) >> 6;
            u8 b8 = (b5 * 527 + 23) >> 6;

            row[x*3] = r8;
            row[(x*3)+1] = g8;
            row[(x*3)+2] = b8;
        }

        //write the row to the image
        png_write_row(png, row);
    }

    //end the image writing
    png_write_end(png, info_ptr);

    //free libpng's memory
    png_destroy_write_struct(&png, &info_ptr);

    //close the image file
    fclose(fptr);

    return 0;
}