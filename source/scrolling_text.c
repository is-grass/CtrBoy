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

#include "scrolling_text.h"

void init_text(scrolling_text_t *text, char *string){
    //clear the text struct
    memset(text, 0, sizeof(scrolling_text_t));
    //set the string pointer
    text->string = string;
}

char *scroll_text(scrolling_text_t *text){
    //check if the string is valid, if not return null
    if(text == NULL || text->string == NULL || text->string[0] == '\0'){
        return NULL;
    }
    else if(strlen(text->string) > 48 && osGetTime() > text->scroll_time + 400){
        //if the last letter of the string is shown on screen restart the scrolling from the first letter
        if(strlen(text->string) - text->scrolling_offset == 48){
            text->scrolling_offset = 0;
        }
        //advance by one letter
        else{
            text->scrolling_offset++;
        }
        //set the scroll time
        text->scroll_time = osGetTime();
    }
    
    //return che scrolled text pointer
    return text->string + text->scrolling_offset;
}