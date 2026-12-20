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

#include "menus.h"
#include "str_util.h"
#include "dir_utils.h"
#include "t2b.h"
#include "keyboard.h"
#include "recent.h"
#include "scrolling_text.h"

//currently selected menu entry
static u8 sel = 0;

void create_message(menu_message_t *message, char *message_str, u32 on_screen_time, u16 draw_x, u16 draw_y){
    //set all the variables in the message to the given values
    message->message_string = message_str;
    message->message_time = osGetTime();
    message->on_screen_time = on_screen_time;
    message->draw_x = draw_x;
    message->draw_y = draw_y;
}

bool message_on_screen(menu_message_t *message){
    return (osGetTime() < message->message_time + message->on_screen_time);
}

char state_path[284];
static bool state1_full = false;
static bool state2_full = false;
static bool state3_full = false;

void save_state_menu_init(char *base_path, char *state_dir, char *rom_name, C3D_Tex *gb_tex, float *scalex, float *scaley, float *startx, 
    float *starty, C2D_Image *gb_img, Tex3DS_SubTexture *subtex){
    
    //set the rendering to enable full screen
    C3D_TexDelete(gb_tex);
    C3D_TexInitVRAM(gb_tex, 512, 256, GPU_RGB565);
    C3D_TexSetFilter(gb_tex, GPU_NEAREST, GPU_NEAREST);
    
    subtex->width = 400;
    subtex->height = 240;
    subtex->left = 0.0f;
    subtex->top = 1.0f;
    subtex->right = (400.0f - 0.1f) / 512.0f;
    subtex->bottom = 1.0f - ((240.0f - 0.1f) / 256.0f);

    gb_img->tex = gb_tex;
    gb_img->subtex = subtex;
    *scalex = 1.0f;
    *scaley = 1.0f;
    *startx = 0.0f;
    *starty = 0.0f;

    //reset the current entry
    sel = 0;

    /*check if any fixed save state directory was provided, if not format one based on the directory in which the ROM is located, in any case add the name of the rom
      to the path
    */
    if(state_dir == NULL){
        snprintf(state_path, 270, "%sstates/%s", base_path, rom_name);
    }
    else{
        snprintf(state_path, 270, "%s%s", state_dir, rom_name);
    }

    //remove the rom extension to get a valid directory name
    u32 len = strlen(state_path);
    if(str_endswith(state_path, ".gb")){
        state_path[len-3] = '\0';
    }
    else if(str_endswith(state_path, ".gbc")){
        state_path[len-4] = '\0';
    }

    //create the game's state directory if it doesn't exist
    mkdir_rcv(state_path, 0777);

    //check if each of the possible state files exists
    len = strlen(state_path);
    memcpy(state_path+len, "/SLOT_1.state", 14);
    if(!access(state_path, F_OK)){
        state1_full = true;
    }
    else{
        state1_full = false;
    }

    memcpy(state_path+len, "/SLOT_2.state", 14);
    if(!access(state_path, F_OK)){
        state2_full = true;
    }
    else{
        state2_full = false;
    }
    
    memcpy(state_path+len, "/SLOT_3.state", 14);
    if(!access(state_path, F_OK)){
        state3_full = true;
    }
    else{
        state3_full = false;
    }
}

char *save_state_menu_loop(u32 kHeld, u16 *fb, menu_message_t *error){
    char st_label[7];
    static u64 dp_time;
    static u8 sel = 0;
    //clear the screen before rendering the menu
    memset(fb, 0, 512*240*2);

    format_text_to_buf("SAVE STATES", 156, 5, 0xFFFF, 0x0000, fb, 390, 512);

    //render the 3 slot entries
    for(u8 i=0; i<3; i++){
        snprintf(st_label, 7, "SLOT %d", i+1);
        if(sel == i){
            format_text_to_buf(st_label, 10, 22+(i*9), 0xE0E0, 0x0000, fb, 390, 512);
        }
        else{
            format_text_to_buf(st_label, 10, 22+(i*9), 0xFFFF, 0x0000, fb, 390, 512);
        }
    }
    //show the correct label based on the existence of each state file
    if(state1_full){
        format_text_to_buf("FULL", 74, 22, 0xFFFF, 0x0000, fb, 390, 512);
    }
    else{
        format_text_to_buf("EMPTY", 74, 22, 0xFFFF, 0x0000, fb, 390, 512);
    }
    if(state2_full){
        format_text_to_buf("FULL", 74, 31, 0xFFFF, 0x0000, fb, 390, 512);
    }
    else{
        format_text_to_buf("EMPTY", 74, 31, 0xFFFF, 0x0000, fb, 390, 512);
    }
    if(state3_full){
        format_text_to_buf("FULL", 74, 40, 0xFFFF, 0x0000, fb, 390, 512);
    }
    else{
        format_text_to_buf("EMPTY", 74, 40, 0xFFFF, 0x0000, fb, 390, 512);
    }

    //scroll through the state slots
    if((kHeld & KEY_DDOWN || kHeld & KEY_CPAD_DOWN) && osGetTime() > dp_time + 200 && sel < 2){
        dp_time = osGetTime();
        sel++;
    }
    if((kHeld & KEY_DUP || kHeld & KEY_CPAD_UP) && osGetTime() > dp_time + 200 && sel > 0){
        dp_time = osGetTime();
        sel--;
    }

    //return the selected slot
    if(kHeld & KEY_A){
        char st_filename[14];
        snprintf(st_filename, 14, "/SLOT_%d.state", sel+1);
        memcpy(state_path+strlen(state_path)-13, st_filename, 14);
        return state_path;
    }
    
    //return null if no slot is selected
    return NULL;
}

void settings_menu_init(C3D_Tex *gb_tex, float *scalex, float *scaley, float *startx, 
    float *starty, C2D_Image *gb_img, Tex3DS_SubTexture *subtex){

    //set the rendering to enable full screen
    C3D_TexDelete(gb_tex);
    C3D_TexInitVRAM(gb_tex, 512, 256, GPU_RGB565);
    C3D_TexSetFilter(gb_tex, GPU_NEAREST, GPU_NEAREST);

    subtex->width = 400;
    subtex->height = 240;
    subtex->left = 0.0f;
    subtex->top = 1.0f;
    subtex->right = (400.0f - 0.1f) / 512.0f;
    subtex->bottom = 1.0f - ((240.0f - 0.1f) / 256.0f);

    gb_img->tex = gb_tex;
    gb_img->subtex = subtex;
    *scalex = 1.0f;
    *scaley = 1.0f;
    *startx = 0.0f;
    *starty = 0.0f;

    //reset the current entry
    sel = 0;
}

void settings_menu_loop(u32 kHeld, u16 *fb, settings_t *settings, bool menu){
    static u64 dp_time;

    char options[7][19] = {
        {"Dmg palette"},
        {"Screen scale"},
        {"Bios"},
        {"Base path"},
        {"Save path"},
        {"State path"},
        {"Screenshot path"}
    };

    //clear the screen before rendering the menu
    memset(fb, 0, 512*240*2);
    format_text_to_buf("SETTINGS", 168, 5, 0xFFFF, 0x0000, fb, 390, 512);

    format_text_to_buf("EMULATION", 164, 30, 0xFFFF, 0x0000, fb, 390, 512);

    format_text_to_buf("PATHS", 180, 97, 0xFFFF, 0x0000, fb, 390, 512);

    //show the correct label for each setting based on it's value
    if(settings->dmg_palette == 0){
        format_text_to_buf("DMG Green", 200, 50, 0xFFFF, 0x0000, fb, 390, 512);
    }
    else if(settings->dmg_palette == 1){
        format_text_to_buf("Pocket Grey", 200, 50, 0xFFFF, 0x0000, fb, 390, 512);
    }
    else if(settings->dmg_palette == 2){
        format_text_to_buf("GBC Colors", 200, 50, 0xFFFF, 0x0000, fb, 390, 512);
    }

    if(settings->scale == 0){
        format_text_to_buf("160x144", 200, 59, 0xFFFF, 0x0000, fb, 390, 512);
    }
    else if(settings->scale == 1){
        format_text_to_buf("266x240", 200, 59, 0xFFFF, 0x0000, fb, 390, 512);
    }
    else if(settings->scale == 2){
        format_text_to_buf("320x240", 200, 59, 0xFFFF, 0x0000, fb, 390, 512);
    }

    if(settings->bios == 0){
        format_text_to_buf("Disabled", 200, 68, 0xFFFF, 0x0000, fb, 390, 512);
    }
    else if(settings->bios == 1){
        format_text_to_buf("DMG", 200, 68, 0xFFFF, 0x0000, fb, 390, 512);
    }
    else if(settings->bios == 2){
        format_text_to_buf("CGB", 200, 68, 0xFFFF, 0x0000, fb, 390, 512);
    }

    //render emulator settings
    for(u8 i=0; i<3; i++){
        if(sel == i){
            format_text_to_buf(options[i], 10, 50+(i*9), 0xE0E0, 0x0000, fb, 390, 512);
        }
        else{
            format_text_to_buf(options[i], 10, 50+(i*9), 0xFFFF, 0x0000, fb, 390, 512);
        }
        if(!menu && i == 2){
            format_text_to_buf(options[i], 10, 50+(i*9), 0xB596, 0x0000, fb, 390, 512);
        }
    }

    //render path settings
    for(u8 i=3; i<7; i++){
        if(sel == i){
            format_text_to_buf(options[i], 10, 115+((i-3)*9), 0xE0E0, 0x0000, fb, 390, 512);
        }
        else{
            format_text_to_buf(options[i], 10, 115+((i-3)*9), 0xFFFF, 0x0000, fb, 390, 512);
        }
        if(!menu && i < 6){
            format_text_to_buf(options[i], 10, 115+((i-3)*9), 0xB596, 0x0000, fb, 390, 512);
        }
    }

    //scroll through the settings
    if((kHeld & KEY_DDOWN || kHeld & KEY_CPAD_DOWN) && osGetTime() > dp_time + 200 && sel < 6){
        dp_time = osGetTime();
        if(!menu && sel == 1){
            sel += 4;
        }
        sel++;
    }
    if((kHeld & KEY_DUP || kHeld & KEY_CPAD_UP) && osGetTime() > dp_time + 200 && sel > 0){
        dp_time = osGetTime();
        if(!menu && sel == 6){
            sel -= 4;
        }
        sel--;
    }

    //modify the settings with the left and right buttons/circle pad direction
    if((kHeld & KEY_DLEFT || kHeld & KEY_CPAD_LEFT) && osGetTime() > dp_time + 200){
        dp_time = osGetTime();
        switch (sel){
            case 0:
                if(settings->dmg_palette > 0){
                    settings->dmg_palette--;
                }
                else{
                    settings->dmg_palette = 2;
                }
                break;
            
            case 1:
                if(settings->scale > 0){
                    settings->scale--;
                }
                else{
                    settings->scale = 2;
                }
                break;
            
            case 2:
                if(menu){
                    if(settings->bios > 0){
                        settings->bios--;
                    }
                    else{
                        settings->bios = 2;
                    }
                }
                break;

            default:
                break;
        }
    }
    else if((kHeld & KEY_DRIGHT || kHeld & KEY_CPAD_RIGHT) && osGetTime() > dp_time + 200){
        dp_time = osGetTime();
        switch (sel){
            case 0:
                if(settings->dmg_palette < 2){
                    settings->dmg_palette++;
                }
                else{
                    settings->dmg_palette = 0;
                }
                break;

            case 1:
                if(settings->scale < 2){
                    settings->scale++;
                }
                else{
                    settings->scale = 0;
                }
                break;

            case 2:
                if(menu){
                    if(settings->bios < 2){
                        settings->bios++;
                    }
                    else{
                        settings->bios = 0;
                    }
                }
                break;
            
            default:
                break;
        }
    }
    else if(kHeld & KEY_A){
        switch (sel){
            case 3:
                start_keyboard(settings->base_path, sizeof(settings->base_path));
                if(strlen(settings->base_path) == 0 || !str_startswith(settings->base_path, "sdmc:/")){
                    snprintf(settings->base_path, sizeof(settings->base_path), "%s", "default");
                }
                break;
            case 4:
                start_keyboard(settings->save_path, sizeof(settings->save_path));
                if(strlen(settings->save_path) == 0 || !str_startswith(settings->save_path, "sdmc:/")){
                    snprintf(settings->save_path, sizeof(settings->save_path), "%s", "game");
                }
                break;
            case 5:
                start_keyboard(settings->state_path, sizeof(settings->state_path));
                if(strlen(settings->state_path) == 0 || !str_startswith(settings->state_path, "sdmc:/")){
                    snprintf(settings->state_path, sizeof(settings->state_path), "%s", "game");
                }
                break;
            case 6:
                start_keyboard(settings->screenshot_path, sizeof(settings->screenshot_path));
                if(strlen(settings->screenshot_path) == 0 || !str_startswith(settings->screenshot_path, "sdmc:/")){
                    snprintf(settings->screenshot_path, sizeof(settings->screenshot_path), "%s", "game");
                }
                break;
            default:
                break;
        }
    }
}

char recents[22][262];
u8 r_count = 0;
void recent_menu_init(C3D_Tex *gb_tex, float *scalex, float *scaley, float *startx, 
    float *starty, C2D_Image *gb_img, Tex3DS_SubTexture *subtex){

    //set the rendering to enable full screen
    C3D_TexDelete(gb_tex);
    C3D_TexInitVRAM(gb_tex, 512, 256, GPU_RGB565);
    C3D_TexSetFilter(gb_tex, GPU_NEAREST, GPU_NEAREST);

    subtex->width = 400;
    subtex->height = 240;
    subtex->left = 0.0f;
    subtex->top = 1.0f;
    subtex->right = (400.0f - 0.1f) / 512.0f;
    subtex->bottom = 1.0f - ((240.0f - 0.1f) / 256.0f);

    gb_img->tex = gb_tex;
    gb_img->subtex = subtex;
    *scalex = 1.0f;
    *scaley = 1.0f;
    *startx = 0.0f;
    *starty = 0.0f;

    //reset the current entry
    sel = 0;

    //clear the count and load the recent file
    r_count = 0;
    read_recent(recents, &r_count);
}

game_entry_t *recent_menu_loop(u32 kHeld, u16 *fb, game_entry_t *game){
    static u64 dp_time;
    static scrolling_text_t text;

    //clear the screen
    memset(fb, 0, 512*240*2);

    format_text_to_buf("RECENTLY PLAYED", 140, 5, 0xFFFF, 0x0000, fb, 400, 512);
    //for every path in recents get the file name
    for(u8 i=0; i<r_count; i++){
        char *f_name = strrchr(recents[i], '/');
        if(f_name == NULL){
            continue;
        }
        //advance f_name by one to skip the '/'
        if(strlen(f_name) > 1){
            f_name += 1;
        }

        //print the name on screen
        format_text_to_buf(f_name, 10, 30+(i*9), 0xFFFF, 0x0000, fb, 390, 512);
        if(sel == i){
            //get the scrolled text pointer
            char *scrolled = scroll_text(&text);
            if(scrolled != NULL){
                //display the scrolled text
                format_text_to_buf(scrolled, 10, 30+(i*9), 0xE0E0, 0x0000, fb, 390, 512);
            }
            else{
                //if the text's string is empty init it with the currently highlighted string
                init_text(&text, f_name);
            }
        }
    }

    //scroll through the names
    if((kHeld & KEY_DDOWN || kHeld & KEY_CPAD_DOWN) && osGetTime() > dp_time + 200 && sel < (r_count-1)){
        dp_time = osGetTime();
        sel++;
        init_text(&text, NULL);
    }
    if((kHeld & KEY_DUP || kHeld & KEY_CPAD_UP) && osGetTime() > dp_time + 200 && sel > 0){
        dp_time = osGetTime();
        sel--;
        init_text(&text, NULL);
    }

    //if a rom is selected
    if(kHeld & KEY_A){
        //get the rom file name
        char *f_name = strrchr(recents[sel], '/');
        if(f_name == NULL){
            return NULL;
        }
        //advance f_name by one to skip the '/'
        f_name += 1;

        //clear the scrolling text struct
        init_text(&text, NULL);

        //save the rom name in the game entry struct
        snprintf(game->name, sizeof(game->name), "%s", f_name);
        //simulate the end of the string to separate the directory from the rom name
        f_name[0] = '\0';
        //save the directory in the game entry struct
        snprintf(game->dir, sizeof(game->dir), "%s", recents[sel]);
        //return the pointer to the filled game struct
        return game;
    }

    //return null if no selection was made
    return NULL;
}


void rom_selection_menu_loop(u32 kDown, u32 kHeld, u16 *fb, char *base_path, char **entries, 
    u32 **offsets, s32 *count, game_entry_t *game, void (*start_rom)(game_entry_t *game)){
    
    static scrolling_text_t text;
    static u64 dp_time;
    static u32 entry_offset;
    char full_path[262];
    static u32 sel;

    //clear the screen
    memset(fb, 0, 512*256*2);
    //print the current directory on the top part of the screen
    format_text_to_buf(base_path, 10, 5, 0xFFFF, 0x0000, fb, 390, 512);
    //if the directory contains less than 22 elements print them all
    if((*count)<22){
        for(u8 i=0; i<(*count); i++){
            //if the entry being printed now is the selected one print it red
            if(sel == i){
                //get the scrolled text pointer
                char *scrolled = scroll_text(&text);
                if(scrolled != NULL){
                    //display the scrolled text
                    format_text_to_buf(scrolled, 10, 22+(i*9), 0xE0E0, 0x0000, fb, 390, 512);
                }
                else{
                    //if the text's string is empty init it with the currently highlighted string
                    init_text(&text, &(*entries)[(*offsets)[i+entry_offset]]);
                }
            }
            else{
                //display the non highlighted text
                format_text_to_buf(&(*entries)[(*offsets)[i]], 10, 22+(i*9), 0xFFFF, 0x0000, fb, 390, 512);
            }
        }
    }
    //if the directory contains 22 or more elements print only the 22 elements that should be displayed right now
    else{
        for(u8 i=0; i<22; i++){
            //if the entry being printed now is the selected one print it red
            if(sel == i + entry_offset){
                //get the scrolled text pointer
                char *scrolled = scroll_text(&text);
                if(scrolled != NULL){
                    //display the scrolled text
                    format_text_to_buf(scrolled, 10, 22+(i*9), 0xE0E0, 0x0000, fb, 390, 512);
                }
                else{
                    //if the text's string is empty init it with the currently highlighted string
                    init_text(&text, &(*entries)[(*offsets)[i+entry_offset]]);
                }
            }
            else{
                //display the non highlighted text
                format_text_to_buf(&(*entries)[(*offsets)[i+entry_offset]], 10, 22+(i*9), 0xFFFF, 0x0000, fb, 390, 512);
            }
        }
    }
    if(kDown & KEY_A){
        //if the entry is a rom
        if((&(*entries)[(*offsets)[sel]])[0] == 'R'){
            //fill the game struct
            snprintf(game->name, sizeof(game->name), "%s", &(*entries)[(*offsets)[sel]+2]);
            snprintf(game->dir, sizeof(game->dir), "%s", base_path);
            //clear the scrolling text struct
            init_text(&text, NULL);
            //start the rom
            start_rom(game);
        }
        //if the entry is a directory
        else if((&(*entries)[(*offsets)[sel]])[0] == 'D'){
            snprintf(full_path, 262, "%s%s", base_path, &(*entries)[(*offsets)[sel]+2]);
            //update the base path
            snprintf(base_path, 262, "%s/", full_path);
            //list the contents of this directory 
            (*count) = list_dircont(full_path, offsets, entries) / 4;
            //reset the selected entry and the entry offset
            sel = 0;
            entry_offset = 0;
            //update the scrolling text
            init_text(&text, &(*entries)[(*offsets)[sel]]);
        }
    }
    //if B is pressed try to go back to the parent directory
    if(kDown & KEY_B){
        //reset the entry offset
        entry_offset = 0;
        //if the current base path is not the root directory of the SD truncate the base path to the previous directory
        if(strcmp(base_path, "sdmc:/")){
            for(int i=strlen(base_path)-2; i>0; i--){
                if(base_path[i]=='/'){
                    base_path[i+1] = '\0';
                    break;
                }
            }
            //update the entries and reset the currently selected entry
            (*count) = list_dircont(base_path, offsets, entries) / 4;
            sel = 0;

            //update the scrolling text
            init_text(&text, &(*entries)[(*offsets)[sel]]);

            //clear the screen
            memset(fb, 0, 512 * 256 * sizeof(u16));
        }
    }
    //if down is pressed and the currently selected entry isn't the last one go down
    if((kHeld & KEY_DDOWN || kHeld & KEY_CPAD_DOWN) && osGetTime() > dp_time + 200 && sel < (*count)-1){
        dp_time = osGetTime();
        //increment the selected entry
        sel++;
        //update the scrolling text
        init_text(&text, &(*entries)[(*offsets)[sel]]);
        //if the current entry is the last shown increment the entry offset
        if(sel >= entry_offset + 22){
            entry_offset++;
        }
    }
    //if up is pressed and the currently selected entry isn't the first one go up
    if((kHeld & KEY_DUP || kHeld & KEY_CPAD_UP) && osGetTime() > dp_time + 200 && sel > 0){
        dp_time = osGetTime();
        //decrement the selected entry
        sel--;
        //update the scrolling text
        init_text(&text, &(*entries)[(*offsets)[sel]]);
        //if the current entry is the first shown but not the first of all, decrement the entry offset
        if(sel < entry_offset){
            entry_offset--;
        }
    }
}