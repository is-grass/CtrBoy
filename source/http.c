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

#include <curl/curl.h>
#include "http.h"
#include "queue.h"

typedef struct {
    char *url;
    char *post_data;
    void (*callback)(long http_code, const char *data, size_t size, const char *error, void *usr_data);
    void *usr_data;
}request_t;

typedef struct {
    char *data;
    size_t size;
}http_data_t;

queue_t send_queue;

static u32 *soc_buf;
Thread http_thread;
LightSemaphore sem;
volatile bool thread_active = true;
bool use_usr_data = false;

static size_t curl_write(void *contents, size_t size, size_t nmemb, void *userp){
    //calculate the size of the current pass
    size_t realsize = size * nmemb;
    http_data_t *mem = (http_data_t*)userp;

    //realloc the body to create space for the new data
    char *ptr = realloc(mem->data, mem->size + realsize + 1);
    if(ptr == NULL){
        return 0;
    }

    //set the new pointer
    mem->data = ptr;
    //copy the new data at the end of the buffer
    memcpy(&(mem->data[mem->size]), contents, realsize);
    //update the total size
    mem->size += realsize;
    //put a terminator at the end of the data just in case it is directly read from the callback
    mem->data[mem->size] = '\0';
    //tell curl how much data we wrote
    return realsize;
}

//main http thread loop
void http_thread_loop(void *arg) {
    (void)arg;

    //init curl
    CURL *curl = curl_easy_init();
    if(curl == NULL){
        threadExit(1);
    }

    //curl error buffer
    char error[CURL_ERROR_SIZE];

    //set curl parameters
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, curl_write);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "CtrBoy/v1.1.0");
    curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE, 1L);
    curl_easy_setopt(curl, CURLOPT_TCP_KEEPIDLE, 60L);
    curl_easy_setopt(curl, CURLOPT_TCP_KEEPINTVL, 30L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
    //use the certificate bundle shipped with Luma3DS
    curl_easy_setopt(curl, CURLOPT_CAINFO, "sdmc:/config/ssl/cacert.pem");
    curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, error);

    while(true){
        //try to acquire the semaphore to stop the loop from running if there is no request
        LightSemaphore_Acquire(&sem, 1);
        if(!thread_active){
            break;
        }

        //pop the request from the queue
        request_t req;
        queue_pop(&send_queue, (u8*)&req);

        //create a data struct
        http_data_t chunk = {.data = malloc(1), .size = 0};

        long http_code = 0;
        //reset the error string
        error[0] = '\0';

        if(chunk.data != NULL){
            //put a terminator in the first byte of the data just in case the request fails
            chunk.data[0] = '\0';
            
            //set the url and response data
            curl_easy_setopt(curl, CURLOPT_URL, req.url);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &chunk);

            //if present set the post data
            if(req.post_data != NULL){
                curl_easy_setopt(curl, CURLOPT_POST, 1L);
                curl_easy_setopt(curl, CURLOPT_POSTFIELDS, req.post_data);
            }
            //if not reset the post data and default to get
            else{
                curl_easy_setopt(curl, CURLOPT_POSTFIELDS, NULL);
                curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
            }

            //if the request succeded set the http code
            if (curl_easy_perform(curl) == CURLE_OK) {
                curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            }
        }

        //if a callback was set call it
        if (req.callback) {
            req.callback(http_code, chunk.data ? chunk.data : "", chunk.size, error, req.usr_data);
        }

        //free all the allocated buffers
        free(chunk.data);
        free(req.url);
        free(req.post_data);
        free(req.usr_data);
    }
    //free the curl instance and close the thread
    curl_easy_cleanup(curl);
    threadExit(0);
}

bool send_http_request(const char *url, const char *post_data, void *usr_data,
    void (*callback)(long http_code, const char *data, size_t size, const char *error, void *usr_data)){

    //if no url was provided or the http thread isn't running return an error
    if(!url || !http_thread || !thread_active){
        return false;
    }

    //try to allocate a buffer for the url
    char *url_copy = strdup(url);
    if (url_copy == NULL){
        return false;
    }

    //if there is any post data try to allocate a buffer for it
    char *post_copy = NULL;
    if(post_data != NULL){
        post_copy = strdup(post_data);

        if(!post_copy){
            free(url_copy);
            return false;
        }
    }

    //prepare the request
    request_t req = {
        .callback = callback,
        .post_data = post_copy,
        .url = url_copy,
        .usr_data = use_usr_data ? usr_data : NULL
    };

    //wait for an empty slot on the queue
    while(queue_is_full(&send_queue)){
        svcSleepThread(1000000LL);
    }

    //push the request to the queue
    queue_push(&send_queue, (u8*)&req);

    //tell the http loop that there is a request to execute
    LightSemaphore_Release(&sem, 1);
    //report success
    return true;
}

bool init_http(bool usr_data){
    //allocate a page aligned buffer for the soc service
    soc_buf = (u32*)aligned_alloc(0x1000, 0x100000);
    if(soc_buf == NULL){
        return false;
    }

    //init the soc service with the allocated buffer
    Result s_r = socInit(soc_buf, 0x100000);
    if(R_FAILED(s_r)){
        free(soc_buf);
        return false;
    }

    //init curl
    CURLcode c_r = curl_global_init(CURL_GLOBAL_ALL);
    if(c_r != CURLE_OK){
        socExit();
        free(soc_buf);
        return false;
    }

    //set usr_data usage
    use_usr_data = usr_data;
    init_queue(&send_queue, 8, sizeof(request_t));

    //init the semaphore
    LightSemaphore_Init(&sem, 0, 8);

    //init the http thread
    thread_active = true;
    s32 prio = 0x30;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    http_thread = threadCreate(http_thread_loop, NULL, 64 * 1024, prio+1, 0, false);
    
    return http_thread != NULL;
}

void close_http(){
    //stop the http thread
    thread_active = false;
    LightSemaphore_Release(&sem, 1);
    threadJoin(http_thread, U64_MAX);
    threadFree(http_thread);

    //empty the queue
    while(!queue_is_empty(&send_queue)){
        request_t req;
        queue_pop(&send_queue, (u8*)&req);
        free(req.url);
        free(req.post_data);
        free(req.usr_data);
    }

    //destroy the queue
    destroy_queue(&send_queue);

    //free all the memory allocated by curl
    curl_global_cleanup();
    //stop the soc service
    socExit();
    //free the soc buffer
    free(soc_buf);
}