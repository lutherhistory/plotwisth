#include <SDL.h>
#include <SDL_ttf.h>
#include <SDL_image.h>

#include "utils.h"

#define FONTPATH "./assets/fonts/ttf/JetBrainsMonoNL-Regular.ttf"

typedef struct
{
    TTF_Font *font;
    int fontsize;
    int charW, charH;
    SDL_Rect text_rect;
} MyFont;

MyFont *load_my_font(const char *fontpath, int fontsize)
{
    MyFont *mf = SDL_malloc(sizeof(MyFont));
    if (mf == NULL) return NULL;

    mf->font = TTF_OpenFont(fontpath, fontsize);
    if (mf->font == NULL)
    {
	SDL_free(mf);
	return NULL;
    }

    mf->fontsize = fontsize;
    TTF_SizeText(mf->font, "H", &mf->charW, &mf->charH);
    mf->text_rect = (SDL_Rect){ 0 };

    return mf;
}

void close_my_font(MyFont *mf)
{
    if (mf)
    {
	TTF_CloseFont(mf->font);
	SDL_free(mf);
    }
}

void rdr_draw_text(MyFont *mf, SDL_Renderer *renderer, SDL_Surface **surface, SDL_Texture **texture, const char *text, SDL_Color color)
{
    if (*surface == NULL)
    {
	*surface = TTF_RenderText_Solid_Wrapped(mf->font,text, color, 0);

	// TODO: fix another immediately exit code
	if (*surface == NULL)
	{
	    fprintf(stderr, "ERROR: %s\n", TTF_GetError());
	    exit(1);
	}

	mf->text_rect = (SDL_Rect){
	    .x = 0, .y = 0,
	    .w = (*surface)->w, .h = (*surface)->h
	};
    }

    if (*texture == NULL)
    {
	*texture = SDL_CreateTextureFromSurface(renderer, *surface);
    }
    
    if (*texture != NULL)
    {
	SDL_RenderCopy(renderer, *texture, NULL, &mf->text_rect);
    }
}

int main(void)
{
    const char *title = "plotwisth";
    char *buffer = "Hello, World!";
    bool quit = false;

    Uint32 succeed = 0;
    Uint32 wflags = SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_MAXIMIZED;
    Uint32 rflags = SDL_RENDERER_ACCELERATED;

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    SDL_Surface *surface = NULL;
    SDL_Texture *texture = NULL;

    MyFont *mf = NULL;
    SDL_Rect cursor = { 0 };

    // --- Application Setup ---
    /// Subsystem Initializing...
    CHECK_SDL(SDL_Init(SDL_INIT_VIDEO) >= 0 || !(succeed |= 1), SDL_GetError());
    CHECK_SDL(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG || !(succeed |= 2), IMG_GetError());
    CHECK_SDL(TTF_Init() >= 0 || !(succeed |= 4), TTF_GetError());

    /// Window & Renderer Initializing...
    CHECK_SDL((window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, wflags)) != NULL, SDL_GetError());

    CHECK_SDL((surface = IMG_Load("./assets/images/icon/icon-512x512.png")) != NULL, IMG_GetError());
    SDL_SetWindowIcon(window, surface);
    SDL_FreeSurface(surface);
    surface = NULL;
    
    CHECK_SDL((renderer = SDL_CreateRenderer(window, -1, rflags)) != NULL, SDL_GetError());
    
    CHECK_SDL((mf = load_my_font(FONTPATH, 30)) != NULL, TTF_GetError());

    cursor = (SDL_Rect){
	.x = mf->text_rect.x,
	.y = mf->text_rect.y,
	.w = mf->charW,
	.h = mf->charH
    };

    // --- Application Loop ---
    while (!quit)
    {
	SDL_Event event = { 0 };

	while (SDL_PollEvent(&event))
	{
	    switch (event.type)
	    {
	    case SDL_QUIT:
		quit = true;
		break;

	    case SDL_TEXTINPUT:
		break;
	    }
	}

	SDL_SetRenderDrawColor(renderer, HEXCOLOR(BG, 0xff));
	SDL_RenderClear(renderer);

	/* Text Edit */
	{
	    rdr_draw_text(mf, renderer, &surface, &texture, buffer, (SDL_Color){HEXCOLOR(0xffffff, 0xff)});

	    SDL_SetRenderDrawColor(renderer, HEXCOLOR(YELLOW, 0xff));
	    SDL_RenderFillRect(renderer, &cursor);
	}

	SDL_RenderPresent(renderer);
    }

    // --- Application Shutdown ---

defer:
    if (mf) close_my_font(mf);

    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);

    if (succeed & 4) TTF_Quit();
    if (succeed & 2) IMG_Quit();
    if (succeed & 1) SDL_Quit();

    // NOTE: Exit status
    // 0     no problem
    // 1     minor issue
    // 2     critical error or bug
    return 0;
}
