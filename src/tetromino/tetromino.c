#include <stdio.h>
#include "raylib.h"
#include "rlgl.h"

typedef enum TetroShape {
    TS_LINE,
    TS_L,
    TS_J,
    TS_S,
    TS_Z,
    TS_CUBE,
} TetroShape;

static unsigned int normal_step;
const unsigned int fast_step = 15;
static float timer; 
static bool quick_fall;

// field of square
static char field[16][32];
static char cx, cy;

static void draw_current_tetromino(void) {
    DrawRectangle(cx * 18 + 12, cy * 18 + 12, 16, 16, BLUE);
}

static void draw_field(void) {
    for (int y = 0; y < 32; ++y) {
        for (int x = 0; x < 16; ++x) {
            if(field[x][y] == 0) { continue; }
            DrawRectangle(x * 18 + 12, y * 18 + 12, 16, 16, RED);
        }
    }
}

static void init(void) {
    InitWindow(800, 600, "Tetromino");
    SetTargetFPS(60);

    normal_step = 500;
    timer = 0.0f;
    quick_fall = false;

    cx = 8;
    cy = 0;
}

static void close(void) {
    CloseWindow();
}

static void process_inputs(void) {
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT)) {
        if (cx > 0) {
            cx -= 1;
            timer = 0;
        }
    }
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT)) {
        if (cx < 15) {
            cx += 1;
            timer = 0;
        }
    }

    if (IsKeyPressed(KEY_DOWN)) {
        quick_fall = true; // set to false once the tetromino is settled
    }
    if (IsKeyPressed(KEY_UP)) {
        // store/switch tetromino
    }

    // const int key = GetKeyPressed();
    // if (key) { TraceLog(LOG_INFO, "k:%d\n" , key); }
}

static bool check_collisions(void) {
    if ( cy == 31) {
        return true;
    }

    if (field[cx][cy + 1] > 0) {
        return true;
    }

    return false;
}

static void set_tetromino() {
    field[cx][cy] = 1;
    // reset active tetromino position
    cx = 8;
    cy = 0;
    quick_fall = false;
}

static void step(void) {
    cy++;
}

static void start_game(void) {

}

static void end_game(void) {
    TraceLog(LOG_INFO, "Game Over!");
}

static void run(void) {
    while (!WindowShouldClose()) {
        process_inputs();
    
        timer += GetFrameTime();
        unsigned int step_length = quick_fall ? fast_step : normal_step;
        if (timer >= step_length * 0.001f) {
            timer = 0;
            if( check_collisions()) {
                if ( cy == 0 ) { end_game(); }
                set_tetromino();
            }
            else { step(); }
        }


        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangleLines(10, 10, 291, 579, BLACK);
        DrawRectangleLines(420, 10, 140, 140, BLACK);

        draw_current_tetromino();
        draw_field();

        DrawFPS(602, 12);

        EndDrawing();
    }
}

int main(int argc, const char *argv[]) {
    init();

    run();

    close();

    return 0;
}
