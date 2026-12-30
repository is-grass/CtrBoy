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

#include "settings.h"
#include "str_util.h"

char color_modes[3][14] = {
	{"DMG Classic"},
	{"Pocket Grey"},
	{"GBC Colors "}
};

/**
 * Convert a given string to a uint8, fails if the string contains anything but numbers, a space or a newline
 */
u8 strtouint8(char *value){
	u8 final_val = 0;

    //check if the string passed is empty or has only a new line
	if((strlen(value) == 0) || ((strlen(value) == 1) && value[0] == '\n')){
		return 255;
	}

	for(u8 i=0; i<strlen(value); i++){
        //if the current char is a space or a new line return the obtained number
		if(value[i] == '\n' || value[i] == ' '){
			break;
		}

        //if the current char is a number multiply the value obtained in the last cycle to add a figure and add the current number to the total
		if((value[i] >= '0') && (value[i] <= '9')){
			final_val = (final_val * 10) + (value[i]-'0');
		}
        //if a non number character is found return error
		else{
			return 255;
		}
	}
    //return the final number
	return final_val;
}

//probably the worst parser in the world is here
u8 read_settings(settings_t *settings){
	char line[255];
	u8 eq_pos;
	u8 v_start = 0;

    //clean the path settings
    settings->base_path[0] = '\0';
    settings->save_path[0] = '\0';
    settings->screenshot_path[0] = '\0';

    //check if the settings file exists
    if(access("sdmc:/CtrBoy/settings.toml", F_OK)){
        return 2;
    }

	FILE *fptr = fopen("sdmc:/CtrBoy/settings.toml", "r");

    if(fptr == NULL){
        return 1;
    }

    //parse every line in the file
    while(fgets(line, sizeof(line), fptr)){
        char value[262];
        eq_pos = 0;
        v_start = 0;

        /*check if the current line starts with a settings label, if it does find the position of the '=' and from it the start of the setting value,
        then remove any possible newline character; process the value and modify the corresponding setting accordingly*/
        if(str_startswith(line, "retroachievements")){
            for(int i=0; i<strlen(line); i++){
                if(line[i] == '='){
                    eq_pos = i;
                }
                if((eq_pos)&&(i>eq_pos)&&(line[i]!=' ')){
                    v_start = i;
                    break;
                }
            }
            strcpy(value, line+v_start);
            if(str_endswith(value, "\r\n")){
                    value[strlen(value)-2] = '\0';
                }
            else if(str_endswith(value, "\n")){
                value[strlen(value)-1] = '\0';
            }
            settings->retroachievements = strtouint8(value);
            if(settings->retroachievements > 1){
                settings->retroachievements = 1;
            }
        }
        if(str_startswith(line, "screenshot_path")){
            for(int i=0; i<strlen(line); i++){
                if(line[i] == '='){
                    eq_pos = i;
                }
                if((eq_pos)&&(i>eq_pos)&&(line[i]!=' ')){
                    v_start = i;
                    break;
                }
            }
            strcpy(value, line+v_start);
            if(strlen(value) >= 6){
                if(str_endswith(value, "\r\n")){
                    value[strlen(value)-2] = '\0';
                }
                else if(str_endswith(value, "\n")){
                    value[strlen(value)-1] = '\0';
                }
                strcpy(settings->screenshot_path, value);
            }
        }

        if(str_startswith(line, "dmg_color_mode")){
            for(int i=0; i<strlen(line); i++){
                if(line[i] == '='){
                    eq_pos = i;
                }
                if((eq_pos)&&(i>eq_pos)&&(line[i]!=' ')){
                    v_start = i;
                    break;
                }
            }
            strcpy(value, line+v_start);
            for(int i=0; i<strlen(value); i++){
                if(value[i] == '\n' || value[i] == '\r'){
                    value[i] = '\0';
                }
            }
            for(int i=0; i<3; i++){
                if(!strcmp(value, color_modes[i])){
                    settings->dmg_palette = i;
                }
            }
        }

        if(str_startswith(line, "ra_spectator")){
            for(int i=0; i<strlen(line); i++){
                if(line[i] == '='){
                    eq_pos = i;
                }
                if((eq_pos)&&(i>eq_pos)&&(line[i]!=' ')){
                    v_start = i;
                    break;
                }
            }
            strcpy(value, line+v_start);
            if(str_endswith(value, "\r\n")){
                    value[strlen(value)-2] = '\0';
                }
            else if(str_endswith(value, "\n")){
                value[strlen(value)-1] = '\0';
            }
            settings->ra_spectator = strtouint8(value);
            if(settings->ra_spectator > 1){
                settings->ra_spectator = 1;
            }
        }

        if(str_startswith(line, "screen_scale")){
            for(int i=0; i<strlen(line); i++){
                if(line[i] == '='){
                    eq_pos = i;
                }
                if((eq_pos)&&(i>eq_pos)&&(line[i]!=' ')){
                    v_start = i;
                    break;
                }
            }
            strcpy(value, line+v_start);
            if(str_endswith(value, "\r\n")){
                    value[strlen(value)-2] = '\0';
                }
            else if(str_endswith(value, "\n")){
                value[strlen(value)-1] = '\0';
            }
            settings->scale = strtouint8(value);
            if(settings->scale > 2){
                settings->scale = 1;
            }
        }

        if(str_startswith(line, "state_path")){
            for(int i=0; i<strlen(line); i++){
                if(line[i] == '='){
                    eq_pos = i;
                }
                if((eq_pos)&&(i>eq_pos)&&(line[i]!=' ')){
                    v_start = i;
                    break;
                }
            }
            strcpy(value, line+v_start);
            if(strlen(value) >= 6){
                if(str_endswith(value, "\r\n")){
                    value[strlen(value)-2] = '\0';
                }
                else if(str_endswith(value, "\n")){
                    value[strlen(value)-1] = '\0';
                }
                strcpy(settings->state_path, value);
            }
        }

        if(str_startswith(line, "ra_encore")){
            for(int i=0; i<strlen(line); i++){
                if(line[i] == '='){
                    eq_pos = i;
                }
                if((eq_pos)&&(i>eq_pos)&&(line[i]!=' ')){
                    v_start = i;
                    break;
                }
            }
            strcpy(value, line+v_start);
            if(str_endswith(value, "\r\n")){
                    value[strlen(value)-2] = '\0';
                }
            else if(str_endswith(value, "\n")){
                value[strlen(value)-1] = '\0';
            }
            settings->ra_encore = strtouint8(value);
            if(settings->ra_encore > 1){
                settings->ra_encore = 1;
            }
        }

        if(str_startswith(line, "base_path")){
            for(int i=0; i<strlen(line); i++){
                if(line[i] == '='){
                    eq_pos = i;
                }
                if((eq_pos)&&(i>eq_pos)&&(line[i]!=' ')){
                    v_start = i;
                    break;
                }
            }
            strcpy(value, line+v_start);
            if(strlen(value) >= 6){
                if(str_endswith(value, "\r\n")){
                    value[strlen(value)-2] = '\0';
                }
                else if(str_endswith(value, "\n")){
                    value[strlen(value)-1] = '\0';
                }
                strcpy(settings->base_path, value);
            }
        }

        if(str_startswith(line, "save_path")){
            for(int i=0; i<strlen(line); i++){
                if(line[i] == '='){
                    eq_pos = i;
                }
                if((eq_pos)&&(i>eq_pos)&&(line[i]!=' ')){
                    v_start = i;
                    break;
                }
            }
            strcpy(value, line+v_start);
            if(strlen(value) >= 6){
                if(str_endswith(value, "\r\n")){
                    value[strlen(value)-2] = '\0';
                }
                else if(str_endswith(value, "\n")){
                    value[strlen(value)-1] = '\0';
                }
                strcpy(settings->save_path, value);
            }
        }

        if(str_startswith(line, "bios")){
            for(int i=0; i<strlen(line); i++){
                if(line[i] == '='){
                    eq_pos = i;
                }
                if((eq_pos)&&(i>eq_pos)&&(line[i]!=' ')){
                    v_start = i;
                    break;
                }
            }
            strcpy(value, line+v_start);
            if(str_endswith(value, "\r\n")){
                    value[strlen(value)-2] = '\0';
                }
            else if(str_endswith(value, "\n")){
                value[strlen(value)-1] = '\0';
            }
            settings->bios = strtouint8(value);
            if(settings->bios > 2){
                settings->bios = 0;
            }
        }
    }
		
	fclose(fptr);
    return 0;
}


u8 write_settings(settings_t *settings){
    FILE *fptr = fopen("sdmc:/CtrBoy/settings.toml", "wb");
    if(fptr == NULL){
        return 1;
    }

    //format each setting line and write it to the settings file
    fprintf(fptr, "dmg_color_mode = %s\n", color_modes[settings->dmg_palette]);
    fprintf(fptr, "screen_scale = %d\n", settings->scale);
    fprintf(fptr, "bios = %d\n", settings->bios);
    fprintf(fptr, "retroachievements = %d\n", settings->retroachievements);
    fprintf(fptr, "ra_encore = %d\n", settings->ra_encore);
    fprintf(fptr, "ra_spectator = %d\n", settings->ra_spectator);
    fprintf(fptr, "base_path = %s\n", strlen(settings->base_path) > 0 ? settings->base_path : "default");
    fprintf(fptr, "save_path = %s\n", strlen(settings->save_path) > 0 ? settings->save_path : "game");
    fprintf(fptr, "state_path = %s\n", strlen(settings->state_path) > 0 ? settings->state_path : "game");
    fprintf(fptr, "screenshot_path = %s\n", strlen(settings->screenshot_path) > 0 ? settings->screenshot_path : "game");

    fclose(fptr);

    return 0;
}