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

#pragma once

#include <3ds.h>
#include <citro2d.h>
#include "settings.h"

typedef struct{
    const char *message_string;
    u64 message_time;
    u32 on_screen_time;
    u16 draw_x;
    u16 draw_y;
}menu_message_t;

typedef struct{
    char name[262];
    char dir[262];
}game_entry_t;

/**
 * Checks which slots are full and prepares the texture for full screen rendering
 * @param base_path The base path of the rom eg. sdmc:/3ds/
 * @param state_dir The directory to which the savestates will be saved, may be NULL if it changes per game
 * @param rom_name The name of the ROM file
 * @param gb_tex Pointer to Citro3D texture used by Citro2D
 * @param scalex Pointer to variable holding the x scaling factor for the current image
 * @param scaley Same as scalex but for y axis
 * @param startx Pointer to variable holding the x coordinate at witch the image should be drawn
 * @param starty Same as startx but for y coordinate
 * @param gb_img Pointer to Citro2D image structure used by C2D to draw on screen
 * @param subtex Pointer to the subtexture to bind to gb_img
 */
void save_state_menu_init(char *base_path, char *state_dir, char *rom_name, C3D_Tex *gb_tex, float *scalex, float *scaley, float *startx, 
    float *starty, C2D_Image *gb_img, Tex3DS_SubTexture *subtex);
/**
 * The loop for the savestate menu responsible of drawing the menu and composing the path of the selected savestate
 * @param kHeld Bitmask of all the pressed buttons from libctru
 * @param fb Framebuffer to which the menu shoud be drawn
 * @return The path of the selected slot, NULL if no selection in this cycle
 */
char *save_state_menu_loop(u32 kHeld, u16 *fb, menu_message_t *error);
/**
 * Prepares the texture for full screen rendering
 * @param gb_tex Pointer to Citro3D texture used by Citro2D
 * @param scalex Pointer to variable holding the x scaling factor for the current image
 * @param scaley Same as scalex but for y axis
 * @param startx Pointer to variable holding the x coordinate at witch the image should be drawn
 * @param starty Same as startx but for y coordinate
 * @param gb_img Pointer to Citro2D image structure used by C2D to draw on screen
 * @param subtex Pointer to the subtexture to bind to gb_img
 */
void settings_menu_init(C3D_Tex *gb_tex, float *scalex, float *scaley, float *startx, 
    float *starty, C2D_Image *gb_img, Tex3DS_SubTexture *subtex);
/**
 * The loop for the settings menu responsible of drawing the menu and modifing the settings
 * @param kHeld Bitmask of all the pressed buttons from libctru
 * @param fb Framebuffer to which the menu shoud be drawn
 * @param settings The active settings object
 * @param menu State of the emulator true in ROM selection menu false in game
 * @return True if the menu needs to be closed, false otherwise
 */
bool settings_menu_loop(u32 kHeld, u32 kDown, u16 *fb, settings_t *settings, bool menu);
/**
 * Prepares the screen for menu rendering and inits the necessary variables for the recently played menu
 * @param gb_tex Pointer to Citro3D texture used by Citro2D
 * @param scalex Pointer to variable holding the x scaling factor for the current image
 * @param scaley Same as scalex but for y axis
 * @param startx Pointer to variable holding the x coordinate at witch the image should be drawn
 * @param starty Same as startx but for y coordinate
 * @param gb_img Pointer to Citro2D image structure used by C2D to draw on screen
 * @param subtex Pointer to the subtexture to bind to gb_img
 */
void recent_menu_init(C3D_Tex *gb_tex, float *scalex, float *scaley, float *startx, 
    float *starty, C2D_Image *gb_img, Tex3DS_SubTexture *subtex);
/**
 * The loop for the recently played menu
 * @param kHeld Bitmask of all the pressed buttons from libctru
 * @param fb Framebuffer to which the menu shoud be drawn
 * @param game A game entry struct in which the selected entry's data will be saved
 * @return The pointer to 'game' if an entry was selected or NULL otherwise
 */
game_entry_t *recent_menu_loop(u32 kHeld, u16 *fb, game_entry_t *game);
/**
 * Loop for the ROM selection menu, handles displaying and loading games and directories
 * @param kDown Bitmask containing all the newly pressed buttons
 * @param kHeld Bitmask containing all the buttons already pressed for at least one frame
 * @param fb Framebuffer in which the menu shoud be drawn
 * @param base_path The base directory from which all the games subdirectory are constructed
 * @param entries Pointer to the buffer containing all the elements of the currently displayed directory
 * @param offsets Pointer to the buffer containing the offsets for each element in entries
 * @param count The variable holding the number of elements in the currently displayed directory
 * @param game The game entry struct in which the selected game's name and parent directory are saved
 * @param start_rom The function to be called when a game needs to be started
 */
 void rom_selection_menu_loop(u32 kDown, u32 kHeld, u16 *fb, char *base_path, char **entries, 
    u32 **offsets, s32 *count, game_entry_t *game, void (*start_rom)(game_entry_t *game));
/**
 * Loop for the Achievements menu, handles y offset calculation and displaing the menu itself.
 * @param kHeld The buttons held for more than a frame.
 * @return True if the menu should be kept open, false otherwise.
 */
bool achievements_menu_loop(u32 kHeld);

/**
 * Create a message to show on the top screen
 * @param message The message struct where the message info will be stored
 * @param message_str The string to display
 * @param on_screen_time The time in ms that the message will stay on screen
 * @param draw_x The x coordinate at which the message will be shown
 * @param draw_y The y coordinate at which the message will be shown
 */
void create_message(menu_message_t *message, char *message_str, u32 on_screen_time, u16 draw_x, u16 draw_y);
/**
 * Check if a message should be displayed
 * @param message The message to be checked
 */
bool message_on_screen(menu_message_t *message);