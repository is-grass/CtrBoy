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

#include "str_util.h"

bool str_startswith(char* string, char* prefix){
    if(strlen(prefix) > strlen(string)){
        return false;
    }
    if(!memcmp(string, prefix, strlen(prefix))){
        return true;
    }
    else{
        return false;
    }
}

bool str_endswith(char* string, char* suffix){
    if(strlen(string) < strlen(suffix)){
        return false;
    }
    char* end = string + (strlen(string) - strlen(suffix));
    if(!strcmp(end, suffix)){
        return true;
    }
    else{
        return false;
    }
}