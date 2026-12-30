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
#include <stdlib.h>
#include <string.h>

/**
 * Initialize the HTTP handler.
 * @param usr_data Whether or not user data needs to be saved in the requests.
 * @return True if initialization succeeded, false otherwise.
 */
bool init_http(bool usr_data);
/**
 * Stop the HTTP handler.
 */
void close_http();
/**
 * Send an HTTP request.
 * @param url The URL to which the request gets sent.
 * @param post_data The POST data to be sent with the request, can be NULL if there isn't any.
 * @param usr_data The usr_data to be returned in the callback, can be NULL if there isn't any.
 * @param callback The callback to be called when the request is completed.
 * @return True if the request was successfully queued, false otherwise.
 */
bool send_http_request(const char *url, const char *post_data, void *usr_data,
    void (*callback)(long http_code, const char *data, size_t size, const char *error, void *usr_data));