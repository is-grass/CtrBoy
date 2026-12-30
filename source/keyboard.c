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

#include "keyboard.h"
#include "str_util.h"

//3DS keyboard context
SwkbdState swkbd;
SwkbdButton button;

void start_keyboard(char *text_buf, char *placeholder, size_t buf_size, bool password){
    //temporary buffer to hold the keyboard input text
    char temp[buf_size];

    //init the keyboard in normal mode
    swkbdInit(&swkbd, SWKBD_TYPE_NORMAL, 2, buf_size);
    //if the given text buffer is not empty set it as initial text
    if(strlen(text_buf) != 0){
        swkbdSetInitialText(&swkbd, text_buf);
    }
    //set the placeholder text
    if(placeholder != NULL){
        swkbdSetHintText(&swkbd, placeholder);
    }
    //set password hiding
    if(password){
        swkbdSetPasswordMode(&swkbd, SWKBD_PASSWORD_HIDE_DELAY);
    }
    //start the keyboard
    button = swkbdInputText(&swkbd, temp, buf_size);
    //if the confirm button was pressed copy the temporary buffer to the text buffer
    if(button == SWKBD_BUTTON_CONFIRM){
        snprintf(text_buf, buf_size, "%s", temp);
    }
}