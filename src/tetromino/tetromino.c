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
static int tshape;
static char t1x, t1y;
static char t2x, t2y;
static char t3x, t3y;
static char t4x, t4y;

static void set_active_tetromino(int shape) {
    t1x = t2x = t3x = t4x = 8;
    t1y = 0;
    t2y = 1;
    t3y = 2;
    t4y = 3;
}

static void draw_current_tetromino(void) {
    DrawRectangle(t1x * 18 + 12, t1y * 18 + 12, 16, 16, BLUE);
    DrawRectangle(t2x * 18 + 12, t2y * 18 + 12, 16, 16, BLUE);
    DrawRectangle(t3x * 18 + 12, t3y * 18 + 12, 16, 16, BLUE);
    DrawRectangle(t4x * 18 + 12, t4y * 18 + 12, 16, 16, BLUE);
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

    set_active_tetromino(0);
}

static void close(void) {
    CloseWindow();
}

static void process_inputs(void) {
    // left most tetromino will always be t1
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT)) {
        if (t1x > 0) {
            t1x--;
            t2x--;
            t3x--;
            t4x--;
            timer = 0;
        }
    }
    // right most tetromino will always be t4
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT)) {
        if (t4x < 15) {
            t1x++;
            t2x++;
            t3x++;
            t4x++;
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
    // T1
    if ( t1y == 31) {
        return true;
    }
    if (field[t1x][t1y + 1] > 0) {
        return true;
    }

    //T2
    if ( t2y == 31) {
        return true;
    }
    if (field[t1x][t2y + 1] > 0) {
        return true;
    }
    
    //T3
    if ( t3y == 31) {
        return true;
    }
    if (field[t3x][t3y + 1] > 0) {
        return true;
    }
    
    //T4
    if ( t4y == 31) {
        return true;
    }
    if (field[t4x][t4y + 1] > 0) {
        return true;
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
    bool complete = false;
    for (int x = 0; x < 16; ++x) {
        complete = (field[x][t1y] > 0 );
    }
    if (complete){ erase_and_shift_line(t1y); }

    for (int x = 0; x < 16; ++x) {
        complete = (field[x][t2y] > 0 );
    }
    if (complete){ erase_and_shift_line(t2y); }
    
    for (int x = 0; x < 16; ++x) {
        complete = (field[x][t3y] > 0 );
    }
    if (complete){ erase_and_shift_line(t3y); }

    for (int x = 0; x < 16; ++x) {
        complete = (field[x][t4y] > 0 );
    }
    if (complete){ erase_and_shift_line(t4y); }
}

static void set_tetromino() {
    field[t1x][t1y] = 1;
    field[t2x][t2y] = 1;
    field[t3x][t3y] = 1;
    field[t4x][t4y] = 1;
    // reset active tetromino position
    quick_fall = false;

    check_completed_lines();

    set_active_tetromino(0);
}

static void step(void) {
    t1y++;
    t2y++;
    t3y++;
    t4y++;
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
                if ( t1y == 0 || t2y == 0 || t3y == 0 || t4y == 0) { end_game(); }
                else { set_tetromino(); }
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
