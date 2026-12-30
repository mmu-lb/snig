#include <raylib.h>
#include "input.h"
#include "player.h"
#include "game.h"
#include "editor.h"
#include "camera.h"

#define LVL_PATH "./src/level-1.lvl"

void GameInit(Game *g) {
    if (!LevelLoad(&g->level, LVL_PATH )) TraceLog(LOG_ERROR, "Failed to load level");
    PlayerInit(&g->player, PLAYER_SPAWN);
    CameraInit(&g->camera);
    g->editing = false;
    g->showDebug = false;
}

void GameFrame(Game *g, const Input *in, float frameDt) {
    if (in->toggleEdit) {
        g->editing = !g->editing;
        if (!g->editing) {
            PlayerInit(&g->player, PLAYER_SPAWN);
            CameraInit(&g->camera);
        }
    }

    if (g->editing) {
        CameraScroll(&g->camera, in->moveX, in->moveY, frameDt);
        EditorUpdate(&g->level, in, g->camera, LVL_PATH);
    }

    if (in->toggleDebug) g->showDebug = !g->showDebug;
}

void GameUpdate(Game *g, const Input *in, float dt) {
    if (g->editing) return;
    PlayerUpdate(&g->player, in, &g->level, dt);
}

void GameDraw(const Game *g, const Input *in) {
    BeginMode2D(g->camera);
        LevelDraw(&g->level);
        PlayerDraw(&g->player);
        if (g->editing) EditorDraw(in, g->camera);
    EndMode2D();

    if (g->editing) EditorDrawHud();
}
