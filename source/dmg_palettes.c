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

#include "dmg_palettes.h"

/**
 * Get the name of a game from the ROM header
 */
void get_header_name_from_rom(u8* header, char* name_string){
	//check if the game is GBC and change the name size and change the name accordingly
	if((header[0x0134+15] == 0x80) || (header[0x0134+15] == 0xC0)){
		snprintf(name_string, 16, "%s", header+0x0134);
	}
	else{
		snprintf(name_string, 17, "%s", header+0x0134);
	}
}

/**
 * Set the color palette to one of the CGB bootrom palettes, palette data at <https://tcrf.net/Notes:Game_Boy_Color_Bootstrap_ROM>
 */
void auto_assign_color(u8 color_hash, char fourth_char, u16 *palette){
    size_t palette_size = 3 * 4 * sizeof(u16);

	//switch the color hash of the game and compare it with the fourth char of the header name when needed
	switch (color_hash)
	{
	case 0x86:
	case 0xA8:
		{
			const u16 game_palette[3][4] =
			{
				{0xFE28, 0xFEA0, 0x91C0, 0x4800},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFF3, 0x95BF, 0x64AE, 0x01C7}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x19:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xCE2E, 0xF800, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x15:
	case 0xDB:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFFE0, 0xF800, 0x0000},
				{0xFFFF, 0xFFE0, 0xF800, 0x0000},
				{0xFFFF, 0xFFE0, 0xF800, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x0D:
        if(fourth_char == 'R'){
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFFE0, 0xF800, 0x0000},
				{0xFFFF, 0x5B77, 0xF800, 0x001F},
				{0xFFFF, 0xFFE0, 0xF800, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
        else if(fourth_char == 'E'){
            const u16 game_palette[3][4] =
			{
				{0xFE28, 0xFEA0, 0x91C0, 0x4800},
				{0xFE28, 0xFEA0, 0x91C0, 0x4800},
				{0xFFFF, 0x8C7B, 0x5291, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
        break;

	case 0x69:
	case 0xF2:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFFE0, 0xF800, 0x0000},
				{0xFFFF, 0x5B77, 0xF800, 0x001F},
				{0xFFFF, 0xFFE0, 0xF800, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x27:
        if(fourth_char == 'B'){
            const u16 game_palette[3][4] =
			{
				{0xFB0A, 0xD000, 0x6000, 0x0000},
				{0x001F, 0xFFFF, 0xFFEF, 0x043F},
				{0xA4FF, 0xFFE0, 0x0300, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
		else if(fourth_char == 'N'){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0x7FE6, 0x0420, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
        break;

	case 0x49:
	case 0x5C:
		{
			const u16 game_palette[3][4] =
			{	
				{0xFB0A, 0xD000, 0x6000, 0x0000},
				{0x001F, 0xFFFF, 0xFFEF, 0x043F},
				{0xA4FF, 0xFFE0, 0x0300, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

    case 0xB3:
        if(fourth_char == 'B'){
            const u16 game_palette[3][4] =
			{
				{0xFB0A, 0xD000, 0x6000, 0x0000},
				{0x001F, 0xFFFF, 0xFFEF, 0x043F},
				{0xA4FF, 0xFFE0, 0x0300, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }

        else if(fourth_char == 'U'){
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFB80, 0x9200, 0x0000},
				{0xFFFF, 0xFB80, 0x9200, 0x0000},
				{0xFFFF, 0xAD70, 0x438F, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
        else if(fourth_char == 'R'){
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0x57E0, 0xFA00, 0x0000},
				{0xFFFF, 0x5DFF, 0xF800, 0x001F},
				{0xFFFF, 0x57E0, 0xFA00, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }
        break;

    case 0x59:
        {
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFB80, 0x9200, 0x0000},
				{0xFFFF, 0x5DFF, 0xF800, 0x001F},
				{0xFFFF, 0xAD70, 0x438F, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
        }

    case 0xC6:
        if(fourth_char == 'A'){
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFB80, 0x9200, 0x0000},
				{0xFFFF, 0x5DFF, 0xF800, 0x001F},
				{0xFFFF, 0xAD70, 0x438F, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
		else if(fourth_char == ' '){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x7FE6, 0x0318, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
        break;

    case 0x8C:
        {
            const u16 game_palette[3][4] =
			{
				{0xFFF3, 0x95BF, 0x64AE, 0x01C7},
				{0xFFF3, 0x95BF, 0x64AE, 0x01C7},
				{0xFFF3, 0x95BF, 0x64AE, 0x01C7}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

    case 0xCE:
    case 0xC1:
    case 0xF0:
        {
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFFFF, 0x653F, 0x001F},
				{0xFFFF, 0xFD6C, 0x8180, 0x0000},
				{0x6FE0, 0xFFFF, 0xFA89, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

    case 0xBF:
        if(fourth_char == 'C'){
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFFFF, 0x653F, 0x001F},
				{0xFFFF, 0xFD6C, 0x8180, 0x0000},
				{0x6FE0, 0xFFFF, 0xFA89, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
		else if(fourth_char == ' '){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x8C7B, 0x5291, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
        break;

	case 0x9D:
		{
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFD6C, 0x8180, 0x0000},
				{0xFFFF, 0x8C7B, 0x5291, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }
	
	case 0x4B:
	case 0x90:
	case 0x9A:
	case 0xBD:
		{
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x7FE6, 0x0420, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

	case 0x28:
		if(fourth_char == 'F'){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x7FE6, 0x0420, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
		else if(fourth_char == 'A'){
			const u16 game_palette[3][4] =
			{
				{0x0000, 0x0430, 0xFEE0, 0xFFFF},
				{0x0000, 0x0430, 0xFEE0, 0xFFFF},
				{0x0000, 0x0430, 0xFEE0, 0xFFFF}
			};
			memcpy(palette, game_palette, palette_size);
		}
		break;

	case 0x8B:
	case 0x17:
		{
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0x7FE6, 0x0420, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

    case 0x36:
        {
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFFFF, 0x653F, 0x001F},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0x56E0, 0xFC20, 0xFFE0, 0xFFFF}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

    case 0x34:
        {
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x7FE0, 0xB380, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

    case 0x66:
        if(fourth_char == 'E'){
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x7FE0, 0xB380, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
		else if(fourth_char == 'L'){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x7FE6, 0x0318, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
        break;
    
    case 0xF4:
        if(fourth_char == ' '){
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x7FE0, 0xB380, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
		else if(fourth_char == '-'){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0x7FE6, 0x0318, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
        break;

    case 0x3D:
        {
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x57E0, 0xFA00, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }
    
    case 0x6A:
        if(fourth_char == 'I'){
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x57E0, 0xFA00, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
        else if(fourth_char == 'K'){
            const u16 game_palette[3][4] =
			{
				{0xFE28, 0xFEA0, 0x91C0, 0x4800},
				{0xFFFF, 0x5DFF, 0xF800, 0x001F},
                {0xFFFF, 0x8C7B, 0x5291, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
        break;

    case 0x95:
        {
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0x57E0, 0xFA00, 0x0000},
				{0xFFFF, 0x5DFF, 0xF800, 0x001F},
				{0xFFFF, 0x57E0, 0xFA00, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

    case 0x71:
    case 0xFF:
        {
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFCE0, 0xF800, 0x0000},
				{0xFFFF, 0xFCE0, 0xF800, 0x0000},
				{0xFFFF, 0xFCE0, 0xF800, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

    case 0x3E:
    case 0xE0:
        {
            const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFCE0, 0xF800, 0x0000},
				{0xFFFF, 0x5DFF, 0xF800, 0x001F},
				{0xFFFF, 0xFCE0, 0xF800, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

    case 0x88:
        {
            const u16 game_palette[3][4] =
			{
				{0xA4FF, 0xFFE0, 0x0300, 0x0000},
				{0xA4FF, 0xFFE0, 0x0300, 0x0000},
				{0xA4FF, 0xFFE0, 0x0300, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

    case 0x1D:
        {
            const u16 game_palette[3][4] =
			{
				{0xFB0A, 0xD000, 0x6000, 0x0000},
				{0xFB0A, 0xD000, 0x6000, 0x0000},
				{0xA4FF, 0xFFE0, 0x0300, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
            break;
        }

    case 0x3C:
        {
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

    case 0x4E:
        {
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFFEF, 0x043F, 0xF800},
                {0xFFFF, 0x653F, 0x001F, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

    case 0x9C:
        {
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0x8C7B, 0x5291, 0x0000},
				{0xFE28, 0xFEA0, 0x91C0, 0x4800},
                {0xFFFF, 0x8C7B, 0x5291, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0xC9:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFBA0, 0x9200, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000},
                {0xFFF9, 0x677D, 0x9C26, 0x5ACB}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x61:
		if(fourth_char == 'E'){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
		else if(fourth_char == 'A'){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0x7FE6, 0x0420, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
        break;

	case 0x39:
	case 0x43:
	case 0x97:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0xFD6C, 0x8180, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x01:
	case 0x10:
	case 0x29:
	case 0x52:
	case 0x5D:
	case 0x68:
	case 0x6D:
	case 0xF6:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0x7FE6, 0x0420, 0x0000},
				{0xFFFF, 0xFD6C, 0x8180, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x0C:
	case 0x16:
	case 0x35:
	case 0x67:
	case 0x75:
	case 0x92:
	case 0x99:
	case 0xB7:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFD6C, 0x8180, 0x0000},
				{0xFFFF, 0xFD6C, 0x8180, 0x0000},
				{0xFFFF, 0xFD6C, 0x8180, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0xA5:
		if(fourth_char == 'R'){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0x7FE6, 0x0420, 0x0000},
				{0xFFFF, 0x7FE6, 0x0420, 0x0000},
				{0xFFFF, 0xFD6C, 0x8180, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
		else if(fourth_char == 'A'){
			const u16 game_palette[3][4] =
			{
				{0x0000, 0x0430, 0xFEE0, 0xFFFF},
				{0x0000, 0x0430, 0xFEE0, 0xFFFF},
				{0x0000, 0x0430, 0xFEE0, 0xFFFF}
			};
			memcpy(palette, game_palette, palette_size);
		}
		break;

	case 0xA2:
	case 0xF7:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0x7FE6, 0x0420, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0xFD6C, 0x8180, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0xE8:
		{
			const u16 game_palette[3][4] =
			{
				{0x0000, 0x0430, 0xFEE0, 0xFFFF},
				{0x0000, 0x0430, 0xFEE0, 0xFFFF},
				{0x0000, 0x0430, 0xFEE0, 0xFFFF}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x18:
        if(fourth_char == 'K'){
            const u16 game_palette[3][4] =
			{
				{0xFE28, 0xFEA0, 0x91C0, 0x4800},
				{0xFFFF, 0x5DFF, 0xF800, 0x001F},
                {0xFFFF, 0x8C7B, 0x5291, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
        }
		else if(fourth_char == 'I'){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x7FE6, 0x0318, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
        break;

	case 0x6B:
		{
			const u16 game_palette[3][4] =
			{
				{0xFE28, 0xFEA0, 0x91C0, 0x4800},
				{0xFFFF, 0x5DFF, 0xF800, 0x001F},
                {0xFFFF, 0x8C7B, 0x5291, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x14:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0x7FE6, 0x0420, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0xD3:
		if(fourth_char == 'R'){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x8C7B, 0x5291, 0x0000},
				{0xFFFF, 0x8C7B, 0x5291, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
		else if(fourth_char == 'I'){
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFD6C, 0x8180, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0xAD70, 0x438F, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
		break;

	case 0x58:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xA534, 0x528A, 0x0000},
				{0xFFFF, 0xA534, 0x528A, 0x0000},
				{0xFFFF, 0xA534, 0x528A, 0x0000} 
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x6F:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFE60, 0x9B00, 0x0000},
				{0xFFFF, 0xFE60, 0x9B00, 0x0000},
				{0xFFFF, 0xFE60, 0x9B00, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x00:
	case 0x3F:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x7FE6, 0x0318, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x70:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0x07E0, 0x3420, 0x0240},
				{0xFFFF, 0x653F, 0x001F, 0x0000},
				{0xFFFF, 0xFC30, 0x91C7, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0xAA:
		{
			const u16 game_palette[3][4] =
			{
				{0xFFFF, 0xFC30, 0x91C7, 0x0000},
				{0xFFFF, 0x7FE6, 0x0318, 0x0000},
				{0xFFFF, 0x7FE6, 0x0318, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
			break;
		}

	case 0x46:
		if(fourth_char == 'R'){
			const u16 game_palette[3][4] =
			{
				{0xFFE0, 0xF800, 0x6000, 0x0000},
				{0xFFFF, 0x7FE6, 0x0420, 0x0000},
				{0xFFFF, 0x653F, 0x001F, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
		else if(fourth_char == 'E'){
			const u16 game_palette[3][4] =
			{
				{0x0000, 0xFFFF, 0xFC90, 0x91C7},
				{0x0000, 0xFFFF, 0xFC90, 0x91C7},
                {0xB5BF, 0xFF52, 0xAC48, 0x0000}
			};
			memcpy(palette, game_palette, palette_size);
		}
		break;

	default:
		{
			const u16 game_palette[3][4] =
			{
				{0xB602, 0x6C20, 0x5B82, 0x3AE3},
				{0xB602, 0x6C20, 0x5B82, 0x3AE3},
				{0xB602, 0x6C20, 0x5B82, 0x3AE3}
			};
			memcpy(palette, game_palette, palette_size);
		}
		break;
	}
}

void set_dmg_palette(u8 palette_idx, u8 color_hash, u8 *rom, u16 *palette){

	//green scale DMG palette
    if(palette_idx == 0){
        const u16 dmg_palette[3][4] = {
			{0xB602, 0x6C20, 0x5B82, 0x3AE3},
			{0xB602, 0x6C20, 0x5B82, 0x3AE3},
			{0xB602, 0x6C20, 0x5B82, 0x3AE3}
		};
			memcpy(palette, dmg_palette, 3*4*sizeof(u16));
    }
	//grey scale GB Pocket palette
    else if(palette_idx == 1){
		u16 pocket_palette[3][4] = {
			{0xDEDB, 0xA534, 0x52AA, 0x0000},
			{0xDEDB, 0xA534, 0x52AA, 0x0000},
			{0xDEDB, 0xA534, 0x52AA, 0x0000}
		};

		memcpy(palette, pocket_palette, 3*4*sizeof(u16));
    }
    else if(palette_idx == 2){
		//get the name of the game and pass the fourth char to auto_assign_color
        char header_name[17];
        get_header_name_from_rom(rom, header_name);

        auto_assign_color(color_hash, header_name[3], palette);
    }
}