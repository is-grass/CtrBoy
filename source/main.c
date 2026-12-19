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

//devkitpro 3ds headers
#include <3ds.h>
#include <citro2d.h>

//std headers
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <time.h>

#define ENABLE_LCD	1
#define ENABLE_SOUND 1
#define WALNUT_GB_RGB565_BIGENDIAN    0
#define WALNUT_CGB_IMPLEMENTATION

//declaration of emulator audio functions
u8 audio_read(u16 addr);
void audio_write(u16 addr, u8 val);

//project headers
#include "walnut_cgb.h"
#include "minigb_apu.h"
#include "t2b.h"
#include "str_util.h"
#include "rtc_types.h"
#include "touch.h"
#include "states.h"
#include "dir_utils.h"
#include "menus.h"
#include "screenshot.h"
#include "settings.h"
#include "dmg_palettes.h"
#include "bootrom.h"
#include "recent.h"

//emulator vars
static u8 ram[32768];
static u8 *rom = NULL;
static u8 *bootrom = NULL;

struct gb_priv {
    u32 lcd_line_hashes[LCD_HEIGHT];
    uint dma_pixel_buffer_chan;
};
static struct gb_priv gb_priv = { 0 };
static struct gb_s gb;
static struct minigb_apu_ctx ctx;

//dsp vars
static ndspWaveBuf waveBuf[4];
static audio_sample_t *audioBuffer = NULL;

Tex3DS_SubTexture subtex;
float scalex = 1.0f;
float scaley = 1.0f;
float startx = 0.0f;
float starty = 0.0f;

menu_message_t message;

static settings_t settings = {
    .scale = 1
};
bool bios_loaded = false;

//directory listing buffers
char *entries = NULL;
u32 *offsets = NULL;
//directory element count
s32 count = 0;

game_entry_t game;

//menu variables
bool menu = true;
bool settings_menu = false;
bool paused = false;
u64 p_time = 0;
u64 dp_time = 0;
char base_path[262] = {"sdmc:/CtrBoy/"};
char full_path[262];
char save_dir[262];
u32 entry_offset = 0;
u32 scrolling_string_off = 0;
u64 scrolling_time = 0;
u32 sel = 0;
bool savestate_menu = false;
bool save = false;
bool load = false;
bool recent_menu = false;

bool audio_enabled = false;

/**
 * Returns a byte from the ROM file at the given address.
 * @param gb An initialized Walnut-CGB instance
 * @param addr The address of the data beeing red
*/
static inline u8 gb_rom_read(struct gb_s *gb, const uint_fast32_t addr)
{
	(void) gb;
	return rom[addr];
}


/**
 * Returns two bytes from the ROM file at the given address.
 * @param gb An initialized Walnut-CGB instance
 * @param addr The address of the data beeing red
 */
static inline u16 gb_rom_read_16bit(struct gb_s *gb, const uint_fast32_t addr) {
      /*const uint8_t *src = &rom[addr];
      // Alignment check, not required for all platforms. ESP32 series mcu flash memory and psram sources *require* this
      if ((uintptr_t)src & 1) {
          // fallback to safe 8-bit reads when not aligned
          return ((uint16_t)src[0]) | ((uint16_t)src[1] << 8);          
      } 
      return *(uint16_t *)src;*/
  /* ISO C version below, above may require -fno-strict-aliasing */
  
      const u8 *src = &rom[addr];
      u16 val;
      memcpy(&val, src, sizeof(val));
      return val;
  
}

/**
 * Returns four bytes from the ROM file at the given address.
 * @param gb An initialized Walnut-CGB instance
 * @param addr The address of the data beeing red
 */
static inline u32 gb_rom_read_32bit(struct gb_s *gb, const uint_fast32_t addr) {
    const u8 *src = &rom[addr];

    // Alignment check: ESP32 flash / PSRAM require 32-bit alignment
    /*if ((uintptr_t)src & 3) {
        // fallback to safe 8-bit reads when not aligned
        return ((uint32_t)src[0]) |
               ((uint32_t)src[1] << 8) |
               ((uint32_t)src[2] << 16) |
               ((uint32_t)src[3] << 24);
    }

    return *(uint32_t *)src;*/

    /* ISO C version below, above may require -fno-strict-aliasing */
    
    u32 val;
    memcpy(&val, src, sizeof(val));
    return val;
    
}


/**
 * Returns a byte from the cartridge RAM at the given address.
 * @param gb An initialized Walnut-CGB instance
 * @param addr The address of the data beeing red
 */
static inline u8 gb_cart_ram_read(struct gb_s *gb, const uint_fast32_t addr)
{
	(void) gb;
	return ram[addr];
}

/**
 * Writes a given byte to the cartridge RAM at the given address.
 * @param gb An initialized Walnut-CGB instance
 * @param addr The address of the data beeing written
 * @param val The value to be written to RAM
 */
void gb_cart_ram_write(struct gb_s *gb, const uint_fast32_t addr,
		       const u8 val)
{
    (void)gb;
	ram[addr] = val;
}

static inline u8 gb_bootrom_read(struct gb_s *gb, const uint_fast16_t addr){
    (void)gb;
    return bootrom[addr];
}


u8 audio_read(u16 addr)
{
	return minigb_apu_audio_read(&ctx, addr);
}

void audio_write(u16 addr, u8 val)
{
	minigb_apu_audio_write(&ctx, addr, val);
}

/**
 * Ignore all errors.
 */
void gb_error(struct gb_s *gb, const enum gb_error_e gb_err, const uint16_t val)
{
	abort();
}

// Palette used by DMG games
u16 palette[3][4];

//Framebuffer and image object used by the whole app to draw on top screen
static u16 *gb_fb = NULL; 
static C3D_Tex gb_tex;
static C2D_Image gb_img;
//Emulator callback to write screen data from the emulator to the framebuffer
void lcd_draw_line(struct gb_s *gb, const uint8_t pixels[LCD_WIDTH],
		   const uint_fast8_t line)
{
	//Extract the line pointer from the framebuffer
    u16 *dst = &gb_fb[line * 256];

	//If gbc use the internal palette
	if(gb->cgb.cgbMode){
		for(unsigned int x = 0; x < LCD_WIDTH; x++){
			dst[x] = gb->cgb.fixPalette[pixels[x]];
		}
	}
    //if dmg use the palette selected by the user
	else{
		for(unsigned int x = 0; x < LCD_WIDTH; x++)
		{
			dst[x] = palette[(pixels[x] & LCD_PALETTE_ALL) >> 4]
					[pixels[x] & 3];
		}
	}
}

//Set the RTC based on the 48 byte footer stored in the selected save/state
u8 set_rtc(char* save_path){
    //Check if the mbc is MBC3/MBC30 only ones with rtc
    if(rom[0x0147] == 0x10 || rom[0x0147] == 0x0f){
        //Check if the save exists
        if(access(save_path, F_OK)){
            return 2;
        }

        //get file info
        struct stat st;
        int st_r = stat(save_path, &st);

        if(st_r < 0){
            return 1;
        }

        //open save file
        FILE *fptr = fopen(save_path, "rb");

        if(fptr == NULL){
            return 1;
        }

        //seek to the start of the rtc footer
        int fs_r = fseek(fptr, st.st_size - 48, SEEK_SET);
        if(fs_r < 0){
            fclose(fptr);
            return 1;
        }

        //read the footer in a footer struct, this way it will be easier to read the data
        rtc_footer footer;
        size_t fr_r = fread(&footer, sizeof(u8), sizeof(footer), fptr);

        if(fr_r < sizeof(footer)){
            fclose(fptr);
            return 1;
        }

        int fc_r = fclose(fptr);
        if(fc_r < 0){
            return 1;
        }

        //if the rtc is not paused go on with the calculation and setting
        if(!(footer.rtc_dh & 0x40)){
            //stitch the two day bytes in one 9 bit number
            u16 days = footer.rtc_dl | ((footer.rtc_dh & 0x01) << 8);

            //get the total amount of seconds passed from the rtc registers in the footer
            u64 total_seconds = (u64)days * 86400ULL
                                + (u64)footer.rtc_h * 3600ULL
                                + (u64)footer.rtc_m * 60ULL
                                + (u64)footer.rtc_s;

            //get the current time in UNIX format
            time_t c_time = time(NULL);

            //compare the current time with the saved time, useful when the user rolls back the system clock
            if(c_time > footer.timestamp){
                //if the current time is greater than the saved time we can simply get the elapsed seconds and add them to the total seconds
                u64 elapsed = c_time - footer.timestamp;

                total_seconds += elapsed;
            }
            else{
                //else we need to check how much the user rolled back the clock, if the date is not prior to game rtc setting moment we subtract the
                //difference from the total seconds else we put the total seconds to 0, hence the game rtc will present the date set on game creation
                //eg. on pokemon gold/silver/crystal intro
                u64 elapsed = footer.timestamp - c_time;

                if(elapsed <= total_seconds){
                    total_seconds -= elapsed;
                }
                else{
                    total_seconds = 0;
                }
            }

            //get the seconds for the current minute then calculate the number of minutes passed
            footer.rtc_s = total_seconds % 60;
            u64 total_minutes = total_seconds / 60;

            //get the minute for the current hour then calculate the number of hours passed
            footer.rtc_m = total_minutes % 60;
            u64 total_hours = total_minutes / 60;

            //get the hour for the current day then calculate the number of days passed
            footer.rtc_h = total_hours % 24;
            u64 total_days = total_hours / 24;

            //check if the days number exceeds the max 9 bit number
            if (total_days > 511) {
                footer.rtc_dh |= 0x80;
            }

            //get the number of actual days to set in the rtc registers
            u16 wrapped_days = total_days & 0x01FF;

            //separate the day word in two day bytes preserving the flags in rtc_dh
            footer.rtc_dl = wrapped_days & 0xFF;
            footer.rtc_dh = (footer.rtc_dh & 0xFE) | ((wrapped_days >> 8) & 0x01);

            //save the calculated rtc data to the emulator context
            gb.rtc_real.reg.high = footer.rtc_dh;
            gb.rtc_real.reg.yday = footer.rtc_dl;
            gb.rtc_real.reg.hour = footer.rtc_h;
            gb.rtc_real.reg.min = footer.rtc_m;
            gb.rtc_real.reg.sec = footer.rtc_s;

            gb.rtc_latched.reg.high = footer.latch_dh;
            gb.rtc_latched.reg.yday = footer.latch_dl;
            gb.rtc_latched.reg.hour = footer.latch_h;
            gb.rtc_latched.reg.min = footer.latch_m;
            gb.rtc_latched.reg.sec = footer.latch_s;
        } 
    }
    return 0;
}

//Save the current RTC data to the end of a state or a save, this is called after saving the game data so that the rtc data is saved at the end of the file
void save_rtc(FILE *fptr, bool force){
    //Check if the mbc is MBC3/MBC30, only ones with rtc
    if(rom[0x0147] == 0x10 || rom[0x0147] == 0x0f || force){
        //save the current data to an rtc struct then write it to the file
        rtc_footer footer = {
            .rtc_dh = gb.rtc_real.reg.high,
            .rtc_dl = gb.rtc_real.reg.yday,
            .rtc_h = gb.rtc_real.reg.hour,
            .rtc_m = gb.rtc_real.reg.min,
            .rtc_s = gb.rtc_real.reg.sec,
            .latch_dh = gb.rtc_latched.reg.high,
            .latch_dl = gb.rtc_latched.reg.yday,
            .latch_h = gb.rtc_latched.reg.hour,
            .latch_m = gb.rtc_latched.reg.min,
            .latch_s = gb.rtc_latched.reg.sec,
            .timestamp = time(NULL)
        };
        fwrite(&footer, sizeof(u8), sizeof(footer), fptr);
    }
}

//Save the game sram to a file
u8 save_sram(char *path, u32 max_p_lenght){
    //check if the allocated string is big enough and if it is change the extension from the rom one to .sav
    u32 len = strlen(path);
    if(str_endswith(path, ".gb") && max_p_lenght > len + 1){
        memcpy(&path[len-2], "sav", 4);
    }
    else if(str_endswith(path, ".gb") && max_p_lenght < len + 1){
        return 1;
    }
    else if(str_endswith(path, ".gbc")){
        memcpy(&path[len-3], "sav", 4);
    }

    //get the size of the sram for the current game, if it less than 0 the game doesn't have sram
    size_t savesize = 0;
    gb_get_save_size_s(&gb, &savesize);
    if(savesize > 0){
        //create the file to save the sram
        FILE *fptr = fopen(path, "wb");
        if(fptr == NULL){
            return 1;
        }

        //write the right amount of data to the file
        size_t wb = fwrite(ram, sizeof(u8), savesize, fptr);
        save_rtc(fptr, false);
        if(wb < savesize){
            fclose(fptr);
            remove(path);
            return 1;
        }

        int fc = fclose(fptr);
        if(fc < 0){
            remove(path);
            return 1;
        }
    }

    return 0;
}

//Load sram data from a file
u8 load_sram(char *path, u32 max_p_lenght){
    //check if the allocated string is big enough and if it is change the extension from the rom's one to .sav
    u32 len = strlen(path);
    if(str_endswith(path, ".gb") && max_p_lenght > len + 1){
        memcpy(&path[len-2], "sav", 4);
    }
    else if(str_endswith(path, ".gb") && max_p_lenght < len + 1){
        return 1;
    }
    else if(str_endswith(path, ".gbc")){
        memcpy(&path[len-3], "sav", 4);
    }

    //check if the file exists
    if(!access(path, F_OK)){
        //open the file
        FILE *fptr = fopen(path, "rb");
        if(fptr == NULL){
            return 1;
        }

        //get the size of the sram for the current game, if it less than 0 the game doesn't have sram
        size_t savesize = 0;
        gb_get_save_size_s(&gb, &savesize);
        //read the sram data to the ram buffer
        size_t rb = fread(ram, sizeof(u8), savesize, fptr);
        if(rb < savesize){
            fclose(fptr);
            return 1;
        }

        int fc = fclose(fptr);
        if(fc < 0){
            return 1;
        }
    }
    else{
        return 2;
    }
    return 0;
}

//init 3ds audio
s8 init_audio(){
    //Allocate the necessay buffer for the dsp then clean it
    audioBuffer = (audio_sample_t*)linearAlloc(AUDIO_SAMPLES_TOTAL*sizeof(audio_sample_t)*4);
    memset(audioBuffer, 0, AUDIO_SAMPLES_TOTAL*sizeof(audio_sample_t)*4);
    
    //init dsp service
    Result d_init = ndspInit();

    if(!R_SUCCEEDED(d_init)){
        return 1;
    }

    //set the output to stereo
	ndspSetOutputMode(NDSP_OUTPUT_STEREO);

	ndspChnSetInterp(0, NDSP_INTERP_LINEAR);
    //set sample rate and audio format
    ndspChnSetRate(0, AUDIO_SAMPLE_RATE);
	ndspChnSetFormat(0, NDSP_FORMAT_STEREO_PCM16);

    //set the mix data
    float mix[12];
	memset(mix, 0, sizeof(mix));
	mix[0] = 1.0;
	mix[1] = 1.0;
	ndspChnSetMix(0, mix);

    //clean the wave buffers then set the pointer to the data and the number of samples for each one
    memset(waveBuf,0,sizeof(waveBuf));
	for (int i = 0; i < 4; i++) {
        waveBuf[i].data_vaddr = audioBuffer + (i * AUDIO_SAMPLES_TOTAL);
        waveBuf[i].nsamples = AUDIO_SAMPLES;
    }

    return 0;
}

//fill the audio buffer with audio data from the apu emulator
void fill_audio(){
    //cycle all the wavebuffers
    for (int i = 0; i < 4; i++) {
        //check if the wavebuf was completely played
        if (waveBuf[i].status == NDSP_WBUF_DONE) {
            //fill the data buffer with data from the apu emulator
            minigb_apu_audio_callback(&ctx, waveBuf[i].data_pcm16);
            //tell the dsp to flush the cache and add the filled wavebuf to it's queue
            DSP_FlushDataCache(waveBuf[i].data_pcm16, AUDIO_SAMPLES_TOTAL * sizeof(audio_sample_t));
            ndspChnWaveBufAdd(0, &waveBuf[i]);
        }
    }
}

//Pass to the emulator the state of the buttons
void emu_read_buttons(u32 BPressed, u32 BHeld){

    gb.direct.joypad_bits.up = !(BPressed & KEY_DUP || BHeld & KEY_DUP || BPressed & KEY_CPAD_UP || BHeld & KEY_CPAD_UP);
    gb.direct.joypad_bits.down = !(BPressed & KEY_DDOWN || BHeld & KEY_DDOWN || BPressed & KEY_CPAD_DOWN || BHeld & KEY_CPAD_DOWN);
    gb.direct.joypad_bits.left = !(BPressed & KEY_DLEFT || BHeld & KEY_DLEFT || BPressed & KEY_CPAD_LEFT || BHeld & KEY_CPAD_LEFT);
    gb.direct.joypad_bits.right = !(BPressed & KEY_DRIGHT || BHeld & KEY_DRIGHT || BPressed & KEY_CPAD_RIGHT || BHeld & KEY_CPAD_RIGHT);
    gb.direct.joypad_bits.select = !(BPressed & KEY_SELECT || BHeld & KEY_SELECT);
    gb.direct.joypad_bits.start = !(BPressed & KEY_START || BHeld & KEY_START);
    gb.direct.joypad_bits.b = !(BPressed & KEY_B || BHeld & KEY_B);
    gb.direct.joypad_bits.a = !(BPressed & KEY_A || BHeld & KEY_A);

}

//spritesheet object to load icons.t3x
C2D_SpriteSheet icons;
C2D_Sprite settings_i;
C2D_Sprite play_pause;
C2D_Sprite exit_i;
C2D_Sprite screen_shot;
C2D_Sprite save_state_i;
C2D_Sprite load_state_i;

//Load and prepare all the bottom screen icons
void init_icons(){
    icons = C2D_SpriteSheetLoad("romfs:/gfx/icons.t3x");

    C2D_SpriteFromSheet(&settings_i, icons, 0);
    C2D_SpriteFromSheet(&play_pause, icons, 1);
    C2D_SpriteFromSheet(&exit_i, icons, 2);
    C2D_SpriteFromSheet(&screen_shot, icons, 3);
    C2D_SpriteFromSheet(&save_state_i, icons, 4);
    C2D_SpriteFromSheet(&load_state_i, icons, 5);

    C2D_SpriteSetCenter(&settings_i, 0.0f, 0.0f);
    C2D_SpriteSetPos(&settings_i, 278.0f, 198.0f);
    C2D_SpriteSetCenter(&play_pause, 0.0f, 0.0f);
    C2D_SpriteSetPos(&play_pause, 117.0f, 70.0f);
    C2D_SpriteSetCenter(&exit_i, 0.0f, 0.0f);
    C2D_SpriteSetPos(&exit_i, 117.0f, 123.0f);
    C2D_SpriteSetCenter(&screen_shot, 0.0f, 0.0f);
    C2D_SpriteSetPos(&screen_shot, 10.0f, 198.0f);
    C2D_SpriteSetCenter(&save_state_i, 0.0f, 0.0f);
    C2D_SpriteSetPos(&save_state_i, 10.0f, 10.0f);
    C2D_SpriteSetCenter(&load_state_i, 0.0f, 0.0f);
    C2D_SpriteSetPos(&load_state_i, 278.0f, 10.0f);
}

//set the subtexture values for full screen "menu" mode
void set_menu_sub(){
    subtex.width = 400;
    subtex.height = 240;
    subtex.left = 0.0f;
    subtex.top = 1.0f;
    subtex.right = (400.0f - 0.1f) / 512.0f;
    subtex.bottom = 1.0f - ((240.0f - 0.1f) / 256.0f);
}
//set the subtexture values for 160x144 rendering
void set_game_sub(){
    subtex.width = 160;
    subtex.height = 144;
    subtex.left = 0.0f;
    subtex.top = 1.0f;
    subtex.right = (160.0f - 0.1f) / 256.0f;
    subtex.bottom = 1.0f - ((144.0f - 0.1f) / 256.0f);
}

//do all the needed work to return to game (change the rendering size of the texture, set the subtexture and scaling values)
void return_to_game(){
    C3D_TexDelete(&gb_tex);
    C3D_TexInitVRAM(&gb_tex, 256, 256, GPU_RGB565);
    C3D_TexSetFilter(&gb_tex, GPU_NEAREST, GPU_NEAREST);
    set_game_sub();
    gb_img.tex = &gb_tex;
    gb_img.subtex = &subtex;
    //set the scaling values based on the current settings
    if(settings.scale == 0){
        scalex = 1.0f;
        scaley = 1.0f;
        startx = 120.0f;
        starty = 48.0f;
    }
    if(settings.scale == 1){
        scalex = 266.0f / 160.0f;
        scaley = 240.0f / 144.0f;
        startx = 67.0f;
        starty = 0.0f;
    }
    if(settings.scale == 2){
        scalex = 2.0f;
        scaley = 240.0f / 144.0f;
        startx = 40.0f;
        starty = 0.0f;
    }
}

//Init the emulator, called when a rom is selected
void init_emul(bool audio_enabled){
    enum gb_init_error_e ret;

    //prepare rendering
    return_to_game();

    //init the emulator context
    ret = gb_init(&gb, &gb_rom_read, &gb_rom_read_16bit, &gb_rom_read_32bit, &gb_cart_ram_read,
		      &gb_cart_ram_write, &gb_error, &gb_priv);


    //tell the emulator wich function to use to draw pixels
	gb_init_lcd(&gb, &lcd_draw_line);

    //Pre fill dsp buffers with audio samples
    if(audio_enabled){
        for (int i = 0; i < 4; i++) {
            minigb_apu_audio_callback(&ctx, waveBuf[i].data_pcm16);
            DSP_FlushDataCache(waveBuf[i].data_pcm16, AUDIO_SAMPLES_TOTAL * sizeof(audio_sample_t));
            ndspChnWaveBufAdd(0, &waveBuf[i]);
        }
    }

    //load the right bootrom if enabled
    if(settings.bios == 1){
        //realloc with temporary pointer to prevent memory leak
        u8 *t_bootrom = (u8*)realloc(bootrom, 256);
        if(t_bootrom != NULL){
            bootrom = t_bootrom;
            u8 lb_r = load_bootrom(bootrom, 1);
            if(lb_r == 0){
                gb_set_bootrom(&gb, &gb_bootrom_read);
                gb_reset(&gb);
                gb.cgb.cgbMode = false;
                bios_loaded = true;
            }
            //show error on br load failure
            else{
                bios_loaded = false;
                create_message(&message, "BIOS loading error", 2000, 0, 10);
            }
        }
    }
    else if(settings.bios == 2){
        //realloc with temporary pointer to prevent memory leak
        u8 *t_bootrom = (u8*)realloc(bootrom, 2304);
        if(t_bootrom != NULL){
            bootrom = t_bootrom;
            u8 lb_r = load_bootrom(bootrom, 2);
            if(lb_r == 0){
                gb_set_bootrom(&gb, &gb_bootrom_read);
                gb_reset(&gb);
                gb.cgb.cgbMode = true;
                bios_loaded = true;
            }
            //show error on br load failure
            else{
                bios_loaded = false;
                create_message(&message, "BIOS loading error", 2000, 0, 10);
            }
        }
    }

    //set the palette for dmg games
    set_dmg_palette(settings.dmg_palette, gb_colour_hash(&gb), rom, &palette[0][0]);
}

//apply settings from file
void apply_settings(bool menu, char *base_path, u16 base_path_lenght){
    //read the settings from the file to a settings struct, if not existent create it with default vaulues
    if(read_settings(&settings) == 2){
        write_settings(&settings);
    }
    //if the base path string red from settings isn't default and is at least 6 characters copy the path to base_path and add a trailing "/" if missing
    if(strcmp(settings.base_path, "default") && strlen(settings.base_path) > 5){
        strcpy(base_path, settings.base_path);
        if(!str_endswith(base_path, "/") && strlen(base_path)+1 < base_path_lenght){
            memcpy(&base_path[strlen(base_path)], "/", 2);
        }
    }

    //if the other path settings are not game and start with sdmc:/ create the directories if missing, add a trailing "/" to state_path if needed
    if(strcmp(settings.screenshot_path, "game") && str_startswith(settings.screenshot_path, "sdmc:/")){
        mkdir_rcv(settings.screenshot_path, 0777);
    }
    if(strcmp(settings.save_path, "game") && str_startswith(settings.save_path, "sdmc:/")){
        mkdir_rcv(settings.save_path, 0777);
    }
    if(strcmp(settings.state_path, "game") && str_startswith(settings.state_path, "sdmc:/")){
        mkdir_rcv(settings.state_path, 0777);
        if(!str_endswith(settings.state_path, "/") && strlen(settings.state_path) + 1 < sizeof(settings.state_path)){
            memcpy(&settings.state_path[strlen(settings.state_path)], "/", 2);
        }
    }

    //create base path if not existing
    mkdir_rcv(base_path, 0777);
    count = list_dircont(base_path, &offsets, &entries) / 4;

    if(!menu){
    //set the correct scale values only if we are in game
        if(settings.scale == 0){
            scalex = 1.0f;
            scaley = 1.0f;
            startx = 120.0f;
            starty = 48.0f;
        }
        if(settings.scale == 1){
            scalex = 266.0f / 160.0f;
            scaley = 240.0f / 144.0f;
            startx = 67.0f;
            starty = 0.0f;
        }
        if(settings.scale == 2){
            scalex = 2.0f;
            scaley = 240.0f / 144.0f;
            startx = 40.0f;
            starty = 0.0f;
        }
    }
}

//prepare rendering for menus and clear sram, emulator and apu contexts
void return_to_menu(){
    C3D_TexDelete(&gb_tex);
    C3D_TexInitVRAM(&gb_tex, 512, 256, GPU_RGB565);
    C3D_TexSetFilter(&gb_tex, GPU_NEAREST, GPU_NEAREST);
    set_menu_sub();
    gb_img.tex = &gb_tex;
    gb_img.subtex = &subtex;
    scalex = 1.0f;
    scaley = 1.0f;
    startx = 0.0f;
    starty = 0.0f;

    gb_reset(&gb);
    memset(&ctx, 0, sizeof(struct minigb_apu_ctx));
    minigb_apu_audio_init(&ctx);

    //clear the screen
    memset(gb_fb, 0, 512 * 256 * sizeof(u16));
    memset(ram, 0, sizeof(ram));

    //reset bios status
    bios_loaded = false;
}


void start_rom(game_entry_t *game){
    struct stat st;

    //clear the screen
    memset(gb_fb, 0, 512 * 256 * sizeof(u16));

    //construct the full path of the rom file
    snprintf(full_path, 262, "%s%s", game->dir, game->name);
    //get the rom file's size
    stat(full_path, &st);
    //allocate the necessay memory to store the rom
    rom = (u8*)malloc(st.st_size);

    if(rom != NULL && st.st_size > 0){
        //load the ROM in ram
        FILE *fptr = fopen(full_path, "rb");
        fread(rom, sizeof(u8), st.st_size, fptr);
        fclose(fptr);
        
        //start the emulator
        init_emul(audio_enabled);

        write_recent(full_path);

        //try to load the save file
        //if the save path setting is 'game' or empty construct a game based one
        if(!strcmp(settings.save_path, "game") || strlen(settings.save_path) == 0){
            snprintf(full_path, 262, "%ssaves/%s", game->dir, game->name);
            snprintf(save_dir, 256, "%ssaves/", game->dir);
            if(!dir_exists(save_dir)){
                mkdir(save_dir, 0777);
            }
        }
        //else use the path stored in the settings
        else{
            if(!str_endswith(settings.save_path, "/")){
                snprintf(full_path, 262, "%s/%s", settings.save_path, game->name);
            }
            else{
                snprintf(full_path, 262, "%s%s", settings.save_path, game->name);
            }
        }

        //load the sram and, if needed, rtc data from the SD
        u8 l_suc = load_sram(full_path, sizeof(full_path));

        //if the save is loaded successfully try to load rtc data
        if(l_suc == 0){
            u8 rtc_s = set_rtc(full_path);
            //if rtc data can't be loaded show an error on screen
            if(rtc_s == 1){
                create_message(&message, "Error setting RTC", 2000, 0, 10);
            }
        }

        //if the save couldn't be loaded show an error on screen
        if(l_suc == 1){
            create_message(&message, "Load Unsuccessful", 2000, 0, 10);
        }

        //stop menu rendering and logic
        menu = false;
    }
}

int main(int argc, char **argv){
    // Init libs
    romfsInit();
	gfxInitDefault();
	C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();
    minigb_apu_audio_init(&ctx);

    //Create the CtrBoy directory, automatically checks if it already exists
    mkdir_rcv(base_path, 0777);

    //read and apply the settings
    apply_settings(menu, base_path, sizeof(base_path));

    audio_enabled = !init_audio();

    //list the contents of the base directory and save the number of elements
    count = list_dircont(base_path, &offsets, &entries) / 4;

	// Create screens
    C3D_RenderTarget* top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
	C3D_RenderTarget* bottom = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);

    //allocate contiguous memory for the framebuffer
    gb_fb = (u16*)linearAlloc(512 * 256 * sizeof(u16));
    //clear the framebuffer
    memset(gb_fb, 0, 512 * 256 * sizeof(u16));

    //init the citro3d texture needed to draw on top screen
    C3D_TexInitVRAM(&gb_tex, 512, 256, GPU_RGB565);
    C3D_TexSetFilter(&gb_tex, GPU_NEAREST, GPU_NEAREST);

    set_menu_sub();
    //bind textures to the citro2d image used to draw the frame
    gb_img.tex = &gb_tex;
    gb_img.subtex = &subtex;

    
    init_icons();

    while(aptMainLoop()){
        //run a full gb/gbc frame
        if(!menu && !paused && !savestate_menu && !settings_menu){
            gb_run_frame_dualfetch(&gb);
        }

        //read input data to pass it to games/menus
        hidScanInput();
        u32 kDown = hidKeysDown();
        if (kDown & KEY_X) break;
        u32 kHeld = hidKeysHeld();

        /*-------ROM SELECTION MENU-------*/
        
        //if the currently selected file or directory has a name longer than 48 characters make it scroll so it can be read entirely
        if(menu && strlen(&entries[offsets[sel]]) > 48 && osGetTime() > scrolling_time + 400){
            //if the last letter of the string is shown on screen restart the scrolling from the first letter
            if(strlen(&entries[offsets[sel]]) - scrolling_string_off == 48){
                scrolling_string_off = 0;
            }
            //advance by one letter
            else{
                scrolling_string_off++;
            }
            scrolling_time = osGetTime();
        }


        if(menu && !settings_menu && !recent_menu){
            //clear the screen
            memset(gb_fb, 0, 512*256*2);
            //print the current directory on the top part of the screen
            format_text_to_buf(base_path, 10, 5, 0xFFFF, 0x0000, gb_fb, 390, 512);
            //if the directory contains less than 22 elements print them all
            if(count<22){
                for(u8 i=0; i<count; i++){
                    //if the entry being printed now is the selected one print it red
                    if(sel == i){
                        format_text_to_buf(&entries[offsets[i]]+scrolling_string_off, 10, 22+(i*9), 0xE0E0, 0x0000, gb_fb, 390, 512);
                    }
                    else{
                        format_text_to_buf(&entries[offsets[i]], 10, 22+(i*9), 0xFFFF, 0x0000, gb_fb, 390, 512);
                    }
                }
            }
            //if the directory contains 22 or more elements print only the 22 elements that should be displayed right now
            else{
                for(u8 i=0; i<22; i++){
                    //if the entry being printed now is the selected one print it red
                    if(sel == i + entry_offset){
                        format_text_to_buf(&entries[offsets[i+entry_offset]]+scrolling_string_off, 10, 22+(i*9), 0xE0E0, 0x0000, gb_fb, 390, 512);
                    }
                    else{
                        format_text_to_buf(&entries[offsets[i+entry_offset]], 10, 22+(i*9), 0xFFFF, 0x0000, gb_fb, 390, 512);
                    }
                }
            }
            if(kDown & KEY_A){
                //if the a button is pressed reset the scrolling index and clean the screen
                scrolling_string_off = 0;
                //if the entry is a rom
                if((&entries[offsets[sel]])[0] == 'R'){
                    //fill the game struct
                    snprintf(game.name, sizeof(game.name), "%s", &entries[offsets[sel]+2]);
                    snprintf(game.dir, sizeof(game.dir), "%s", base_path);
                    //start the rom
                    start_rom(&game);
                }
                //if the entry is a directory
                else if((&entries[offsets[sel]])[0] == 'D'){
                    snprintf(full_path, 262, "%s%s", base_path, &entries[offsets[sel]+2]);
                    //update the base path
                    snprintf(base_path, 262, "%s/", full_path);
                    //list the contents of this directory 
                    count = list_dircont(full_path, &offsets, &entries) / 4;
                    //reset the selected entry and the entry offset
                    sel = 0;
                    entry_offset = 0;
                    //reset the scrolling offset
                    scrolling_string_off = 0;
                }
            }
            //if B is pressed try to go back to the parent directory
            if(kDown & KEY_B){
                //reset scrolling and entry offsets
                scrolling_string_off = 0;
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
                    count = list_dircont(base_path, &offsets, &entries) / 4;
                    sel = 0;
                    //clear the screen
                    memset(gb_fb, 0, 512 * 256 * sizeof(u16));
                }
            }
            //if down is pressed and the currently selected entry isn't the last one go down
            if((kHeld & KEY_DDOWN || kHeld & KEY_CPAD_DOWN) && osGetTime() > dp_time + 200 && sel < count-1){
                dp_time = osGetTime();
                //increment the selected entry
                sel++;
                //reset the scrolling
                scrolling_string_off = 0;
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
                //reset the scrolling
                scrolling_string_off = 0;
                //if the current entry is the first shown but not the first of all, decrement the entry offset
                if(sel < entry_offset){
                    entry_offset--;
                }
            }
        }
        /*-------ROM SELECTION MENU END-------*/
        
        //pass button data to the emulator
        if(!menu && !paused && !savestate_menu && !settings_menu){
            emu_read_buttons(kDown, kHeld);
        }

        //fill the dsp audio buffers with audio from the emulator
        if(audio_enabled && !menu && !paused && !savestate_menu && !settings_menu){
            fill_audio();
        }

        /*-------PAUSE AND EXIT-------*/
        //if we are in game and the play pause button gets pressed pause emulation, clear the screen and print pause on it
        //if the emulation was already paused resume
        if(sprite_touched(&play_pause) && !menu && !settings_menu && !savestate_menu && (osGetTime() > p_time + 500)){
            p_time = osGetTime();
            paused = !paused;
            memset(gb_fb, 0, 256*256*sizeof(u16));
            format_text_to_buf("PAUSE", 60, 68, 0xFFFF, 0x0000, gb_fb, 160, 256);
        }

        //if the exit button is pressed and the emulator is started
        if(sprite_touched(&exit_i) && !menu && !settings_menu){
            //clear local variables
            paused = false;
            savestate_menu = false;
            load = false;
            save = false;
            //make all messages disappear
            message.message_time = 0;

            //if the save path setting is 'game' or empty construct a game based one
            if(!strcmp(settings.save_path, "game") || strlen(settings.save_path) == 0){
                snprintf(full_path, 262, "%ssaves/%s", base_path, &entries[offsets[sel]+2]);
                snprintf(save_dir, 256, "%ssaves/", base_path);
                if(!dir_exists(save_dir)){
                    mkdir(save_dir, 0777);
                }
            }
            //else use the path stored in the settings
            else{
                if(!str_endswith(settings.save_path, "/")){
                    snprintf(full_path, 262, "%s/%s", settings.save_path, &entries[offsets[sel]+2]);
                }
                else{
                    snprintf(full_path, 262, "%s%s", settings.save_path, &entries[offsets[sel]+2]);
                }
            }
            //save the sram and, if needed, rtc data to the SD
            u8 s_suc = save_sram(full_path, sizeof(full_path));

            //prepare rendering for full screen and clear emulator contexts and buffers
            return_to_menu();
            //start menu rendering
            menu = true;
        }

        /*-------SECONDARY MENUS LOGIC IN menus.c-------*/

        //when Y is pressed in the main menu start the recently played menu
        if(menu && !settings_menu && (kHeld & KEY_Y)){
            //start the recently played menu
            recent_menu_init(&gb_tex, &scalex, &scaley, &startx, &starty, &gb_img, &subtex);
            recent_menu = true;
        }
        if(recent_menu){
            game_entry_t *rec_sel = recent_menu_loop(kHeld, gb_fb, &game);
            //if a rom was selected start it and close the menu
            if(rec_sel != NULL){
                start_rom(&game);
                recent_menu = false;
            }
            //if B was pressed close the menu
            if(kHeld & KEY_B){
                recent_menu = false;
            }
        }

        //if the settings icon gets pressed start the settings menu and clear the screen
        if(sprite_touched(&settings_i) && !recent_menu){
            settings_menu_init(&gb_tex, &scalex, &scaley, &startx, &starty, &gb_img, &subtex);
            memset(gb_fb, 0, sizeof(gb_fb));
            settings_menu = true;
        }

        //while the settings menu is active
        if(settings_menu){
            //execute the menu's logic
            settings_menu_loop(kHeld, gb_fb, &settings, menu);
            if(kDown & KEY_B){
                if(!menu){
                    //if the B button gets pressed while in game, save and apply all settings, then return to game
                    write_settings(&settings);
                    apply_settings(menu, base_path, sizeof(base_path));
                    //set the DMG games palette in case it gets modified
                    set_dmg_palette(settings.dmg_palette, gb_colour_hash(&gb), rom, &palette[0][0]);

                    return_to_game();

                    settings_menu = false;
                }
                else if(menu){
                    //if the B button gets pressed while we aren't in game write and apply settings then clear the screen
                    write_settings(&settings);
                    apply_settings(menu, base_path, sizeof(base_path));

                    memset(gb_fb, 0, 512*256*2);
                    settings_menu = false;
                }
                sel = 0;
            }
        }

        //if one of the save state icons gets pressed
        if(!savestate_menu && !menu && !settings_menu && (sprite_touched(&save_state_i) || sprite_touched(&load_state_i))){
            //if it is save state enable saving logic
            if(sprite_touched(&save_state_i)){
                save = true;
            }
            //if it is load state enable loading logic
            else if(sprite_touched(&load_state_i)){
                load = true;
            }
            //pass the correct state path based on the settings
            if(strlen(settings.state_path) > 0 && strcmp(settings.state_path, "game")){
                save_state_menu_init(base_path, settings.state_path, &entries[offsets[sel]+2], &gb_tex, &scalex, &scaley, &startx, &starty, &gb_img, &subtex);
            }
            else{
                save_state_menu_init(base_path, NULL, &entries[offsets[sel]+2], &gb_tex, &scalex, &scaley, &startx, &starty, &gb_img, &subtex);
            }
            //enable sate menu rendering and logic
            savestate_menu = true;
        }

        if(savestate_menu){
            char *savestate_path = save_state_menu_loop(kHeld, gb_fb, &message);
            if(kDown & KEY_B){
                return_to_game();
                savestate_menu = false;
                save = false;
                load = false;
            }
            if(savestate_path != NULL && save){
                u8 ss_r; 
                if(bios_loaded){
                    ss_r = save_state(savestate_path, (u8*)&gb, (u8*)&ctx, ram, settings.bios);
                }
                else{
                    ss_r = save_state(savestate_path, (u8*)&gb, (u8*)&ctx, ram, 0);
                }
                //Re-open the state that was just saved to append RTC data to it
                if(ss_r == 0){
                    create_message(&message, "State saved", 2000, 160, 200);
                    
                    FILE *st_fptr = fopen(savestate_path, "ab");
                    if(st_fptr != NULL){
                        save_rtc(st_fptr, true);
                        fclose(st_fptr);
                    }
                    //Update the save state menu to show the newly created state
                    if(strlen(settings.state_path) > 0 && strcmp(settings.state_path, "game")){
                        save_state_menu_init(base_path, settings.state_path, &entries[offsets[sel]+2], &gb_tex, &scalex, &scaley, &startx, &starty, &gb_img, &subtex);
                    }
                    else{
                        save_state_menu_init(base_path, NULL, &entries[offsets[sel]+2], &gb_tex, &scalex, &scaley, &startx, &starty, &gb_img, &subtex);
                    }
                }
                //show save error
                else{
                    create_message(&message, "Save state NOT saved", 2000, 0, 10);
                }
            }
            else if(savestate_path != NULL && load){
                u8 ls_r;
                //if a bios is correctly loaded, load the state with it in mind
                if(bios_loaded){
                    ls_r = load_state(savestate_path, (u8*)&gb, (u8*)&ctx, ram, settings.bios);
                }
                //else ignore the bios setting
                else{
                    ls_r = load_state(savestate_path, (u8*)&gb, (u8*)&ctx, ram, 0);
                }
                if(ls_r == 0){
                    //Load RTC data from the last 48 bytes of the state
                    set_rtc(savestate_path);
                    //set all the emulator's callbacks to avoid pointer mismatchs and crashes
                    gb.gb_rom_read = &gb_rom_read;
                    gb.gb_rom_read_16bit = &gb_rom_read_16bit;
                    gb.gb_rom_read_32bit = &gb_rom_read_32bit;
                    gb.gb_cart_ram_read = &gb_cart_ram_read;
                    gb.gb_cart_ram_write = &gb_cart_ram_write;
                    gb_init_lcd(&gb, &lcd_draw_line);
                    if(bios_loaded){
                        gb_set_bootrom(&gb, &gb_bootrom_read);
                    }
                    return_to_game();
                    //disable all the save state logic
                    savestate_menu = false;
                    save = false;
                    load = false;
                }
                if(ls_r == 3){
                    //display state loading error
                    create_message(&message, "Loading Error! Wrong BIOS type", 3000, 80, 200);
                }

                //show a generic load error
                if(ls_r == 1){
                    create_message(&message, "Save state NOT loaded", 2000, 0, 10);
                }
            }
        }
        /*-------SECONDARY MENUS END-------*/

        /*-------SCREENSHOTS-------*/
        if(sprite_touched(&screen_shot) && !menu && !savestate_menu && !pause && (osGetTime() > p_time + 1000)){
            p_time = osGetTime();

            char screenshot_path[262];
            time_t sc_timestamp = time(NULL);
            struct tm *time = localtime(&sc_timestamp);

            if(!strcmp(settings.screenshot_path, "game") || strlen(settings.screenshot_path) == 0){
                snprintf(screenshot_path, 262, "%sscreenshot/", base_path);

                if(!dir_exists(screenshot_path)){
                    mkdir_rcv(screenshot_path, 0777);
                }

                snprintf(screenshot_path, 262, "%sscreenshot/%d-%d-%02d %02d%02d%02d.png", base_path, time->tm_year + 1900, 
                time->tm_mon + 1, time->tm_mday, time->tm_hour, time->tm_min, time->tm_sec);
            }
            else{
                //check if the path from the settings has already a trailing / and fill the screenshot path with the needed characters and filename
                if(!str_endswith(settings.screenshot_path, "/")){
                    snprintf(screenshot_path, 262, "%s/%d-%d-%02d %d%02d%02d.png", settings.screenshot_path, time->tm_year + 1900, 
                        time->tm_mon + 1, time->tm_mday, time->tm_hour, time->tm_min, time->tm_sec);
                }
                else{
                    snprintf(screenshot_path, 262, "%s%d-%d-%02d %d%02d%02d.png", settings.screenshot_path, time->tm_year + 1900, 
                        time->tm_mon + 1, time->tm_mday, time->tm_hour, time->tm_min, time->tm_sec);
                }
            }


            if(save_png(screenshot_path, gb_fb, 160, 144, 256) == 0){
                create_message(&message, "Screenshot taken", 2000, 0, 10);
            }
            else{
                create_message(&message, "Screenshot error", 2000, 0, 10);
            }
        }
        /*-------SCREENSHOTS END-------*/

        //show messages right before rendering
        if(message_on_screen(&message)){
            if(settings_menu || savestate_menu || menu){
                format_text_to_buf(message.message_string, message.draw_x, message.draw_y, 0xE0E0, 0x0000, gb_fb, 400, 512);
            }
            else{
                format_text_to_buf(message.message_string, message.draw_x, message.draw_y, 0xE0E0, 0x0000, gb_fb, 160, 256);
            }
        }

        /*-------RENDERING-------*/
        //flush cpu cache and send emulator frame data to the gpu to render
        if(menu || savestate_menu || settings_menu){
            GSPGPU_FlushDataCache(gb_fb, 512 * 240 * sizeof(u16));
            C3D_SyncDisplayTransfer(
                (u32*)gb_fb, GX_BUFFER_DIM(512, 240),
                (u32*)gb_tex.data, GX_BUFFER_DIM(512, 240),
                GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(1) |
                GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGB565) |
                GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB565) |
                GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO)
            );
        }
        else{
            GSPGPU_FlushDataCache(gb_fb, 256 * 144 * sizeof(u16));
            C3D_SyncDisplayTransfer(
                (u32*)gb_fb, GX_BUFFER_DIM(256, 144),
                (u32*)gb_tex.data, GX_BUFFER_DIM(256, 144),
                GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(1) |
                GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGB565) |
                GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB565) |
                GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO)
            );
        }

        //wait for v-sync then start frame
        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

        //clear top screen with full black
        C2D_TargetClear(top, C2D_Color32f(0.15f, 0.15f, 0.15f, 1.0f));
        //draw frame data from vram to screen
        C2D_SceneBegin(top);
        C2D_DrawImageAt(gb_img, startx, starty, 0.5f, NULL, scalex, scaley);
        
        //clear bottom screen then draw all the buttons
        C2D_TargetClear(bottom, C2D_Color32f(0.15f, 0.15f, 0.15f, 1.0f));
        C2D_SceneBegin(bottom);

        //draw all the icons and buttons on the bottom screen
        C2D_DrawSprite(&settings_i);
        C2D_DrawSprite(&play_pause);
        C2D_DrawSprite(&exit_i);
        C2D_DrawSprite(&screen_shot);
        C2D_DrawSprite(&save_state_i);
        C2D_DrawSprite(&load_state_i);

        //end the current frame
        C3D_FrameEnd(0);
        /*-------RENDERING END-------*/
    }

    //if the emulator gets closed while in game save the sram to the SD
    if(!menu && !settings_menu){
        //if the save path setting is 'game' or empty construct a game based one
        if(!strcmp(settings.save_path, "game") || strlen(settings.save_path) == 0){
            snprintf(full_path, 262, "%ssaves/%s", base_path, &entries[offsets[sel]+2]);
            snprintf(save_dir, 256, "%ssaves/", base_path);
            if(!dir_exists(save_dir)){
                mkdir(save_dir, 0777);
            }
        }
        //else use the path stored in the settings
        else{
            if(!str_endswith(settings.save_path, "/")){
                snprintf(full_path, 262, "%s/%s", settings.save_path, &entries[offsets[sel]+2]);
            }
            else{
                snprintf(full_path, 262, "%s%s", settings.save_path, &entries[offsets[sel]+2]);
            }
        }
        //save the sram and, if needed, rtc data to the SD
        u8 s_suc = save_sram(full_path, sizeof(full_path));
    }

    free(entries);
    free(offsets);
    free(bootrom);
    free(rom);
    //free all allocated buffers and services
    C2D_SpriteSheetFree(icons);
    C3D_TexDelete(&gb_tex);
    linearFree(gb_fb);
    linearFree(audioBuffer);
    ndspExit();
    C2D_Fini();
    C3D_Fini();
    gfxExit();
    romfsExit();

    //return 0 for proper handling by the console
    return 0;
}