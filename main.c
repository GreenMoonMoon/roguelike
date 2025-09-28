#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

static SDL_Texture *texture = NULL;
static int texture_width;
static int texture_height;

bool is_running = true;

static void init(void) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Could not initialize SDL: %s", SDL_GetError());
        return;
    }

    if (!SDL_CreateWindowAndRenderer("Roguelike", 800, 600, SDL_WINDOW_FULLSCREEN, &window, &renderer)) {
        SDL_Log("Could not create window or renderer: %s", SDL_GetError());
        SDL_Quit();
        return;
    }
    
    SDL_Surface *surface = IMG_Load("../assets/tilemap_packed.png");
    texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
}

static void close(void) {
}

void handle_inputs() {
    SDL_Event event;
    while(SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
            is_running = false;
        }
    }
}

static void run(void) {
    // load_level();

    // main loop
    while (is_running) {
        handle_inputs();

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);
        // draw_level();

        SDL_RenderPresent(renderer);
    }

    // unload_level();
}

int main(int argc, const char *argv[]) {
    init();

    run();

    close();

    return 0;
}
