#include <raylib.h>
#include <math.h>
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
    CameraSnap(&g->camera, PlayerCenter(&g->player));
    g->editing = false;
    g->showDebug = false;
}

void GameFrame(Game *g, const Input *in, float frameDt) {
    if (in->toggleEdit) {
        g->editing = !g->editing;
        if (!g->editing) { // leaving editor mode
            // PlayerInit(&g->player, PLAYER_SPAWN); dont want to reinitialize player
            CameraSnap(&g->camera, PlayerCenter(&g->player));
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
    CameraFollow(&g->camera, PlayerCenter(&g->player), dt);
}

void GameDraw(const Game *g, const Input *in) {
    // need to understand this copy of camera, used for editor mode??

    Camera2D cam = g->camera;
    cam.target.x = floorf(cam.target.x);
    cam.target.y = floorf(cam.target.y);
    
    BeginMode2D(cam);
        LevelDraw(&g->level);
        PlayerDraw(&g->player);
        if (g->editing) EditorDraw(in, cam);
    EndMode2D();

    if (g->editing) EditorDrawHud();
}
