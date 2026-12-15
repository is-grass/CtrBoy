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

#include "dir_utils.h"
#include "str_util.h"

bool dir_exists(const char *path){
    struct stat info;
    if (stat(path, &info) != 0) {
        return false;
    }
    return S_ISDIR(info.st_mode);
}

void mkdir_rcv(char *path, mode_t mode){
    //check that the path is an SD path
    if(str_startswith(path, "sdmc:/")){
        for(int i=0; i<strlen(path); i++){
            //if the char is a / set it to null to simulate string end
            if(path[i] == '/'){
                path[i] = '\0';
                //check that the string doesn't result in an invalid name
                if(strcmp(path, "sdmc:")){
                    //if the directory doesn't exist create it
                    if(!dir_exists(path)){
                        mkdir(path, mode);
                    }
                }
                //reset the modified character
                path[i] = '/';
            }
            //if the character is the last of the string check if the final directory exists and if not create it
            else if(i == strlen(path)-1){
                if(strcmp(path, "sdmc:")){
                    if(!dir_exists(path)){
                        mkdir(path, mode);
                    }
                }
            }
        }
    }
}


//List the content of the passed directory, the data is in 'entries' and must be read using 'offsets'
s32 list_dircont(char *path, u32** offsets, char** entries){
    //open the directory
    DIR *dir = opendir(path);
    if(!dir){
        return -1;
    }

    //declare temp pointers used during buffer reallocation
    u32 *t_off = NULL;
    char *t_entr = NULL;

    //variables holding size of the entries buffer and of the offsets buffer
    u32 entries_size = 0;
    u32 offsets_size = 0;
    //directory entry object
    struct dirent *entry;

    while((entry = readdir(dir)) != NULL){

        //check if the entry should be displayed if not skip the entry
        bool is_dir = (entry->d_type == DT_DIR);
        bool is_rom = (str_endswith(entry->d_name, ".gb") || str_endswith(entry->d_name, ".gbc"));
        if((!is_rom && !is_dir) || (is_dir && (!strcmp(entry->d_name, "saves") || !strcmp(entry->d_name, "states") || !strcmp(entry->d_name, "screenshot")))){
            continue;
        }

        //get the size of the current entry's name 
        u32 ent_size = (strlen(entry->d_name) + 3);
        //realloc the offsets buffer to accomodate the new item
        t_off = (u32*)realloc(*offsets, offsets_size+4);
        if(t_off != NULL){
            *offsets = t_off;
        }
        else{
            closedir(dir);
            return offsets_size;
        }

        /*account for the newly allocated space in the total size of 'offsets' then append the size of the entries hence the start of the name for this cycle to
          the last index in 'offsets'*/
        offsets_size += 4;
        (*offsets)[(offsets_size/4)-1] = entries_size;

        //realloc entries to accomodate the new name
        t_entr = (char*)realloc(*entries, entries_size+ent_size);
        if(t_entr != NULL){
            *entries = t_entr;
        }
        else{
            closedir(dir);
            return offsets_size-4;
        }

        //construct the final entry string based on the type of the entry and save it to entries then add the current item's size to the total size of entries
        if(is_dir){
            snprintf(*entries+entries_size, ent_size, "%s %s", "D", entry->d_name);
            entries_size += ent_size;
        }
        else if(is_rom){
            snprintf(*entries+entries_size, ent_size, "%s %s", "R", entry->d_name);
            entries_size += ent_size;
        }
    }
    //close the directory
    closedir(dir);

    //return the size of offsets, this is used to get the number of items found since each u32 offset contained in offsets is 4 bytes so 'item_count = offsets_size / 4'
    return offsets_size;
}
