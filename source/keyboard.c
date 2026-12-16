#include "keyboard.h"
#include "str_util.h"

//3DS keyboard context
SwkbdState swkbd;
SwkbdButton button;

void start_keyboard(char *text_buf, size_t buf_size){
    //temporary buffer to hold the keyboard input text
    char temp[buf_size];

    //init the keyboard in normal mode
    swkbdInit(&swkbd, SWKBD_TYPE_NORMAL, 2, buf_size);
    //if the given text buffer is not empty set it as initial text
    if(strlen(text_buf) != 0){
        swkbdSetInitialText(&swkbd, text_buf);
    }
    //start the keyboard
    button = swkbdInputText(&swkbd, temp, buf_size);
    //if the confirm button was pressed copy the temporary buffer to the text buffer
    if(button == SWKBD_BUTTON_CONFIRM){
        snprintf(text_buf, buf_size, "%s", temp);
    }
}