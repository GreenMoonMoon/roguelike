#include <stdio.h>
#include "raylib.h"

typedef enum TetroShape {
    TS_LINE,
    TS_L,
    TS_J,
    TS_S,
    TS_Z,
    TS_CUBE,
} TetroShape;

typedef struct Coordinate {
    int x, y;
} Coordinate;

static void draw_tetromino(TetroShape shape, Coordinate coordinate, char rotation) {
   switch (shape) {
    case TS_LINE:
        break;
    case TS_L:
        break;
    case TS_J:
        break;
    case TS_S:
        break;
    case TS_Z:
        break;
    case TS_CUBE:
        break;
   }
}

static void init(void) {
    InitWindow(800, 600, "Tetromino");
    SetTargetFPS(60);
}

static void close(void) {
    CloseWindow();
}

static void run(void) {
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangleLines(10, 10, 400, 580, BLACK);
        DrawRectangleLines(420, 10, 140, 140, BLACK);
        
        //TEST draw tetromino
        DrawRectangle(12, 12, 50, 200, RED);

        EndDrawing();
    }
}

int main(int argc, const char *argv[]) {
    init();

    run();

    close();

    return 0;
}
