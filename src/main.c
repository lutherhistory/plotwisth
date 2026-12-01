#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL_events.h>

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH   800
#define HEIGHT  500

#define HEXCOLOR(c) \
    ((c >> 24) & 0xff), \
    ((c >> 16) & 0xff), \
    ((c >>  8) & 0xff), \
    ((c >>  0) & 0xff)

int main(int argc, char** argv)
{
    if (argc > 1)
    {
	for (int i=1; i < argc; i++)
	{
	    printf("[%i] %s\n", i, argv[i]);
	}
	
	return 0;
    }

    else if (strcmp(argv[0], argv[0]) == 0)
    {
	const char *title      = "Plotwisth";
	char *cwd              = NULL;

	Uint32 subsys          = 0;
	SDL_Window *window     = NULL;
	SDL_Renderer *renderer = NULL;

	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
	    fprintf(stderr, "ERROR: Failed to initialize SDL Video: %s", SDL_GetError());
	    goto defer;
	}
	else
	{
	    subsys |= 1;
	    SDL_Log("SDL2 video subsystem initialized successfully.");

	    cwd = SDL_GetBasePath();
	    SDL_Log("Working Directory: %s", cwd);
	}

	if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
	{
	    fprintf(stderr, "ERROR: Failed to initialize SDL_image (PNG support): %s", IMG_GetError());
	    goto defer;
	}
	else {
	    subsys |= 2;
	    SDL_Log("SDL2_image initialized successfully.");
	}

	if (TTF_Init() < 0)
	{
	    fprintf(stderr, "ERROR: Failed to initialize SDL_ttf: %s", TTF_GetError());
	    goto defer;
	}
	else
	{
	    subsys |= 4;
	    SDL_Log("SDL2_ttf initialized successfully.");
	}

	window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
	if (window == NULL)
	{
	    fprintf(stderr, "ERROR: Failed to create window: %s", SDL_GetError());
	    goto defer;
	}
	else
	{
	    SDL_Log("Window created successfully (%dx%d).", WIDTH, HEIGHT);
	    char icon_path[1024];
	    snprintf(icon_path, sizeof(icon_path), "%sassets/images/icon-512x512.png", cwd);

	    SDL_Surface *icon = IMG_Load(icon_path);
	    if (icon == NULL)
	    {
		fprintf(stderr, "ERROR: Failed to load icon: %s", IMG_GetError());
	    }
	    else
	    {
		SDL_SetWindowIcon(window, icon);
		SDL_Log("Window icon loaded successfully");	
	    }
	    SDL_FreeSurface(icon);
	}
	
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	if (renderer == NULL)
	{
	    fprintf(stderr, "ERROR: Failed to create renderer: %s", SDL_GetError());
	    goto defer;
	}
	else
	{
	    SDL_Log("Accelerated renderer created successfully.");
	}

	// --- Main application loop ---
	bool quit = false;
	SDL_Event event = {};

	SDL_Rect cursor = {
	    .x = 0,
	    .y = 0,
	    .w = 15,
	    .h = 35
	};

	while (!quit)
	{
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

	    SDL_SetRenderDrawColor(renderer, 0x18, 0x18, 0x18, 0xff);
	    SDL_RenderClear(renderer);

	    /* Cursor */
	    {
		SDL_SetRenderDrawColor(renderer, HEXCOLOR(0xffdd33ff));
		SDL_RenderFillRect(renderer, &cursor);
	    }

	    /* Text Edit */
	    {
		
	    }

	    SDL_RenderPresent(renderer);
	}

    defer:
	if (renderer) SDL_DestroyRenderer(renderer);
	if (window) SDL_DestroyWindow(window);

	if (cwd) SDL_free(cwd);

	if (subsys & 4) TTF_Quit();
	if (subsys & 2) IMG_Quit();
	if (subsys & 1) SDL_Quit();

	return 0;
    }
}
