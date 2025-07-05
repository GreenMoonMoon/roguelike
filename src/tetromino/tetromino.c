#include <stdio.h>
#include "raylib.h"

typedef enum Shape {
    SHAPE_I = 0,
    SHAPE_L,
    SHAPE_J,
    SHAPE_S,
    SHAPE_Z,
    SHAPE_T,
    SHAPE_O,

    SHAPE_COUNT,
} Shape;

// Game state
unsigned int normal_step;
const unsigned int fast_step = 15;
float timer; 
int rotation_count;
bool quick_fall;


const char shapes[][4] = {

};

char stage[STAGE_WIDTH][STAGE_HEIGTH];
Shape active_tetromino_shape;
Shape stored_tetromino_shape;

void rotate_active_tetromino_right(void) {

}

void rotate_active_tetromino_left(void) {

}

void draw_active_tetromino(void) {

}

void draw_stage(void) {

}

void store_active_tetromino(void) {

}

void process_inputs(void) {
    // left most tetromino will always be t1
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT)) {

    }
    // right most tetromino will always be t4
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT)) {

    }
    if (IsKeyPressed(KEY_DOWN)) {
        quick_fall = true; // set to false once the tetromino is settled
    }
    if (IsKeyPressed(KEY_UP)) {
        store_active_tetromino();
    }
}

bool check_collisions(void) {
    for (int t = 0; t < 4; ++t) {
        if ( active_tetromino.blocks[t].y == 31) {
            return true;
        }
        if (field[active_tetromino.blocks[t].x][active_tetromino.blocks[t].y + 1] > 0) {
            return true;
        }
    }

    return false;
}

void check_completed_lines(void) {

}

void set_tetromino(void) {

}

void step(void) {

}

void start_game(void) {

}

void end_game(void) {

}

void init(void) {
    InitWindow(800, 600, "Tetromino");
    SetTargetFPS(60);

    start_game();
}

void close(void) {
    CloseWindow();
}

void run(void) {
    while (!WindowShouldClose()) {
        process_inputs();
    
        timer += GetFrameTime();
        unsigned int step_length = quick_fall ? fast_step : normal_step;
        if (timer >= step_length * 0.001f) {
            timer = 0;
            if( check_collisions()) {
                set_tetromino();
            }
            else { step(); }
        }


        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangleLines(10, 10, 291, 579, BLACK);
        DrawRectangleLines(420, 10, 140, 140, BLACK);

        draw_active_tetromino();
        draw_stage();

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
