#ifndef ROGUELIKE_LEVEL_H
#define ROGUELIKE_LEVEL_H

typedef struct TileLayer {
    int tile_count;
    char *tiles;
} TileLayer;

TileLayer load_level(void);

void unload_level(TileLayer layer);

void draw_level(void);

#endif//ROGUELIKE_LEVEL_H
