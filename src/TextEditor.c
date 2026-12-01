#include "TextEditor.h"

#include <SDL2/SDL_ttf.h>

typedef struct TextEditor
{
    /// Dynamic Memory Allocator
    char *buf_text;
    size_t capacity;
    size_t size;

    /// Graphic Contents
    SDL_Rect buf_space;
    SDL_Rect cursor;
    TTF_Font *font;

} TextEditor;

TextEditor *new_TextEditor()
{
    

    return NULL;
}

void free_TextEditor(TextEditor *textEditor)
{
    
}

