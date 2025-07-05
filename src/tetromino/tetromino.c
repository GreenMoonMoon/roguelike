#include <stdio.h>
#include "raylib.h"
#include "rlgl.h"

typedef enum Shape {
    SHAPE_LINE,
    SHAPE_L,
    SHAPE_J,
    SHAPE_S,
    SHAPE_Z,
    SHAPE_CUBE,
} Shape;

static unsigned int normal_step;
const unsigned int fast_step = 15;
static float timer; 
static bool quick_fall;

// field of square
static char field[16][32];
struct {
    struct Coordinate {
        char x, y;
    } blocks[4];
    char min, max;
    Shape shape;
} active_tetromino;

static void build_active_tetromino(const Shape shape) {
    active_tetromino.shape = shape;
    switch(shape) {
        case SHAPE_LINE:
            active_tetromino.blocks[0] = (struct Coordinate){8, 0}; break;
            active_tetromino.blocks[1] = (struct Coordinate){8, 1}; break;
            active_tetromino.blocks[2] = (struct Coordinate){8, 2}; break;
            active_tetromino.blocks[3] = (struct Coordinate){8, 3}; break;
            active_tetromino.min = active_tetromino.max = 8;
        case SHAPE_L:
            active_tetromino.blocks[0] = (struct Coordinate){8, 0}; break;
            active_tetromino.blocks[1] = (struct Coordinate){8, 1}; break;
            active_tetromino.blocks[2] = (struct Coordinate){8, 2}; break;
            active_tetromino.blocks[3] = (struct Coordinate){9, 2}; break;
            active_tetromino.min = 8;
            active_tetromino.max = 9;
        case SHAPE_J:
            active_tetromino.blocks[0] = (struct Coordinate){8, 0}; break;
            active_tetromino.blocks[1] = (struct Coordinate){8, 1}; break;
            active_tetromino.blocks[2] = (struct Coordinate){8, 2}; break;
            active_tetromino.blocks[3] = (struct Coordinate){7, 2}; break;
            active_tetromino.min = 7;
            active_tetromino.max = 8;
        case SHAPE_S:
            active_tetromino.blocks[0] = (struct Coordinate){8, 0}; break;
            active_tetromino.blocks[1] = (struct Coordinate){9, 0}; break;
            active_tetromino.blocks[2] = (struct Coordinate){8, 1}; break;
            active_tetromino.blocks[3] = (struct Coordinate){7, 1}; break;
            active_tetromino.min = 7;
            active_tetromino.max = 9;
        case SHAPE_Z:
            active_tetromino.blocks[0] = (struct Coordinate){7, 0}; break;
            active_tetromino.blocks[1] = (struct Coordinate){8, 0}; break;
            active_tetromino.blocks[2] = (struct Coordinate){8, 1}; break;
            active_tetromino.blocks[3] = (struct Coordinate){9, 1}; break;
            active_tetromino.min = 7;
            active_tetromino.max = 9;
        case SHAPE_CUBE:
            active_tetromino.blocks[0] = (struct Coordinate){8, 0}; break;
            active_tetromino.blocks[1] = (struct Coordinate){9, 0}; break;
            active_tetromino.blocks[2] = (struct Coordinate){8, 1}; break;
            active_tetromino.blocks[3] = (struct Coordinate){9, 1}; break;
            active_tetromino.min = 8;
            active_tetromino.max = 9;
    }
}

static void rotate_active_tetromino_left(void) {}

static void rotate_active_tetromino_right(void) {}

static void draw_current_tetromino(void) {
    DrawRectangle(active_tetromino.blocks[0].x * 18 + 12, active_tetromino.blocks[0].y * 18 + 12, 16, 16, BLUE);
    DrawRectangle(active_tetromino.blocks[1].x * 18 + 12, active_tetromino.blocks[1].y * 18 + 12, 16, 16, BLUE);
    DrawRectangle(active_tetromino.blocks[2].x * 18 + 12, active_tetromino.blocks[2].y * 18 + 12, 16, 16, BLUE);
    DrawRectangle(active_tetromino.blocks[3].x * 18 + 12, active_tetromino.blocks[3].y * 18 + 12, 16, 16, BLUE);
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

    build_active_tetromino(GetRandomValue(0, 7));
}

static void close(void) {
    CloseWindow();
}

static void process_inputs(void) {
    // left most tetromino will always be t1
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT)) {
        if (active_tetromino.min > 0) {
            active_tetromino.blocks[0].x--;
            active_tetromino.blocks[1].x--;
            active_tetromino.blocks[2].x--;
            active_tetromino.blocks[3].x--;
            active_tetromino.min--;
            active_tetromino.max--;
            timer = 0;
        }
    }
    // right most tetromino will always be t4
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT)) {
        if (active_tetromino.max < 15) {
            active_tetromino.blocks[0].x++;
            active_tetromino.blocks[1].x++;
            active_tetromino.blocks[2].x++;
            active_tetromino.blocks[3].x++;
            active_tetromino.min++;
            active_tetromino.max++;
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

static void erase_and_shift_line(const char line) {
    for (int y = line; y > 1; --y) {
        for (int x = 0; x < 15; ++x) {
            field[x][y] = field[x][y - 1];
        }
    }
}

static void check_completed_lines(void) {
    bool complete = true;
    for (int t = 0; t < 4; ++t) {
        for (int x = 0; x < 16; ++x) {
            complete = (field[x][active_tetromino.blocks[t].y] > 0 );
        }
    }
}

static void set_tetromino(void) {
    field[active_tetromino.blocks[0].x][active_tetromino.blocks[0].y] = 1;
    field[active_tetromino.blocks[1].x][active_tetromino.blocks[1].y] = 1;
    field[active_tetromino.blocks[2].x][active_tetromino.blocks[2].y] = 1;
    field[active_tetromino.blocks[3].x][active_tetromino.blocks[3].y] = 1;
    // reset active tetromino position
    quick_fall = false;

    //check_completed_lines();

    build_active_tetromino(GetRandomValue(0, 7));
}

static void step(void) {
    active_tetromino.blocks[0].y++;
    active_tetromino.blocks[1].y++;
    active_tetromino.blocks[2].y++;
    active_tetromino.blocks[3].y++;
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
