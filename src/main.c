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
    };

    RenderTexture2D target = LoadRenderTexture(GAME_W, GAME_H);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);
    DebugInit();

    const float STEP = 1.0f / FPS_TARGET;
    float acc = 0.0f;
    Input in = {0};

    while (!WindowShouldClose()) {
        float scale = fminf((float)GetScreenWidth() / GAME_W, (float)GetScreenHeight() / GAME_H);
        float drawW = GAME_W * scale;
        float drawH = GAME_H * scale;
        float offX = (GetScreenWidth() - drawW) / 2;
        float offY = (GetScreenHeight() - drawH) / 2;

        Vector2 mp = GetMousePosition();
        Vector2 mouse = { (mp.x - offX) / scale, (mp.y - offY) / scale };

        InputPoll(&in, mouse);
        GameFrame(&game, &in, GetFrameTime());

        acc += fminf(GetFrameTime(), 0.25f);
        while (acc >= STEP) {
            GameUpdate(&game, &in, STEP);
            InputEndStep(&in);
            acc -= STEP;
        }

        BeginTextureMode(target);
            ClearBackground((Color) {25, 25, 30, 255});
            GameDraw(&game, &in);
        EndTextureMode();
        
        BeginDrawing();
            ClearBackground(BLACK);
            DrawTexturePro(target.texture, (Rectangle){ 0, 0, GAME_W, -GAME_H }, (Rectangle){ offX, offY, drawW, drawH }, (Vector2){ 0, 0 }, 0.0f, WHITE);
            DebugDraw(&game);
        EndDrawing();
    }

    UnloadRenderTexture(target);
    DebugUnload();
    CloseWindow();
    return 0;
}
