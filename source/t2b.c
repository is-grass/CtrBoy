/**
 * Extended font, wchar support and buffer rendering.
 *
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
 * 
 * ----------------------------------------------------------------------------
 * Based on original work licensed under 0BSD:
 * 
 * Copyright (C) 2019-2022 by Mahyar Koshkouei <mk@deltabeard.com>
 * 
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH
 * REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
 * AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT,
 * INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM
 * LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR
 * OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
 * PERFORMANCE OF THIS SOFTWARE.
 */

#include <3ds.h>
#include <string.h>
#include <wchar.h>

/**
 * Retrieves the glyph data for a wide character.
 */
void get_wchar(u16 *fbuf, wchar_t l, u16 color, u16 bgcolor){
	u8 letter[8];
	u8 row;

	switch(l)
	{
		case L'a':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b00111100,
									0b00000110,
									0b00111110,
									0b01100110,
									0b00111110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'A':
		{
			const u8 letter_[8]={0b00111100,
						              0b01100110,
						              0b01100110,
						              0b01111110,
						              0b01100110,
						              0b01100110,
						              0b01100110,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'à':
		{
			const u8 letter_[8]={0b00110000,
									0b00011000,
									0b00111100,
									0b00000110,
									0b00111110,
									0b01100110,
									0b00111110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'À':
		{
			const u8 letter_[8]={0b00110000,
									0b00011000,
									0b00111100,
									0b01100110,
									0b01111110,
									0b01100110,
									0b01100110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'b':
		{
			const u8 letter_[8]={0b01100000,
									0b01100000,
									0b01111100,
									0b01100110,
									0b01100110,
									0b01100110,
									0b01111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'B':
		{
			const u8 letter_[8]={0b01111100,
						              0b01100110,
						              0b01100110,
						              0b01111100,
						              0b01100110,
						              0b01100110,
						              0b01111100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'c':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b00111100,
									0b01100110,
									0b01100000,
									0b01100110,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'C':
		{
			const u8 letter_[8]={0b00011110,
						              0b00110000,
						              0b01100000,
						              0b01100000,
						              0b01100000,
						              0b00110000,
						              0b00011110,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'd':
		{
			const u8 letter_[8]={0b00000110,
									0b00000110,
									0b00111110,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00111110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'D':
		{
			const u8 letter_[8]={0b01111000,
						              0b01101100,
						              0b01100110,
						              0b01100110,
						              0b01100110,
						              0b01101100,
						              0b01111000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'e':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b00111100,
									0b01100110,
									0b01111110,
									0b01100000,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'E':
		{
			const u8 letter_[8]={0b01111110,
						              0b01100000,
						              0b01100000,
						              0b01111000,
						              0b01100000,
						              0b01100000,
						              0b01111110,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'è':
		{
			const u8 letter_[8]={0b00110000,
									0b00011000,
									0b00111100,
									0b01100110,
									0b01111110,
									0b01100000,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'È':
		{
			const u8 letter_[8]={0b00110000,
									0b00011000,
									0b01111110,
									0b01100000,   
									0b01111000,   
									0b01100000, 
									0b01111110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'é':
		{
			const u8 letter_[8]={0b00001100,
									0b00011000,
									0b00111100,
									0b01100110,
									0b01111110,
									0b01100000,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'É':
		{
			const u8 letter_[8]={0b00001100,
									0b00011000,
									0b01111110,
									0b01100000,   
									0b01111000,   
									0b01100000, 
									0b01111110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'f':
		{
			const u8 letter_[8]={0b00011100,
									0b00110110,
									0b00110000,
									0b01111100,
									0b00110000,
									0b00110000,
									0b00110000,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'F':
		{
			const u8 letter_[8]=	 {0b01111110,
						              0b01100000,
						              0b01100000,
						              0b01111000,
						              0b01100000,
						              0b01100000,
						              0b01100000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'g':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b00111110,
									0b01100110,
									0b01100110,
									0b00111110,
									0b00000110,
									0b00111100};
			memcpy(letter,letter_,8);
			break;
		}
		case L'G':
		{
			const u8 letter_[8]={0b00111100,
						              0b01100110,
						              0b01100000,
						              0b01101110,
						              0b01100110,
						              0b01100110,
						              0b00111110,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'h':
		{
			const u8 letter_[8]={0b01100000,
									0b01100000,
									0b01111100,
									0b01100110,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'H':
		{
			const u8 letter_[8]={0b01100110,
						              0b01100110,
						              0b01100110,
						              0b01111110,
						              0b01100110,
						              0b01100110,
						              0b01100110,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'i':
		{
			const u8 letter_[8]={0b00011000,
									0b00000000,
									0b00111000,
									0b00011000,
									0b00011000,
									0b00011000,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'I':
		{
			const u8 letter_[8]={0b00111100,
									0b00011000,
									0b00011000,
									0b00011000,
									0b00011000,
									0b00011000,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'ì':
		{
			const u8 letter_[8]={0b00110000,
									0b00011000,
									0b00111000,
									0b00011000,
									0b00011000,
									0b00011000,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'Ì':
		{
			const u8 letter_[8]={0b00110000,
									0b00011000,
									0b00111100,
									0b00011000,
									0b00011000,
									0b00011000,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'j':
		{
			const u8 letter_[8]={0b00001100,
									0b00000000,
									0b00011100,
									0b00001100,
									0b00001100,
									0b01101100,
									0b01101100,
									0b00111000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'J':
		{
			const u8 letter_[8]={0b00000110,
									0b00000110,
									0b00000110,
									0b00000110,
									0b00000110,
									0b01100110,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'k':
		{
			const u8 letter_[8]={0b01100000,
									0b01100000,
									0b01100110,
									0b01101100,
									0b01111000,
									0b01101100,
									0b01100110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'K':
		{
			const u8 letter_[8]={0b11000110,
									0b11001100,
									0b11011000,
									0b11110000,
									0b11011000,
									0b11001100,
									0b11000110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'l':
		{
			const u8 letter_[8]={0b00111000,
									0b00011000,
									0b00011000,
									0b00011000,
									0b00011000,
									0b00011000,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'L':
		{
			const u8 letter_[8]={0b01100000,
									0b01100000,
									0b01100000,
									0b01100000,
									0b01100000,
									0b01100000,
									0b01111110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'm':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b01101100,
									0b01111110,
									0b01101010,
									0b01101010,
									0b01101010,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'M':
		{
			const u8 letter_[8]={0b11000110,
									0b11101110,
									0b11111110,
									0b11010110,
									0b11000110,
									0b11000110,
									0b11000110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'n':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b01111100,
									0b01100110,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'N':
		{
			const u8 letter_[8]={0b11000110,
									0b11100110,
									0b11110110,
									0b11011110,
									0b11001110,
									0b11000110,
									0b11000110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'o':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b00111100,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'O':
		{
			const u8 letter_[8]={0b00111100,
						              0b01100110,
						              0b01100110,
						              0b01100110,
						              0b01100110,
						              0b01100110,
						              0b00111100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'ò':
		{
			const u8 letter_[8]={0b00110000,
									0b00011000,
									0b00111100,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'Ò':
		{
			const u8 letter_[8]={0b00110000,
									0b00011000,
									0b00111100,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'p':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b01111100,
									0b01100110,
									0b01100110,
									0b01111100,
									0b01100000,
									0b01100000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'P':
		{
			const u8 letter_[8]={0b01111100,
						              0b01100110,
						              0b01100110,
						              0b01111100,
						              0b01100000,
						              0b01100000,
						              0b01100000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'q':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b00111110,
									0b01100110,
									0b01100110,
									0b00111110,
									0b00000110,
									0b00000110};
			memcpy(letter,letter_,8);
			break;
		}
		case L'Q':
		{
			const u8 letter_[8]={0b01111000,
						              0b11001100,
						              0b11001100,
						              0b11001100,
						              0b11001100,
						              0b11011100,
						              0b01111110,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'r':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b01101100,
									0b01110110,
									0b01100000,
									0b01100000,
									0b01100000,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'R':
		{
			const u8 letter_[8]={0b01111100,
						              0b01100110,
						              0b01100110,
						              0b01111100,
						              0b01101100,
						              0b01100110,
						              0b01100110,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L's':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b00111110,
									0b01100000,
									0b00111100,
									0b00000110,
									0b01111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'S':
		{
			const u8 letter_[8]={0b00111100,
						              0b01100110,
						              0b01110000,
						              0b00111100,
						              0b00001110,
						              0b01100110,
						              0b00111100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L't':
		{
			const u8 letter_[8]={0b00000000,
									0b00110000,
									0b01111100,
									0b00110000,
									0b00110000,
									0b00110110,
									0b00011100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'T':
		{
			const u8 letter_[8]={0b01111110,
						              0b00011000,
						              0b00011000,
						              0b00011000,
						              0b00011000,
						              0b00011000,
						              0b00011000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'u':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b01100110,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00111110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'U':
		{
			const u8 letter_[8]={0b01100110,
						              0b01100110,
						              0b01100110,
						              0b01100110,
						              0b01100110,
						              0b01100110,
						              0b00111100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'ù':
		{
			const u8 letter_[8]={0b00110000,
									0b00011000,
									0b01100110,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00111110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'Ù':
		{
			const u8 letter_[8]={0b00110000,
									0b00011000,
									0b01100110,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00111100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'v':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00111100,
									0b00011000,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'V':
		{
			const u8 letter_[8]={0b01100110,
						              0b01100110,
						              0b01100110,
						              0b01100110,
						              0b00111100,
						              0b00111100,
						              0b00011000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'w':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b01101010,
									0b01101010,
									0b01101010,
									0b01111110,
									0b01101100,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'W':
		{
			const u8 letter_[8]={0b11000110,
						              0b11000110,
						              0b11000110,
						              0b11010110,
						              0b11111110,
						              0b11101110,
						              0b11000110,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'x':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b01100110,
									0b00111100,
									0b00011000,
									0b00111100,
									0b01100110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'X':
		{
			const u8 letter_[8]={0b11000011,
						              0b01100110,
						              0b00111100,
						              0b00011000,
						              0b00111100,
						              0b01100110,
						              0b11000011,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'y':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b01100110,
									0b01100110,
									0b01100110,
									0b00111110,
									0b00000110,
									0b00111100};
			memcpy(letter,letter_,8);
			break;
		}
		case L'Y':
		{
			const u8 letter_[8]={0b11000011,
						              0b01100110,
						              0b00111100,
						              0b00011000,
						              0b00011000,
						              0b00011000,
						              0b00011000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'z':
		{
			const u8 letter_[8]={0b00000000,
									0b00000000,
									0b01111110,
									0b00001100,
									0b00011000,
									0b00110000,
									0b01111110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
		case L'Z':
		{
			const u8 letter_[8]={0b11111110,
						              0b00001100,
						              0b00011000,
						              0b00110000,
						              0b01100000,
						              0b11000000,
						              0b11111110,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'-':
		{
			const u8 letter_[8]={0b00000000,
						              0b00000000,
						              0b00000000,
									  0b01111110,
						              0b00000000,
						              0b00000000,
						              0b00000000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L'_':
		{
			const u8 letter_[8]={0b00000000,
						              0b00000000,
						              0b00000000,
									  0b00000000,
						              0b00000000,
						              0b00000000,
						              0b00000000,
						              0b01111110};
			memcpy(letter,letter_,8);
			break;
		}

        case L'(':
		case L'[':
		case L'{':
		{
			const u8 letter_[8]={0b00001100,
						              0b00011000,
						              0b00110000,
									  0b00110000,
						              0b00110000,
						              0b00011000,
						              0b00001100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

        case L')':
		case L']':
		case L'}':
		{
			const u8 letter_[8]={0b00110000,
						              0b00011000,
						              0b00001100,
									  0b00001100,
						              0b00001100,
						              0b00011000,
						              0b00110000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L',':
		{
			const u8 letter_[8]={0b00000000,
						              0b00000000,
						              0b00000000,
									  0b00000000,
						              0b00000000,
						              0b00011000,
						              0b00011000,
						              0b00110000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'.':
		{
			const u8 letter_[8]={0b00000000,
						              0b00000000,
						              0b00000000,
									  0b00000000,
						              0b00000000,
						              0b00011000,
						              0b00011000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'!':
		{
			const u8 letter_[8]={0b00011000,
						              0b00011000,
						              0b00011000,
									  0b00011000,
						              0b00011000,
						              0b00000000,
						              0b00011000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'&':
		{
			const u8 letter_[8]={0b00111000,
						              0b01101100,
						              0b01101000,
									  0b01110110,
						              0b11011100,
						              0b11001110,
						              0b01111011,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'\'':
		{
			const u8 letter_[8]={0b00011000,
						              0b00011000,
						              0b00110000,
									  0b00000000,
						              0b00000000,
						              0b00000000,
						              0b00000000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'0':
		{
			const u8 letter_[8]={0b00111100,
						              0b01100110,
						              0b01101110,
									  0b01111110,
						              0b01110110,
						              0b01100110,
						              0b00111100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'1':
		{
			const u8 letter_[8]={0b00011000,
						              0b00111000,
						              0b01111000,
									  0b00011000,
						              0b00011000,
						              0b00011000,
						              0b00011000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'2':
		{
			const u8 letter_[8]={0b00111100,
						              0b01100110,
						              0b00000110,
									  0b00001100,
						              0b00011000,
						              0b00110000,
						              0b01111110,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'3':
		{
			const u8 letter_[8]={0b00111100,
						              0b01100110,
						              0b00000110,
									  0b00011100,
						              0b00000110,
						              0b01100110,
						              0b00111100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'4':
		{
			const u8 letter_[8]={0b00011100,
						              0b00111100,
						              0b01101100,
									  0b11001100,
						              0b11111110,
						              0b00001100,
						              0b00001100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'5':
		{
			const u8 letter_[8]={0b01111110,
						              0b01100000,
						              0b01111100,
									  0b00000110,
						              0b00000110,
						              0b01100110,
						              0b00111100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'6':
		{
			const u8 letter_[8]={0b00011100,
						              0b00110000,
						              0b01100000,
									  0b01111100,
						              0b01100110,
						              0b01100110,
						              0b00111100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'7':
		{
			const u8 letter_[8]={0b01111110,
						              0b00000110,
						              0b00000110,
									  0b00001100,
						              0b00011000,
						              0b00011000,
						              0b00011000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'8':
		{
			const u8 letter_[8]={0b00111100,
						              0b01100110,
						              0b01100110,
									  0b00111100,
						              0b01100110,
						              0b01100110,
						              0b00111100,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'9':
		{
			const u8 letter_[8]={0b00111100,
						              0b01100110,
						              0b01100110,
									  0b00111110,
						              0b00000110,
						              0b00001100,
						              0b00111000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'%':
		{
			const u8 letter_[8]={0b01100010,
									0b01100100,
									0b00001000,
									0b00010000,
									0b00100000,
									0b01000110,
									0b10000110,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L';':
		{
			const u8 letter_[8]={0b00000000,
						              0b00000000,
						              0b00011000,
									  0b00011000,
						              0b00000000,
						              0b00011000,
						              0b00011000,
						              0b00110000};
			memcpy(letter,letter_,8);
			break;
		}

		case L':':
		{
			const u8 letter_[8]={0b00000000,
									0b00111000,
									0b00111000,
									0b00000000,
									0b00000000,
									0b00111000,
									0b00111000,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'/':
		{
			const u8 letter_[8]={0b00000011,
									0b00000110,
									0b00001100,
									0b00011000,
									0b00110000,
									0b01100000,
									0b11000000,
									0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		case L'\\':
		{
			const u8 letter_[8]={
									  0b11000000,
									  0b01100000,
									  0b00110000,
									  0b00011000,
									  0b00001100,
									  0b00000110,
									  0b00000011,
									  0b00000000};
			memcpy(letter,letter_,8);
			break;
		}

		default:
		{
			const u8 letter_[8]={0b00000000,
						              0b00000000,
						              0b00000000,
						              0b00000000,
						              0b00000000,
						              0b00000000,
						              0b00000000,
						              0b00000000};
			memcpy(letter,letter_,8);
			break;
		}
	}
	
	for(u8 y=0;y<8;y++) {
		row=letter[y];
		for(u8 x=0;x<8;x++) {
			if(row & 128) {
				fbuf[y*8+x]=color;
			} else {
				fbuf[y*8+x]=bgcolor;
			}
			row=row<<1;
		}
	}
}


void format_text_to_buf(char *s, u16 x, u16 y, u16 color, u16 bgcolor, u16 *buf, u16 sc_width, u16 buf_width) {
	u16 fbuf[8*8];

	//cycle every character in the string
	for(u8 i=0;i<strlen(s);i++) {
		
		//convert a char into a wchar
		mbstate_t state = {0};
		wchar_t wc;

		if(s[i] != '\0'){
			size_t r = mbrtowc(&wc, &s[i], strlen(s), &state);
			//if the character was bigger than 1 byte advance the string of more than one byte
			if(r > 1 && r <= 6){
				i += r-1;
			}
		}

		//format the wchar into pixel data
		get_wchar(fbuf, wc, color, bgcolor);

		//copy each pixel of the character buffer to the correct framebuffer offset
		for(u8 y_p=0; y_p<8; y_p++){
			for(u8 x_p=0; x_p<8; x_p++){
				buf[x+((y_p+y)*buf_width)+x_p] = fbuf[x_p+(y_p*8)];
			}
		}

		//update the x coordinate for the next character
		x+=8;
		//break if the next character is outside of the screen
		if(x>sc_width) {
			break;
		}
	}
}
