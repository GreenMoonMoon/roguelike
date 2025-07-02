#include <stdio.h>
#include "raylib.h"

static void init(void) {
    InitWindow(800, 600, "Sandbox");
    SetTargetFPS(60);


}

static void close(void) {
    CloseWindow();
}

static void run(void) {
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        EndDrawing();
    }
}

int main(int argc, const char *argv[]) {
    init();

    run();

    close();

    return 0;
}
