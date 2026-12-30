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

#include "cheevos.h"
#include "http.h"
#include "queue.h"
#include "keyboard.h"
#include "str_util.h"
#include "dir_utils.h"
#include <png.h>

rc_client_t* g_client = NULL;
//server callback data struct
typedef struct{
    rc_client_server_callback_t cb;
    void *cb_data;
}rcheevos_cbdata;

//full server response
typedef struct{
    rc_api_server_response_t server_response;
    rcheevos_cbdata cb_data;
}server_result;

//struct containing all the data for an icon
typedef struct{
    float x, y, scalex, scaley;
    uint32_t cheevo_id;
    C2D_Image image;
    C3D_Tex texture;
    Tex3DS_SubTexture subtex;
    u8 *buf;
}badge_t;

//progress indicator
typedef struct{
    C2D_TextBuf t_buf;
    C2D_Text t;
    badge_t badge;
}progress_indicator_t;

//leaderboard tracker
typedef struct{
    float x, y, width, height;
    C2D_TextBuf t_buf;
    C2D_Text text;
    uint32_t id;
}leaderboard_tracker_t;

//queue where the server responses are pushed
queue_t return_queue;

//message text, text buf and timer
C2D_TextBuf text_buf;
C2D_Text text;
u64 m_time;

//vars for badge message downloading
volatile bool show_badge = false;
badge_t badge;

//badge lightlock
LightLock ll;

//user data passed to the download cb contains the path in which the image shoud be saved, the achievement id for the badge and the widget type
//(1 message, 2 progress, 3 challenge, 4 achievement menu entry)
typedef struct{
    uint32_t cheevo_id;
    uint8_t widget;
    char *path;
}badge_userdata;

//progress indicator
progress_indicator_t progress_i;
volatile bool show_progress = false;

//number of active challenges
uint8_t challenges_n = 0;
//buffer cotaining all the active challenges
badge_t *challenges = NULL;

//number of active trackers
uint8_t num_trackers = 0;
//buffer containing all the active trackers
leaderboard_tracker_t *trackers = NULL;

//struct containing all the achivement data for a single entry in the achievement list
typedef struct{
    float x, y;
    char *bagde_url;
    bool b_loaded;
    bool is_bucket;
    uint8_t un_state;
    C2D_TextBuf text_b;
    C2D_Text title_text, desc_text, un_state_text;
    badge_t badge;
}achievement_menu_entry_t;

//buffer containing all the game's achievements
achievement_menu_entry_t *menu_entries = NULL;
//number of achievements to be displayed in the menu
uint32_t entries_num = 0;

//Init a badge_t struct
void create_badge(badge_t *badge, float x, float y, float scalex, float scaley, float width, float height){
    //lock to prevent any race condition with the http thread
    LightLock_Lock(&ll);
    //allocate the buffer to store the badge
    badge->buf = linearAlloc(128*128*3);
    //init the citro3d texture
    C3D_TexInitVRAM(&badge->texture, 128, 128, GPU_RGB8);
    //clean any garbage in the newly allocated buffer
    memset(badge->buf, 0, 128*128*3);
    //set the subtexture and image parameters
    badge->subtex.width = width;
    badge->subtex.height = height;
    badge->subtex.left = 0.0f;
    badge->subtex.top = 1.0f;
    badge->subtex.right = (width - 0.1f) / 128.0f;
    badge->subtex.bottom = 1.0f - ((height - 0.1f) / 128.0f);
    badge->image.subtex = &badge->subtex;
    badge->image.tex = &badge->texture;

    //set x and y position and scaling
    badge->x = x;
    badge->y = y;
    badge->scalex = scalex;
    badge->scaley = scaley;
    //release the lock
    LightLock_Unlock(&ll);
}

//Load a PNG image in a buffer
void load_img_in_buffer(char *path, u8 *buf){
    //create the libpng structures
    png_structp png_ptr;
    png_infop info_ptr;
    //open the image
    FILE *fptr = fopen(path, "rb");
    if (fptr == NULL){
        return;
    }

    //init the libpng read struct
    png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);

    //handle read struct creation failure
    if(png_ptr == NULL){
        fclose(fptr);
        return;
    }

    //init the info struct
    info_ptr = png_create_info_struct(png_ptr);
    //handle failure
    if (info_ptr == NULL){
        fclose(fptr);
        png_destroy_read_struct(&png_ptr, NULL, NULL);
        return;
    }

    //set the error handler
    if (setjmp(png_jmpbuf(png_ptr))){
        //free all of the memory associated with the png_ptr and info_ptr
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        fclose(fptr);
        return;
    }

    //initialize io from file
    png_init_io(png_ptr, fptr);

    //read image's info
    png_read_info(png_ptr, info_ptr);

    //get width, height, bit depth and color type
    png_uint_32 w = png_get_image_width(png_ptr, info_ptr);
    png_uint_32 h = png_get_image_height(png_ptr, info_ptr);
    png_byte bd = png_get_bit_depth(png_ptr, info_ptr);
    png_byte ct = png_get_color_type(png_ptr, info_ptr);

    if(bd != 8 || w > 128 || h > 128){
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        fclose(fptr);
        return;
    }

    //handle interlaced images
    if(png_get_interlace_type(png_ptr, info_ptr) != PNG_INTERLACE_NONE){
        png_set_interlace_handling(png_ptr);
    }
    //handle palette indexed images
    if(ct == PNG_COLOR_TYPE_PALETTE){
        png_set_palette_to_rgb(png_ptr);
    }
    //handle gray scale images
    if(ct == PNG_COLOR_TYPE_GRAY || ct == PNG_COLOR_TYPE_GRAY_ALPHA){
        png_set_gray_to_rgb(png_ptr);
    }

    //convert transparency to alpha
    if(png_get_valid(png_ptr, info_ptr, PNG_INFO_tRNS)){
        png_set_tRNS_to_alpha(png_ptr);
    }
    //strip alpha to obtain a plain RGB image
    png_set_strip_alpha(png_ptr);

    //tell libpng to load the image in BGR format
    png_set_bgr(png_ptr);

    //update the info struct
    png_read_update_info(png_ptr, info_ptr);

    //create and set the row pointers
    png_bytep row_pointers[h];
    for (int y = 0; y < h; y++) {
        row_pointers[y] = &buf[y*128*3];
    }

    //read the image and load it into the buffer
    png_read_image(png_ptr, row_pointers);

    //end the reading
    png_read_end(png_ptr, NULL);

    //destroy the read and info structs
    png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
    //close the file
    fclose(fptr);
}

//badge dowloading callback
void save_img(long http_code, const char *data, size_t size, const char *error, void *usr_data){
    badge_userdata *usr = (badge_userdata*)usr_data;
    //if the download was successful
    if(http_code == 200){
        //open a file and write the downloaded image to it
        FILE *fptr = fopen(usr->path, "wb");
        if(fptr == NULL){
            free(usr->path);
            return;
        }
        fwrite(data, sizeof(char), size, fptr);
        fclose(fptr);
        LightLock_Lock(&ll);
        //compare the id saved in the user data with the widgets, if the id is found load the image in the correct buffer
        if(usr->widget == 1){
            if(badge.buf != NULL){
                load_img_in_buffer(usr->path, badge.buf);
            }
        }
        else if(usr->widget == 2){
            if(progress_i.badge.cheevo_id == usr->cheevo_id){
                load_img_in_buffer(usr->path, progress_i.badge.buf);
            }
        }
        else if(usr->widget == 3){
            for(uint8_t i = 0; i<challenges_n; i++){
                if(challenges[i].cheevo_id == usr->cheevo_id){
                    load_img_in_buffer(usr->path, challenges[i].buf);
                    break;
                }
            }
        }
        else if(usr->widget == 4){
            for(uint32_t i = 0; i < entries_num; i++){
                if(menu_entries[i].badge.cheevo_id == usr->cheevo_id){
                    if(menu_entries[i].badge.buf != NULL){
                        load_img_in_buffer(usr->path, menu_entries[i].badge.buf);
                    }
                    break;
                }
            }
        }
        LightLock_Unlock(&ll);
    }
    //free the buffer containing the path
    free(usr->path);
}
//download a badge and load it to a buffer
void download_badge(char *url, char *path, uint32_t cheevo_id, uint8_t widget_tp){
    //copy the string in a dynamic heap buffer
    char *path_d = strdup(path);
    //allocate a buffer to hold the user data
    badge_userdata *usr_data = malloc(sizeof(badge_userdata));
    //pack the download arguments in the user data buffer
    usr_data->cheevo_id = cheevo_id;
    usr_data->path = path_d;
    usr_data->widget = widget_tp;
    //send the http request
    send_http_request(url, NULL, usr_data, &save_img);
}

//callback called when a game is loaded
static void load_game_callback(int result, const char* error_message, rc_client_t* client, void* userdata){
    char load_s[1000];
    //report loading error
    if(result != RC_OK){
        snprintf(load_s, 1000, "RetroAchievements game load failed: %s", error_message);
        show_badge = false;
        C2D_TextBufClear(text_buf);
        C2D_TextParse(&text, text_buf, load_s);
        C2D_TextOptimize(&text);
        m_time = osGetTime();
        return;
    }

    //get the game summary and info
    rc_client_user_game_summary_t summary;
    const rc_client_game_t* game = rc_client_get_game_info(g_client);

    rc_client_get_user_game_summary(g_client, &summary);

    //create a message based on the game data
    if(summary.num_promoted_achievements == 0 && summary.num_unpromoted_achievements == 0){
        snprintf(load_s, 1000, "Loaded %s\nThis game has no achievements", game->title);
    }
    else if(summary.num_unsupported_achievements > 0){
        snprintf(load_s, 1000, "Loaded %s\n%d of %d achievements unlocked\n(%d Unsupported)\n%s", game->title, summary.num_unlocked_achievements,
            summary.num_promoted_achievements+summary.num_unpromoted_achievements, summary.num_unsupported_achievements, 
            rc_client_get_hardcore_enabled(g_client) ? "Hardcore mode" : "Casual mode");
    }
    else{
        snprintf(load_s, 1000, "Loaded %s\n%d of %d achievements unlocked\n%s", game->title, summary.num_unlocked_achievements,
            summary.num_promoted_achievements+summary.num_unpromoted_achievements, 
            rc_client_get_hardcore_enabled(g_client) ? "Hardcore mode" : "Casual mode");
    }

    //create the games directory and construct the game's icon path
    char badge_path[255];
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld", game->id);
    mkdir_rcv(badge_path, 0777);
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld/icon.png", game->id);

    //lock before reading and modifing badge
    LightLock_Lock(&ll);
    //free all the badge pointers before reallocating them
    if(badge.buf != NULL){
        linearFree(badge.buf);
        badge.buf = NULL;
        C3D_TexDelete(&badge.texture);
    }
    LightLock_Unlock(&ll);

    //create the badge for the game icon
    create_badge(&badge, 4.0f, 12.0f, 32.0f / 96.0f, 32.0f / 96.0f, 96.0f, 96.0f);
    badge.cheevo_id = game->id;
    show_badge = true;
    //if the icon isn't cached download it
    if(access(badge_path, F_OK) != 0){
        //start the download with widget type 1(user, achievement unlock and game load, mastery) and pass the game id as a substitute to achievement id
        download_badge(game->badge_url, badge_path, game->id, 1);
    }
    //if it is already cached load it in the buffer
    else{
        LightLock_Lock(&ll);
        load_img_in_buffer(badge_path, badge.buf);
        LightLock_Unlock(&ll);
    }
    //set the message buffer with the load message and prepare it for rendering
    C2D_TextBufClear(text_buf);
    C2D_TextParse(&text, text_buf, load_s);
    C2D_TextOptimize(&text);
    //set the message timer
    m_time = osGetTime();
}

//load a game in the rcheevos client
void ra_load_game(const uint8_t* rom, size_t rom_size){
    //if the game is gbc load with gbc console
    if((rom[0x0134+15] == 0x80) || (rom[0x0134+15] == 0xC0)){
        rc_client_begin_identify_and_load_game(g_client, RC_CONSOLE_GAMEBOY_COLOR, 
            NULL, rom, rom_size, load_game_callback, NULL);
    }
    //else load with gb console
    else{
        rc_client_begin_identify_and_load_game(g_client, RC_CONSOLE_GAMEBOY, 
            NULL, rom, rom_size, load_game_callback, NULL);
    }
}

void ra_unload_game(){
    //unload the current game
    rc_client_unload_game(g_client);
}

//achievement unlocking callback
static void achievement_triggered(const rc_client_achievement_t* achievement){
    //set the starting message
    const char* message = "Achievement Unlocked:";
    char achievement_mess[1000];

    if(achievement->category == RC_CLIENT_ACHIEVEMENT_CATEGORY_UNPROMOTED){
        message = "Unprom. Achievement Unlocked:";
    }

    //construct the achievement's icon path
    char badge_path[255];
    const rc_client_game_t* game = rc_client_get_game_info(g_client);
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld", game->id);
    mkdir_rcv(badge_path, 0777);
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld/%ld.png", game->id, achievement->id);

    //lock before reading and modifing badge
    LightLock_Lock(&ll);
    //free all the badge pointers before reallocating them
    if(badge.buf != NULL){
        linearFree(badge.buf);
        badge.buf = NULL;
        C3D_TexDelete(&badge.texture);
    }
    LightLock_Unlock(&ll);

    //init the badge
    create_badge(&badge, 4.0f, 12.0f, 32.0f / 64.0f, 32.0f / 64.0f, 64.0f, 64.0f);
    show_badge = true;
    //if it isn't cached dowload the icon
    if(access(badge_path, F_OK) != 0){
        download_badge(achievement->badge_url, badge_path, achievement->id, 1);
    }
    //if it is already cached load it in the buffer 
    else{
        LightLock_Lock(&ll);
        load_img_in_buffer(badge_path, badge.buf);
        LightLock_Unlock(&ll);
    }
    //create the achievement message and prepare it to be shown
    snprintf(achievement_mess, 1000, "%s %s\n%s", message, achievement->title, achievement->description);
    C2D_TextBufClear(text_buf);
    C2D_TextParse(&text, text_buf, achievement_mess);
    C2D_TextOptimize(&text);
    m_time = osGetTime();
}

//leaderboard messages callback
static void display_leaderboard(const rc_client_leaderboard_t* leaderboard, uint8_t type){
    char leaderboard_s[1000];
    //contruct the message based on the type
    switch(type){
        case 0:
            snprintf(leaderboard_s, 1000, "Leaderboard attempt started: %s\n%s", leaderboard->title, leaderboard->description);
            break;
        case 1:
            snprintf(leaderboard_s, 1000, "Leaderboard attempt failed: %s", leaderboard->title);
            break;
        case 2:
            snprintf(leaderboard_s, 1000, "Submitted %s for %s", leaderboard->tracker_value, leaderboard->title);
            break;
        default:
            break;
    }
    //disable badge rendering
    show_badge = false;
    //prepare the message for rendering
    C2D_TextBufClear(text_buf);
    C2D_TextParse(&text, text_buf, leaderboard_s);
    C2D_TextOptimize(&text);
    m_time = osGetTime();
}

//progress indcator show callback
static void progress_indicator_show(const rc_client_achievement_t* achievement){
    //create the text buffer and add the message to it
    progress_i.t_buf = C2D_TextBufNew(100);
    C2D_TextBufClear(progress_i.t_buf);
    C2D_TextParse(&progress_i.t, progress_i.t_buf, achievement->measured_progress);
    C2D_TextOptimize(&progress_i.t);

    //construct the achievement's locked badge path
    char badge_path[255];
    const rc_client_game_t* game = rc_client_get_game_info(g_client);
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld", game->id);
    mkdir_rcv(badge_path, 0777);
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld/%ld_lock.png", game->id, achievement->id);

    //init the badge
    create_badge(&progress_i.badge, 4.0f, 212.0f, 16.0f / 64.0f, 16.0f / 64.0f, 64.0f, 64.0f);
    //set the id
    progress_i.badge.cheevo_id = achievement->id;
    //if not cached download the badge
    if(access(badge_path, F_OK) != 0){
        download_badge(achievement->badge_locked_url, badge_path, achievement->id, 2);
    }
    //if it is already cached load it in the buffer
    else{
        LightLock_Lock(&ll);
        load_img_in_buffer(badge_path, progress_i.badge.buf);
        LightLock_Unlock(&ll);
    }
    //enable progress indicator rendering
    show_progress = true;
}
//update the progress indicator
static void progress_indicator_update(const rc_client_achievement_t* achievement){
    //if the achievement id isn't the same as the saved one load the new badge
    if(achievement->id != progress_i.badge.cheevo_id){
        char badge_path[255];
        const rc_client_game_t* game = rc_client_get_game_info(g_client);
        snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld", game->id);
        mkdir_rcv(badge_path, 0777);
        snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld/%ld_lock.png", game->id, achievement->id);

        create_badge(&progress_i.badge, 4.0f, 212.0f, 16.0f / 64.0f, 16.0f / 64.0f, 64.0f, 64.0f);
        progress_i.badge.cheevo_id = achievement->id;
        if(access(badge_path, F_OK) != 0){
            download_badge(achievement->badge_locked_url, badge_path, achievement->id, 2);
        }
        else{
            LightLock_Lock(&ll);
            load_img_in_buffer(badge_path, progress_i.badge.buf);
            LightLock_Unlock(&ll);
        }
    }
    //update the progress message
    C2D_TextBufClear(progress_i.t_buf);
    C2D_TextParse(&progress_i.t, progress_i.t_buf, achievement->measured_progress);
    C2D_TextOptimize(&progress_i.t);
}
//hide the progress indicator
static void progress_indicator_hide(){
    //lock before modifing texture and buffer
    LightLock_Lock(&ll);
    //free the image buffer, the texture and the text buffer
    linearFree(progress_i.badge.buf);
    C3D_TexDelete(&progress_i.badge.texture);
    C2D_TextBufDelete(progress_i.t_buf);
    //reset the id
    progress_i.badge.cheevo_id = 0;
    LightLock_Unlock(&ll);
    //stop progress indicator rendering
    show_progress = false;
}

//show a new challenge indicator
static void challenge_indicator_show(const rc_client_achievement_t* achievement){
    //construct the badge path
    char badge_path[255];
    const rc_client_game_t* game = rc_client_get_game_info(g_client);
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld", game->id);
    mkdir_rcv(badge_path, 0777);
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld/%ld.png", game->id, achievement->id);
    
    LightLock_Lock(&ll);
    //try to expand the challenges buffer
    badge_t *tmp = (badge_t*)realloc(challenges, ((challenges_n+1)*sizeof(badge_t)));
    //if reallocation fails unlock
    if(tmp == NULL){
        LightLock_Unlock(&ll);
        return;
    }
    //if the reallocation is successful update the pointer
    challenges = tmp;

    //set the achievement id
    challenges[challenges_n].cheevo_id = achievement->id;
    //unlock before create badge to prevent deadlocks
    LightLock_Unlock(&ll);

    //create the badge with a relative x
    create_badge(&challenges[challenges_n], 372.0f-(challenges_n*28.0f), 212.0f, 24.0f / 64.0f, 24.0f / 64.0f, 64.0f, 64.0f);
    
    LightLock_Lock(&ll);
    challenges_n++;
    //update the citro2d image's pointers for each challenge
    for(uint8_t i = 0; i < challenges_n; i++){
        challenges[i].image.tex = &challenges[i].texture;
        challenges[i].image.subtex = &challenges[i].subtex;
    }
    //release lock before relocking on download
    LightLock_Unlock(&ll);
    //check if the badge icon is cached, if not download it
    if(access(badge_path, F_OK) != 0){
        download_badge(achievement->badge_url, badge_path, achievement->id, 3);
    }
    //if the badge is cached load it
    else{
        LightLock_Lock(&ll);
        load_img_in_buffer(badge_path, challenges[challenges_n-1].buf);
        LightLock_Unlock(&ll);
    }
}
//hide a challenge
static void challenge_indicator_hide(const rc_client_achievement_t* achievement){
    uint8_t index = 255;
    //check if there is at least one challenge visible
    if(challenges_n > 0){
        LightLock_Lock(&ll);
        //loop the challenges
        for(uint8_t i = 0; i < challenges_n; i++){
            //if any challenge corresponds to the challenge that has to be hidden
            if(challenges[i].cheevo_id == achievement->id){
                //set the index of the deleted challenge
                index = i;
                //free the challenge's image buffer and texture
                linearFree(challenges[i].buf);
                C3D_TexDelete(&challenges[i].texture);
            }
            //if the current challenge is in a slot located after the deleted challenge
            if(i > index){
                //update it's x coordinate
                challenges[i].x = 372.0f-((i-1)*28.0f);
                //move it backwards
                memmove(&challenges[i-1], &challenges[i], sizeof(badge_t));
            }
        }
        //if the challenge was found and eliminated
        if(index != 255){
            //decrement the challenge counter
            challenges_n--;
            //if at least one challenge remains in the buffer
            if(challenges_n > 0){
                //reallocate the challenges buffer to a smaller size
                badge_t *tmp = realloc(challenges, (challenges_n*sizeof(badge_t)));
                if(tmp == NULL){
                    //if the reallocation fails update the citro2d images
                    /*for (uint8_t i = 0; i < challenges_n; i++) {
                        challenges[i].image.tex = &challenges[i].texture;
                        challenges[i].image.subtex = &challenges[i].subtex;
                    }*/
                    LightLock_Unlock(&ll);
                    return;
                }
                challenges = tmp;
                //update all the remaining citro2d images
                for (uint8_t i = 0; i < challenges_n; i++) {
                    challenges[i].image.tex = &challenges[i].texture;
                    challenges[i].image.subtex = &challenges[i].subtex;
                }
            }
            //if all the challenges are deleted free the buffer
            else{
                free(challenges);
                challenges = NULL;
            }
        }
        LightLock_Unlock(&ll);
    }
}

//update the position of each tracker
static void update_trackers_pos(){
    float col_right = 390.0f;
    for(uint8_t i = 0; i < num_trackers; i += 2){
        //set the max width for the current column
        float col_max_w = trackers[i].width;
        if(((i+1) < num_trackers) && (trackers[i+1].width > col_max_w)){
            col_max_w = trackers[i+1].width;
        }

        //find the x coordinate of the column
        float col_left = col_right - col_max_w;
        //set the x and y coordinates of the first tracker in the column
        trackers[i].x = col_left;
        trackers[i].y = 10.0f;

        //set the x and y coordinates of the second tracker
        if((i+1) < num_trackers){
            trackers[i+1].x = col_left;
            trackers[i+1].y = 30.0f;
        }

        //update the right starting pos with a space of 10 pixels between columns
        col_right = col_left - 10.0f;
    }
}
//update a leaderboard tracker
static void leaderboard_tracker_update(const rc_client_leaderboard_tracker_t* tracker){
    for(uint8_t i = 0; i < num_trackers; i++){
        //search all the trackers for the one that needs to be updated
        if(trackers[i].id == tracker->id){
            //update the tracker with the new text and dimensions
            C2D_TextBufClear(trackers[i].t_buf);
            C2D_TextParse(&trackers[i].text, trackers[i].t_buf, tracker->display);
            C2D_TextOptimize(&trackers[i].text);
            C2D_TextGetDimensions(&trackers[i].text, 0.4f, 0.4f, &trackers[i].width, &trackers[i].height);
            break;
        }
    }
    //update the positions of all the trackers
    update_trackers_pos();
}
//show a new tracker
static void leaderboard_tracker_show(const rc_client_leaderboard_tracker_t* tracker){
    //try to expand the trackers buffer
    leaderboard_tracker_t *tmp = (leaderboard_tracker_t*)realloc(trackers, ((num_trackers+1)*sizeof(leaderboard_tracker_t)));
    if(tmp == NULL){
        return;
    }
    trackers = tmp;

    //set id and text buffer
    trackers[num_trackers].id = tracker->id;
    trackers[num_trackers].t_buf = C2D_TextBufNew(24);
    //load the text
    C2D_TextParse(&trackers[num_trackers].text, trackers[num_trackers].t_buf, tracker->display);
    C2D_TextOptimize(&trackers[num_trackers].text);
    C2D_TextGetDimensions(&trackers[num_trackers].text, 0.4f, 0.4f, &trackers[num_trackers].width, &trackers[num_trackers].height);

    //increment the tracker counter
    num_trackers++;

    //update the positions of all the trackers
    update_trackers_pos();
}
static void leaderboard_tracker_hide(const rc_client_leaderboard_tracker_t* tracker){
    uint8_t index = 255;
    //check if there is at least one tracker on screen
    if(num_trackers > 0){
        for(uint8_t i = 0; i < num_trackers; i++){
            //search the tracker
            if(trackers[i].id == tracker->id){
                //set the index of the deleted tracker
                index = i;
                //free the text buffer
                C2D_TextBufDelete(trackers[i].t_buf);
            }
            //if the current tracker is in a slot located after the deleted tracker move it backwards
            if(i > index){
                memmove(&trackers[i-1], &trackers[i], sizeof(leaderboard_tracker_t));
            }
        }
        //if the tracker was found and eliminated
        if(index != 255){
            //decrement the tracker counter
            num_trackers--;
            //if at least one tracker remains in the buffer
            if(num_trackers > 0){
                //reallocate the tracker buffer to a smaller size
                leaderboard_tracker_t *tmp = realloc(trackers, (num_trackers*sizeof(leaderboard_tracker_t)));
                //if the reallocation fails at least update the positions
                if(tmp == NULL){
                    update_trackers_pos();
                    return;
                }
                trackers = tmp;

                //update the positions
                update_trackers_pos();
            }
            //if no tracker needs to be shown free the buffer
            else{
                free(trackers);
                trackers = NULL;
            }
        }
    }
}
//game completion callback
static void game_completed(){
    char message[500];
    char badge_path[255];
    //get game info and summary
    const rc_client_game_t* game = rc_client_get_game_info(g_client);
    rc_client_user_game_summary_t summary;
    rc_client_get_user_game_summary(g_client, &summary);

    //construct the game icon path
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld", game->id);
    mkdir_rcv(badge_path, 0777);
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld/icon.png", game->id);

    LightLock_Lock(&ll);
    //free all the badge pointers before reallocating them
    if(badge.buf != NULL){
        linearFree(badge.buf);
        badge.buf = NULL;
        C3D_TexDelete(&badge.texture);
    }
    LightLock_Unlock(&ll);

    //init the badge to hold the game icon
    create_badge(&badge, 4.0f, 12.0f, 32.0f / 64.0f, 32.0f / 64.0f, 64.0f, 64.0f);
    show_badge = true;
    //if not cached download the icon otherwise load it
    if(access(badge_path, F_OK) != 0){
        download_badge(game->badge_url, badge_path, game->id, 1);
    }
    else{
        LightLock_Lock(&ll);
        load_img_in_buffer(badge_path, badge.buf);
        LightLock_Unlock(&ll);
    }
    //create the message
    snprintf(message, 500, "%s %s\n%d achievements, %d points\n%s", rc_client_get_hardcore_enabled(g_client) ? "Mastered" : "Completed",
        game->title, summary.num_unlocked_achievements, summary.points_unlocked, ra_get_acc_display_name());

    //load the message in the text buffer and init the timer
    C2D_TextBufClear(text_buf);
    C2D_TextParse(&text, text_buf, message);
    C2D_TextOptimize(&text);
    m_time = osGetTime();
}
//subset completion callback
static void subset_completed(const rc_client_subset_t *subset){
    char message[500];
    char badge_path[255];
    //get subset info and summary
    const rc_client_game_t* game = rc_client_get_game_info(g_client);
    rc_client_user_game_summary_t summary;
    rc_client_get_user_subset_summary(g_client, subset->id, &summary);
    //construct the subset icon path
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld", game->id);
    mkdir_rcv(badge_path, 0777);
    snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld/%s_icon.png", game->id, subset->title);

    LightLock_Lock(&ll);
    //free all the badge pointers before reallocating them
    if(badge.buf != NULL){
        linearFree(badge.buf);
        badge.buf = NULL;
        C3D_TexDelete(&badge.texture);
    }
    LightLock_Unlock(&ll);

    //init the badge
    create_badge(&badge, 4.0f, 12.0f, 32.0f / 64.0f, 32.0f / 64.0f, 64.0f, 64.0f);
    show_badge = true;
    //if not cached download the icon otherwise load it
    if(access(badge_path, F_OK) != 0){
        download_badge(subset->badge_url, badge_path, subset->id, 1);
    }
    else{
        LightLock_Lock(&ll);
        load_img_in_buffer(badge_path, badge.buf);
        LightLock_Unlock(&ll);
    }
    //create the message
    snprintf(message, 500, "%s %s\n%d achievements, %d points\n%s", rc_client_get_hardcore_enabled(g_client) ? "Mastered" : "Completed",
        subset->title, summary.num_unlocked_achievements, summary.points_unlocked, ra_get_acc_display_name());

    //load the message in the text buffer and init the timer
    C2D_TextBufClear(text_buf);
    C2D_TextParse(&text, text_buf, message);
    C2D_TextOptimize(&text);
    m_time = osGetTime();
}

//event handler
static void event_handler(const rc_client_event_t* event, rc_client_t* client){
    switch (event->type){
        case RC_CLIENT_EVENT_LEADERBOARD_TRACKER_UPDATE:
            leaderboard_tracker_update(event->leaderboard_tracker);
            break;
        case RC_CLIENT_EVENT_LEADERBOARD_TRACKER_SHOW:
            leaderboard_tracker_show(event->leaderboard_tracker);
            break;
        case RC_CLIENT_EVENT_LEADERBOARD_TRACKER_HIDE:
            leaderboard_tracker_hide(event->leaderboard_tracker);
            break;
        case RC_CLIENT_EVENT_ACHIEVEMENT_TRIGGERED:
            achievement_triggered(event->achievement);
            break;
        case RC_CLIENT_EVENT_LEADERBOARD_STARTED:
            display_leaderboard(event->leaderboard, 0);
            break;    
        case RC_CLIENT_EVENT_LEADERBOARD_FAILED:
            display_leaderboard(event->leaderboard, 1);
            break;
        case RC_CLIENT_EVENT_LEADERBOARD_SUBMITTED:
            display_leaderboard(event->leaderboard, 2);
            break;
        case RC_CLIENT_EVENT_ACHIEVEMENT_PROGRESS_INDICATOR_SHOW:
            progress_indicator_show(event->achievement);
            break;
        case RC_CLIENT_EVENT_ACHIEVEMENT_PROGRESS_INDICATOR_UPDATE:
            progress_indicator_update(event->achievement);
            break;
        case RC_CLIENT_EVENT_ACHIEVEMENT_PROGRESS_INDICATOR_HIDE:
            progress_indicator_hide();
            break;
        case RC_CLIENT_EVENT_ACHIEVEMENT_CHALLENGE_INDICATOR_SHOW:
            challenge_indicator_show(event->achievement);
            break;
        case RC_CLIENT_EVENT_ACHIEVEMENT_CHALLENGE_INDICATOR_HIDE:
            challenge_indicator_hide(event->achievement);
            break;
        case RC_CLIENT_EVENT_GAME_COMPLETED:
            game_completed();
            break;
        case RC_CLIENT_EVENT_SUBSET_COMPLETED:
            subset_completed(event->subset);
            break;
        default:
            break;
    }
}

void load_achievements_menu(){
    LightLock_Lock(&ll);
    //create the achievement list
    uint32_t size = 0;
    rc_client_achievement_list_t* list = rc_client_create_achievement_list(g_client,
        RC_CLIENT_ACHIEVEMENT_CATEGORY_PROMOTED_AND_UNPROMOTED,
        RC_CLIENT_ACHIEVEMENT_LIST_GROUPING_PROGRESS);
    
    for (int i = 0; i < list->num_buckets; i++){
        //add the size of the bucket to the total size
        size += (list->buckets[i].num_achievements+1)*sizeof(achievement_menu_entry_t);
        //try to reallocate the buffer
        achievement_menu_entry_t *tmp = realloc(menu_entries, size);
        //if the reallocation fails free the list and unclock
        if(tmp == NULL){
            rc_client_destroy_achievement_list(list);
            LightLock_Unlock(&ll);
            return;
        }
        menu_entries = tmp;
        //clean the entry for the bucket
        memset(&menu_entries[entries_num], 0, (list->buckets[i].num_achievements+1)*sizeof(achievement_menu_entry_t));
        
        //set x, y, buffer and flags
        menu_entries[entries_num].x = 2.0f;
        menu_entries[entries_num].y = entries_num*53.0f;
        menu_entries[entries_num].badge.buf = NULL;
        menu_entries[entries_num].b_loaded = true;
        menu_entries[entries_num].is_bucket = true;
        //init and fill the test buffer
        menu_entries[entries_num].text_b = C2D_TextBufNew(400);
        C2D_TextParse(&menu_entries[entries_num].title_text, menu_entries[entries_num].text_b, list->buckets[i].label);
        C2D_TextOptimize(&menu_entries[entries_num].title_text);
        //increment the entries count
        entries_num++;

        for (int j = 0; j < list->buckets[i].num_achievements; j++){
            //get the current achievement from the bucket
            const rc_client_achievement_t* achievement = list->buckets[i].achievements[j];

            //set the achievement state and badge url
            menu_entries[entries_num].un_state = achievement->state;
            menu_entries[entries_num].bagde_url = achievement->unlocked > RC_CLIENT_ACHIEVEMENT_UNLOCKED_NONE ? achievement->badge_url : achievement->badge_locked_url;

            //set x, y and id
            menu_entries[entries_num].x = 2.0f;
            menu_entries[entries_num].y = entries_num*53.0f;
            menu_entries[entries_num].badge.cheevo_id = achievement->id;

            //init the text buffer
            menu_entries[entries_num].text_b = C2D_TextBufNew(400);
            //load the title in the text buffer
            C2D_TextParse(&menu_entries[entries_num].title_text, menu_entries[entries_num].text_b, achievement->title);

            //load the unlock state in the text buffer
            if (list->buckets[i].bucket_type == RC_CLIENT_ACHIEVEMENT_BUCKET_UNSUPPORTED){
                C2D_TextParse(&menu_entries[entries_num].un_state_text, menu_entries[entries_num].text_b, "Unsupported");
            }
            else if (achievement->unlocked > RC_CLIENT_ACHIEVEMENT_UNLOCKED_NONE){
                C2D_TextParse(&menu_entries[entries_num].un_state_text, menu_entries[entries_num].text_b, "Unlocked");
            }
            else if (achievement->measured_percent){
                C2D_TextParse(&menu_entries[entries_num].un_state_text, menu_entries[entries_num].text_b, achievement->measured_progress);
            }
            else{
                C2D_TextParse(&menu_entries[entries_num].un_state_text, menu_entries[entries_num].text_b, "Locked");
            }

            //load the description in the text buffer
            C2D_TextParse(&menu_entries[entries_num].desc_text, menu_entries[entries_num].text_b, achievement->description);

            //optimize the texts for rendering
            C2D_TextOptimize(&menu_entries[entries_num].title_text);
            C2D_TextOptimize(&menu_entries[entries_num].un_state_text);
            C2D_TextOptimize(&menu_entries[entries_num].desc_text);

            //increment the entries count
            entries_num++;
        }
    }
    //free the achievement list and unlock
    rc_client_destroy_achievement_list(list);
    LightLock_Unlock(&ll);
}

uint32_t display_achievements_menu(float display_y){
    for(int i = 0; i < entries_num; i++){
        //check if the achievement is in the rendering area
        if(menu_entries[i].y + 53.0f >= display_y && menu_entries[i].y <= display_y + 240.0f){
            //calculate the achievement's y coordinate
            float drawing_y = menu_entries[i].y - display_y;

            //if the entry is not a bucket and it's badge isn't already loaded
            if(!menu_entries[i].b_loaded && !menu_entries[i].is_bucket){
                char badge_path[255];
                //get the game info
                const rc_client_game_t* game = rc_client_get_game_info(g_client);

                //init the badge
                create_badge(&menu_entries[i].badge, menu_entries[i].x, menu_entries[i].y+2.0f, 
                24.0f / 64.0f, 24.0f / 64.0f, 64.0f, 64.0f);

                LightLock_Lock(&ll);
                //construct the badge path
                snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld", game->id);
                mkdir_rcv(badge_path, 0777);
                snprintf(badge_path, 255, "sdmc:/CtrBoy/retroachievements/games/%ld/%ld%s.png", game->id, menu_entries[i].badge.cheevo_id,
                    menu_entries[i].un_state == RC_CLIENT_ACHIEVEMENT_STATE_UNLOCKED ? "" : "_lock");
                
                //if not cached download the image otherwise load it
                if(!access(badge_path, F_OK)){
                    load_img_in_buffer(badge_path, menu_entries[i].badge.buf);
                    LightLock_Unlock(&ll);
                }
                else{
                    LightLock_Unlock(&ll);
                    download_badge(menu_entries[i].bagde_url, badge_path, menu_entries[i].badge.cheevo_id, 4);
                }
                //flag the entry's image as loaded
                menu_entries[i].b_loaded = true;
            }

            LightLock_Lock(&ll);
            //if the achievement's badge buffer is allocated render the image
            if(menu_entries[i].badge.buf != NULL){
                GSPGPU_FlushDataCache(menu_entries[i].badge.buf, 128 * menu_entries[i].badge.subtex.height * 3);
                C3D_SyncDisplayTransfer(
                (u32*)menu_entries[i].badge.buf, GX_BUFFER_DIM(128, menu_entries[i].badge.subtex.height),
                (u32*)menu_entries[i].badge.texture.data, GX_BUFFER_DIM(128, menu_entries[i].badge.subtex.height),
                GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(1) |
                GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGB8) |
                GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) |
                GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO)
                );

                C2D_DrawImageAt(menu_entries[i].badge.image, menu_entries[i].badge.x, drawing_y+2.0f, 0.4f, NULL, menu_entries[i].badge.scalex, 
                    menu_entries[i].badge.scaley);
            }

            //if the entry is a bucket render only the title
            if(menu_entries[i].is_bucket){
                C2D_DrawText(&menu_entries[i].title_text, C2D_WithColor, menu_entries[i].x+28.0f, drawing_y+11.0f, 0.3f, 
                    0.5f, 0.5f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF));
                C2D_DrawText(&menu_entries[i].title_text, C2D_WithColor, menu_entries[i].x+28.5f, drawing_y+11.0f, 0.3f, 
                    0.5f, 0.5f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF));
            }
            //otherwise render title, description and state
            else{
                C2D_DrawText(&menu_entries[i].title_text, C2D_WithColor, menu_entries[i].x+28.0f, drawing_y, 0.3f, 
                0.5f, 0.5f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF));
                C2D_DrawText(&menu_entries[i].title_text, C2D_WithColor, menu_entries[i].x+28.5f, drawing_y, 0.3f, 
                    0.5f, 0.5f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF));

                C2D_DrawText(&menu_entries[i].desc_text, C2D_WithColor | C2D_WordWrap, menu_entries[i].x+28.0f, drawing_y+14.0f, 0.3f, 
                0.35f, 0.35f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), 290.0f);
                C2D_DrawText(&menu_entries[i].un_state_text, C2D_WithColor, menu_entries[i].x+330.0f, drawing_y+14.0f, 0.3f, 0.4f, 0.4f, 
                    menu_entries[i].un_state == RC_CLIENT_ACHIEVEMENT_STATE_UNLOCKED ? C2D_Color32(0x00, 0xFF, 0x00, 0xFF) : C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF));
                C2D_DrawText(&menu_entries[i].un_state_text, C2D_WithColor, menu_entries[i].x+330.5f, drawing_y+14.0f, 0.3f, 0.4f, 0.4f, 
                    menu_entries[i].un_state == RC_CLIENT_ACHIEVEMENT_STATE_UNLOCKED ? C2D_Color32(0x00, 0xFF, 0x00, 0xFF) : C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF));
            }

            LightLock_Unlock(&ll);
        }
        //if the entry is off-screen and it's image is loaded free the image buffer and texture
        else if(menu_entries[i].badge.buf != NULL && menu_entries[i].b_loaded){
            LightLock_Lock(&ll);
            linearFree(menu_entries[i].badge.buf);
            C3D_TexDelete(&menu_entries[i].badge.texture);
            menu_entries[i].b_loaded = false;
            menu_entries[i].badge.buf = NULL;
            LightLock_Unlock(&ll);
        }
    }
    //returned here so achievement_menu_loop can directly read it
    return entries_num;
}

void close_achievements_menu(){
    LightLock_Lock(&ll);
    for(int i = 0; i < entries_num; i++){
        //free all the loaded images
        if(menu_entries[i].b_loaded && menu_entries[i].badge.buf != NULL){
            linearFree(menu_entries[i].badge.buf);
            C3D_TexDelete(&menu_entries[i].badge.texture);
            C2D_TextBufDelete(menu_entries[i].text_b);
            menu_entries[i].b_loaded = false;
            menu_entries[i].badge.buf = NULL;
        }
    }
    //reset the entry count
    entries_num = 0;
    //free the menu buffer
    free(menu_entries);
    menu_entries = NULL;
    LightLock_Unlock(&ll);
}

//callback for the https connection executed by the worker thread
void http_cb(long http_code, const char *data, size_t size, const char *error, void *usr_data){
    server_result sr;
    memset(&sr, 0, sizeof(server_result));
    //if there is a non http error handle it and notify rcheevos that it can be retired
    if (http_code == 0 && strlen(error) > 0){
        char *error_s = strdup(error);
        sr.server_response.body = error_s;
        sr.server_response.body_length = strlen(error_s);
        sr.server_response.http_status_code = RC_API_SERVER_RESPONSE_RETRYABLE_CLIENT_ERROR;
    }
    //copy the response data to a new buffer and add it to the server response along with response size and http code
    else{
        char *dp = malloc(size+1);
        memcpy(dp, data, size);
        dp[size] = '\0';
        sr.server_response.body = dp;
        sr.server_response.body_length = size;
        sr.server_response.http_status_code = http_code;
    }
    //copy the cb data to the server response
    memcpy(&sr.cb_data, usr_data, sizeof(sr.cb_data));

    //wait for the queue to be able to accept data
    while(queue_is_full(&return_queue)){
        svcSleepThread(1000000LL);
    }
    //push the server response to the queue
    queue_push(&return_queue, (u8*)&sr);
}

//function called by rcheevos to talk to the server
static void server_call(const rc_api_request_t *request,
    rc_client_server_callback_t callback, void *callback_data, rc_client_t *client){

    //allocate a buffer to the heap to hold the callback data
    rcheevos_cbdata *data = malloc(sizeof(rcheevos_cbdata));
    //save the cb data to the buffer
    data->cb = callback;
    data->cb_data = callback_data;

    //pass url, post data and user data to the http handler
    send_http_request(request->url, request->post_data, data, &http_cb);
}

//rcheevos time function
static rc_clock_t get_millis(const rc_client_t *client){
    return osGetTime();
}

void init_rcheevos(uint32_t (*read_memory)(uint32_t address, uint8_t* buffer, uint32_t num_bytes, rc_client_t* client)){
    if(g_client == NULL){
        //initialize the server response queue
        init_queue(&return_queue, 8, sizeof(server_result));
        //initialize the http handler
        init_http(true);
        //initialize a rcheevos client and disable hardcore
        g_client = rc_client_create(read_memory, &server_call);
        rc_client_set_hardcore_enabled(g_client, 0);

        //set the event handler function
        rc_client_set_event_handler(g_client, &event_handler);

        //set the get time function
        rc_client_set_get_time_millisecs_function(g_client, &get_millis);

        //if it doesn't exist create the retroachievements directory
        char retroachievements_dir[31] = {"sdmc:/CtrBoy/retroachievements"};
        mkdir_rcv(retroachievements_dir, 0777);

        text_buf = C2D_TextBufNew(1024);

        //try to login with a token
        if(!access("sdmc:/CtrBoy/retroachievements/credentials", F_OK)){
            login_with_token();
        }
    }
    //init the badges lightlock
    LightLock_Init(&ll);
}

void shutdown_retroachievements_client(){
    if(g_client == NULL){
        return;
    }

    //stop the http handler
    close_http();

    //empty all the remaining rcheevos requests
    server_result response;
    while(!queue_is_empty(&return_queue)){
        queue_pop(&return_queue, (u8*)&response);
        response.cb_data.cb(&response.server_response, response.cb_data.cb_data);
        free(response.server_response.body);
    }

    //destroy the response queue
    destroy_queue(&return_queue);

    //destroy the retroachievements client
    rc_client_destroy(g_client);
    g_client = NULL;

    //free the message's badge buffers
    LightLock_Lock(&ll);
    linearFree(badge.buf);
    badge.buf = NULL;
    C3D_TexDelete(&badge.texture);
    LightLock_Unlock(&ll);
}

void update_rcheevos(bool in_game){
    server_result response;
    //process a response
    while(!queue_is_empty(&return_queue)){
        queue_pop(&return_queue, (u8*)&response);
        response.cb_data.cb(&response.server_response, response.cb_data.cb_data);
        free(response.server_response.body);
    }

    //ping to RetroAchievements
    if(in_game){
        rc_client_do_frame(g_client);
    }
    else{
        rc_client_idle(g_client);
    }
}

//store the retroachievements username and token on the SD card
void store_retroachievements_credentials(char *username, char *token){
    FILE *credential_f = fopen("sdmc:/CtrBoy/retroachievements/credentials", "w");
    fprintf(credential_f, "%s\n", username);
    fprintf(credential_f, "%s\n", token);
    fclose(credential_f);
}
//login callback
static void login_cb(int result, const char* error_message, rc_client_t* client, void* userdata){
    // If not successful, just report the error
    char result_s[200];
    if (result != RC_OK){
        show_badge = false;
        snprintf(result_s, 200, "Login failed: %s", error_message);
        C2D_TextBufClear(text_buf);
        C2D_TextParse(&text, text_buf, result_s);
        C2D_TextOptimize(&text);
        m_time = osGetTime();
        return;
    }

    // Login was successful. Capture the token for future logins so we don't have to store the password anywhere.
    const rc_client_user_t* user = rc_client_get_user_info(client);
    store_retroachievements_credentials(user->username, user->token);

    // Inform user of successful login
    char user_icon[] = {"sdmc:/CtrBoy/retroachievements/user_icon.png"};

    LightLock_Lock(&ll);
    //free all the badge pointers before reallocating them
    if(badge.buf != NULL){
        linearFree(badge.buf);
        badge.buf = NULL;
        C3D_TexDelete(&badge.texture);
    }
    LightLock_Unlock(&ll);

    show_badge = true;
    //init the badge
    create_badge(&badge, 4.0f, 12.0f, 32.0f / 128.0f, 32.0f / 128.0f, 128.0f, 128.0f);
    //if not cached download the image otherwise load it
    if(access(user_icon, F_OK) != 0){
        download_badge(user->avatar_url, user_icon, UINT32_MAX, 1);
    }
    else{
        LightLock_Lock(&ll);
        load_img_in_buffer(user_icon, badge.buf);
        LightLock_Unlock(&ll);
    }
    //create the message and init the timer
    snprintf(result_s, 200, "Logged in as %s (%u points)", user->display_name, user->score);
    C2D_TextBufClear(text_buf);
    C2D_TextParse(&text, text_buf, result_s);
    C2D_TextOptimize(&text);
    m_time = osGetTime();
}

void login_with_password(){
    char username[255];
    char password[255];
    //use the system keyboard to get username and password from the user
    start_keyboard(username, "Username", 255, false);
    start_keyboard(password, "Password", 255, true);

    //try to login
    if(strlen(username) > 0 && strlen(password) > 0){
        rc_client_begin_login_with_password(g_client, username, password, &login_cb, NULL);
    }
}

void login_with_token(){
    char username[255];
    char token[255];
    FILE *credentials = fopen("sdmc:/CtrBoy/retroachievements/credentials", "r");
    //get the username from the file
    fgets(username, 255, credentials);
    //remove the newline
    if(str_endswith(username, "\n")){
        username[strlen(username)-1] = '\0';
    }
    //get the token
    fgets(token, 255, credentials);
    //remove the newline
    if(str_endswith(token, "\n")){
        token[strlen(token)-1] = '\0';
    }
    //try to login
    rc_client_begin_login_with_token(g_client, username, token, &login_cb, NULL);
}

void ra_logout(){
    rc_client_logout(g_client);
}

bool ra_is_logged_in(){
    if(rc_client_get_user_info(g_client) != NULL){
        return true;
    }
    return false;
}

const char *ra_get_acc_display_name(){
    const rc_client_user_t *user = rc_client_get_user_info(g_client);
    if(user != NULL){
        return user->display_name;
    }
    return NULL;
}

bool rcheevos_can_pause(){
    static uint32_t frames_remaining;
    if(g_client == NULL){
        return true;
    }
    return rc_client_can_pause(g_client, &frames_remaining);
}

bool ra_is_hardcore_enabled(){
    if(g_client == NULL){
        return false;
    }
    return rc_client_get_hardcore_enabled(g_client);
}

void set_encore_mode(bool enabled){
    if(g_client != NULL){
        rc_client_set_encore_mode_enabled(g_client, enabled);
    }
}
void set_spectator_mode(bool enabled){
    if(g_client != NULL){
        rc_client_set_spectator_mode_enabled(g_client, enabled);
    }
}

uint8_t save_rcheevos_state(FILE *fptr){
    //check if rcheevos is initialized
    if(g_client == NULL){
        return 2;
    }
    //get the size of the rcheevos state and allocate a buffer for it
    size_t buf_size = rc_client_progress_size(g_client);
    uint8_t *buffer = (uint8_t*)malloc(buf_size);
    if(buffer == NULL){
        return 1;
    }
    //save the state to the buffer
    if(rc_client_serialize_progress_sized(g_client, buffer, buf_size) == RC_OK){
        size_t w_r;
        //write the rcheevos state identifier to the file
        w_r = fwrite("RCHV", sizeof(uint8_t), 4, fptr);
        if(w_r < 4){
            //if the write failed put back the file pointer and free the state buffer
            fseek(fptr, -(long)w_r, SEEK_CUR);
            free(buffer);
            return 1;
        }
        //write the state size to the file
        w_r = fwrite(&buf_size, sizeof(uint8_t), sizeof(buf_size), fptr);
        if(w_r < sizeof(buf_size)){
            //if the write failed put back the file pointer and free the state buffer
            fseek(fptr, -(long)(w_r+4), SEEK_CUR);
            free(buffer);
            return 1;
        }
        //save the state to the file
        w_r = fwrite(buffer, sizeof(uint8_t), buf_size, fptr);
        if(w_r < buf_size){
            fseek(fptr, -(long)(w_r+4+sizeof(buf_size)), SEEK_CUR);
            free(buffer);
            return 1;
        }
        //free the buffer
        free(buffer);
        //report success
        return 0;
    }
    else{
        //free the buffer
        free(buffer);
        //report failure
        return 1;
    }
}
uint8_t load_rcheevos_state(FILE *fptr){
    char magic[4];
    uint8_t *buffer = NULL;
    size_t buf_size;

    //check if rcheevos is initialized
    if(g_client == NULL){
        return 2;
    }

    size_t r_r;
    //read the first four bytes and compare them to the RCHV magic
    r_r = fread(magic, sizeof(uint8_t), sizeof(magic), fptr);
    if((r_r != 4) || memcmp(magic, "RCHV", 4)){
        //if the read failed or the magic wasn't found reset the rcheevos state and reset the file pointer
        rc_client_deserialize_progress_sized(g_client, NULL, 0);
        fseek(fptr, -(long)r_r, SEEK_CUR);
        return 1;
    }
    //read the rcheevos state size
    r_r = fread(&buf_size, sizeof(uint8_t), sizeof(buf_size), fptr);
    if(r_r < sizeof(buf_size)){
        //if the read failed reset the rcheevos state and reset the file pointer
        rc_client_deserialize_progress_sized(g_client, NULL, 0);
        fseek(fptr, -(long)(r_r+sizeof(magic)), SEEK_CUR);
        return 1;
    }
    //allocate a buffer for the state
    buffer = (uint8_t*)malloc(buf_size);
    if(buffer == NULL){
        //if allocation failed reset the rcheevos state and reset the file pointer
        rc_client_deserialize_progress_sized(g_client, NULL, 0);
        fseek(fptr, -(long)(sizeof(buf_size)+sizeof(magic)), SEEK_CUR);
        return 1;
    }
    //read the state into the buffer
    r_r = fread(buffer, sizeof(uint8_t), buf_size, fptr);
    if(r_r < buf_size){
        fseek(fptr, -(long)(r_r+sizeof(buf_size)+sizeof(magic)), SEEK_CUR);
        rc_client_deserialize_progress_sized(g_client, NULL, 0);
        free(buffer);
        return 1;
    }
    //try to deserialize the state
    if(rc_client_deserialize_progress_sized(g_client, buffer, buf_size) == RC_OK){
        //if there wasn't any error free the buffer and report success
        free(buffer);
        return 0;
    }
    else{
        //otherwise free the buffer and report an error
        free(buffer);
        return 1;
    }
}

void rc_draw_widgets(){
    LightLock_Lock(&ll);
    //if a progress tracker needs to be drawn
    if(show_progress){
        //calculate the dimensions of the rectangles based on the text's width and height
        float t_w, t_h;
        C2D_TextGetDimensions(&progress_i.t, 0.4f, 0.4f, &t_w, &t_h);
        t_w += 18.0f;
        if(t_h < 18.0f){
            t_h = 18.0f;
        }
        //load the badge in VRAM
        GSPGPU_FlushDataCache(progress_i.badge.buf, 128 * progress_i.badge.subtex.height * 3);
        C3D_SyncDisplayTransfer(
            (u32*)progress_i.badge.buf, GX_BUFFER_DIM(128, progress_i.badge.subtex.height),
            (u32*)progress_i.badge.texture.data, GX_BUFFER_DIM(128, progress_i.badge.subtex.height),
            GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(1) |
            GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGB8) |
            GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) |
            GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO)
        );
        //draw text, rectangles and badge
        C2D_DrawRectSolid(0.0f, 208.0f, 0.2f, t_w+8.0f, t_h+8.0f, C2D_Color32(0x38, 0x3C, 0x4A, 0xE6));
        C2D_DrawRectSolid(2.0f, 210.0f, 0.3f, t_w+4.0f, t_h+4.0f, C2D_Color32(0x38, 0x3C, 0x4A, 0xE6));
        C2D_DrawImageAt(progress_i.badge.image, progress_i.badge.x, progress_i.badge.y, 0.4f, NULL, progress_i.badge.scalex, progress_i.badge.scaley);
        C2D_DrawText(&progress_i.t, C2D_WithColor, 22.0f, 215.0f, 0.5f, 0.4f, 0.4f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), 240.0f);
    }

    //message with or without badge
    if(m_time > 0 && (osGetTime() - m_time) < 7000){
        //calculate the dimensions of the rectangles based on the text's width and height
        float t_w, t_h;
        C2D_TextGetDimensions(&text, 0.4f, 0.4f, &t_w, &t_h);
        if(t_w > 240.0f){
            float nlines = ceilf(t_w / 240.0f) + 1.0f;
            t_h += 12.0f * (nlines - 1);
            t_w = 240.0f;
        }
        //if no badge is to be shown draw only the rectagle and the text
        if(!show_badge){
            C2D_DrawRectSolid(0.0f, 8.0f, 0.2f, t_w+8.0f, t_h+8.0f, C2D_Color32(0x38, 0x3C, 0x4A, 0xE6));
            C2D_DrawRectSolid(2.0f, 10.0f, 0.3f, t_w+4.0f, t_h+4.0f, C2D_Color32(0x38, 0x3C, 0x4A, 0xE6));
            C2D_DrawText(&text, C2D_WordWrap | C2D_WithColor, 4.0f, 12.0f, 0.5f, 0.4f, 0.4f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), 240.0f);
        }
        else{
            //modify the rect dimensions to accomodate the badge
            t_w += 34.0f;
            if(t_h < 34.0f){
                t_h = 34.0f;
            }
            //load the badge in VRAM
            GSPGPU_FlushDataCache(badge.buf, 128 * badge.subtex.height * 3);
            C3D_SyncDisplayTransfer(
                (u32*)badge.buf, GX_BUFFER_DIM(128, badge.subtex.height),
                (u32*)badge.texture.data, GX_BUFFER_DIM(128, badge.subtex.height),
                GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(1) |
                GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGB8) |
                GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) |
                GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO)
            );
            //draw text, rectangles and badge
            C2D_DrawRectSolid(0.0f, 8.0f, 0.2f, t_w+8.0f, t_h+8.0f, C2D_Color32(0x38, 0x3C, 0x4A, 0xE6));
            C2D_DrawRectSolid(2.0f, 10.0f, 0.3f, t_w+4.0f, t_h+4.0f, C2D_Color32(0x38, 0x3C, 0x4A, 0xE6));
            C2D_DrawImageAt(badge.image, badge.x, badge.y, 0.4f, NULL, badge.scalex, badge.scaley);
            C2D_DrawText(&text, C2D_WordWrap | C2D_WithColor, 38.0f, 12.0f, 0.5f, 0.4f, 0.4f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), 240.0f);
        }
    }
    //if there was a badge clear it once the timer runs out
    else if(show_badge){
        linearFree(badge.buf);
        C3D_TexDelete(&badge.texture);
        show_badge = false;
        badge.buf = NULL;
    }

    //loop all the challenges
    for(uint8_t i = 0; i < challenges_n; i++){
        //send the challenge image data to the gpu
        GSPGPU_FlushDataCache(challenges[i].buf, 128 * challenges[i].subtex.height * 3);
        C3D_SyncDisplayTransfer(
            (u32*)challenges[i].buf, GX_BUFFER_DIM(128, challenges[i].subtex.height),
            (u32*)challenges[i].texture.data, GX_BUFFER_DIM(128, challenges[i].subtex.height),
            GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(1) |
            GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGB8) |
            GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) |
            GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO)
        );
        //draw the challenge badge
        C2D_DrawImageAt(challenges[i].image, challenges[i].x, challenges[i].y, 0.4f, NULL, challenges[i].scalex, challenges[i].scaley);
    }

    //leaderboard trackers
    for(uint8_t i = 0; i < num_trackers; i++){
        C2D_DrawRectSolid(trackers[i].x, trackers[i].y, 0.3f, trackers[i].width+4.0f, trackers[i].height+4.0f, C2D_Color32(0x38, 0x3C, 0x4A, 0xE6));
        C2D_DrawText(&trackers[i].text, C2D_WithColor, trackers[i].x+2.0f, trackers[i].y+2.0f, 0.5f, 0.4f, 0.4f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF));
    }
    LightLock_Unlock(&ll);
}