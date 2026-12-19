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

#include "recent.h"
#include "str_util.h"

u8 write_recent(char *rom_path){
    char line[262];
    struct stat st;
    u8 i = 0;

    //create a temporary file to store the recent games
    FILE *tfptr = fopen("sdmc:/CtrBoy/rec_tm", "w");
    if(tfptr == NULL){
        return 1;
    }
    //add rom_path to the first position of the list
    int w_r = fprintf(tfptr, "%s\n", rom_path);
    if(w_r < 0){
        return 1;
    }

    //if the 'recent' file exists open it and add all the lines to the temp file
    if(!stat("sdmc:/CtrBoy/recent", &st)){
        FILE *fptr = fopen("sdmc:/CtrBoy/recent", "r");
        if(fptr == NULL){
            return 1;
        }
        
        //read 'recent' until it is empty or we wrote 21 lines to it
        while(fgets(line, 262, fptr) != NULL && i<21){
            if(str_startswith(line, "sdmc:/") && str_endswith(line, "\n")){
                //remove the new line
                line[strlen(line)-1] = '\0';
                //check if the line is the same as the newly added entry
                if(strcmp(line, rom_path)){
                    //if it isn't add it to the temp file
                    w_r = fprintf(tfptr, "%s\n", line);
                    //increment the line count check
                    i++;

                    //if there is a write error close the files and remove the temp
                    if(w_r < 0){
                        fclose(tfptr);
                        fclose(fptr);

                        remove("sdmc:/CtrBoy/rec_tm");
                        return 1;
                    }
                }
            }
        }
        //if all the lines are written correctly close and remove the 'recent' file
        fclose(fptr);
        remove("sdmc:/CtrBoy/recent");
    }
    //close the temp file and rename it as 'recent'
    fclose(tfptr);
    rename("sdmc:/CtrBoy/rec_tm", "sdmc:/CtrBoy/recent");

    //return success
    return 0;
}

u8 read_recent(char paths[22][262], u8 *count){
    struct stat st;
    u8 i = 0;

    //if the 'recent' file exists open and process it
    if(!stat("sdmc:/CtrBoy/recent", &st)){
        FILE *fptr = fopen("sdmc:/CtrBoy/recent", "r");
        if(fptr == NULL){
            return 1;
        }
        //read the first 22 path in the 'recent' file
        while(fgets(paths[i], 262, fptr) != NULL && i<22){
            //if the line ends with a new line process it
            if(str_endswith(paths[i], "\n")){
                //remove the new line
                paths[i][strlen(paths[i])-1] = '\0';
                //increment the element count
                (*count)++;
                //increment the index
                i++;
            }
        }
        //close the 'recent' file
        fclose(fptr);
        //return success
        return 0;
    }
    //return non existent file
    return 2;
}