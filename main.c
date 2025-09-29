#include <stdlib.h>
#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "src/level.h"

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

static SDL_Texture *texture = NULL;
static int texture_width;
static int texture_height;

static bool is_running = true;
static TileLayer layer;

static int tile_count = 0;
static int *tile_layer = NULL;
static int tile_layer_width = 0;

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
    
    SDL_Surface *surface = IMG_Load("assets/tilemap_packed.png");
    if (!surface) {
        SDL_Log("Could not load image: %s", SDL_GetError());
    }

    texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture) {
        SDL_Log("Cannot create texture!: %s", SDL_GetError());
    }
    SDL_DestroySurface(surface);

    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    // load map
    layer = load_level();

    // // build tile grid
    // int window_width, window_height;
    // SDL_GetWindowSize(window, &window_width, &window_height);
    // tile_layer_width = window_width / 8 + 1;
    // tile_count = (window_height / 8 + 1) * tile_layer_width;
    // tile_layer = malloc(sizeof(int) * tile_count);

    // for (int i = 0; i < tile_count; ++i) {
    //     tile_layer[i] = rand() % 10;
    // }
}

static void close(void) {
    unload_level(layer);

    free(tile_layer);

    SDL_DestroyTexture(texture);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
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
        SDL_FRect src_rect = {0, 0, 16.0f, 16.0f};
        SDL_FRect dst_rect = {0, 0, 16.0f * 8, 16.0f * 8};
        for (int i = 0; i < tile_count; ++i){
            src_rect.x = (tile_layer[i] % 12) * 16;
            src_rect.y = (tile_layer[i] / 12) * 16;

            dst_rect.x = (i % tile_layer_width) * 16 * 8;
            dst_rect.y = (i / tile_layer_width) * 16 * 8;

            SDL_RenderTexture(renderer, texture, &src_rect, &dst_rect);
        }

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
