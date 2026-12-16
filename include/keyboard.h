#pragma once

#include <3ds.h>
#include <string.h>
#include <stdio.h>

/**
 * Launches the 3DS system keyboard and writes the entered text into the given buffer
 * @param text_buf Buffer holding the optional initial text, where the resulting text will be stored
 * @param buf_size Size of the text buffer
 */
void start_keyboard(char *text_buf, size_t buf_size);