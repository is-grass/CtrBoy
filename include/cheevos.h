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

#include <stdlib.h>
#include <citro2d.h>
#include <3ds.h>
#include "rcheevos.h"
#include "rc_client.h"

/**
 * Initialize Retroachievements client.
 * @param read_memory The function to be called by rcheevos to read the emulator memory.
 */
void init_rcheevos(uint32_t (*read_memory)(uint32_t address, uint8_t* buffer, uint32_t num_bytes, rc_client_t* client));
/**
 * Stop the Retroachievements client.
 */
void shutdown_retroachievements_client();
/**
 * Update the client with the latest responses from the server and frames from the emulator.
 * @param in_game Whether or not frames are being executed from the emulator.
 */
void update_rcheevos(bool in_game);
/**
 * Login to a Retroachievements account using a Password.
 */
void login_with_password();
/**
 * Login to Retroachivements with the cached token.
 */
void login_with_token();
/**
 * Load a game in the Retroachievements client.
 * @param rom The buffer containing the game.
 * @param rom_size The size of the game ROM.
 */
void ra_load_game(const uint8_t* rom, size_t rom_size);
/**
 * Unload a game from the Retroachievements client.
 */
void ra_unload_game();
/**
 * Logout from the Retroachievements account.
 */
void ra_logout();
/**
 * Checks if a user is currently logged into a RetroAchievements account.
 * @return True if a user is logged in, false otherwise.
 */
bool ra_is_logged_in();
/**
 * Get the display name of the currently logged in Retroachievements account.
 * @return A string containing the display name.
 */
const char *ra_get_acc_display_name();
/**
 * Check if the game can be paused according to the rcheevos pause spam prevention logic.
 * @return True if the game can be paused, false otherwise.
 */
bool rcheevos_can_pause();
/**
 * Draws all the active Retroachievements widget on screen.
 */
void rc_draw_widgets();
/**
 * Prepares the achievements list to be rendered.
 */
void load_achievements_menu();
/**
 * Renders the achievements list on screen.
 * @param display_y Vertical scroll offset determining which achievements are visible on screen.
 * @return The number of achievements for the current game.
 */
uint32_t display_achievements_menu(float display_y);
/**
 * Frees all the achievements list resources.
 */
void close_achievements_menu();
/**
 * Saves the rcheevos state to the given file.
 * @param fptr The file to which the state should be saved.
 * @return 0 if the save succeeded, 1 if it failed, 2 if the client is not initialized.
 */
uint8_t save_rcheevos_state(FILE *fptr);
/**
 * Loads the rcheevos state from the given file.
 * @param fptr The file from which the state should be loaded.
 * @return 0 if the load succeeded, 1 if it failed, 2 if the client is not initialized.
 */
uint8_t load_rcheevos_state(FILE *fptr);
/**
 * Check if hardcore mode is enabled.
 * @return True if hardcore is enabled, false otherwise.
 */
bool ra_is_hardcore_enabled();
/**
 * Enable or disable encore mode.
 * @param enabled True to enable encore mode, false to disable it.
 */
void set_encore_mode(bool enabled);
/**
 * Enable or disable spectator mode.
 * @param enabled True to enable spectator mode, false to disable it.
 */
void set_spectator_mode(bool enabled);