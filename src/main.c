#include <raylib.h>
#include <math.h>
#include <stdbool.h>
#include "config.h"
#include "game.h"
#include "input.h"
#include "debug.h"

int main(void) {
    SetConfigFlags(FLAG_WINDOW_HIGHDPI | FLAG_VSYNC_HINT);
    InitWindow(WINDOW_W, WINDOW_H, WINDOW_TITLE);

    Game game = {0};
    if(!GameInit(&game)) {
        CloseWindow();
        return 1;
    }

    DebugInit();

    const float STEP = 1.0f / FPS_TARGET;
    float acc = 0.0f;
    Input in = {0};

    while (!WindowShouldClose()) {
        InputPoll(&in, GetMousePosition());
        GameFrame(&game, &in, GetFrameTime());

        acc += fminf(GetFrameTime(), 0.25f);
        while (acc >= STEP) {
            GameUpdate(&game, &in, STEP);
            InputEndStep(&in);
            acc -= STEP;
        }

        BeginDrawing();
            ClearBackground(BLACK);
            GameDraw(&game, &in);
            DebugDraw(&game);
        EndDrawing();
    }

    DebugUnload();
    CloseWindow();
    return 0;
}
