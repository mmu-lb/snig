#include <raylib.h>
#include <math.h>
#include <stdbool.h>
#include "config.h"
#include "input.h"
#include "player.h"
#include "game.h"
#include "editor.h"
#include "camera.h"

#define LVL_PATH "./levels/level-1.lvl"

// a focus point above and ahead of the player for the camera to center on
static Vector2 CameraFocus(const Player *p) {
    Vector2 c = PlayerCenter(p);
    return (Vector2) { c.x + p->dir * GAME_W / CAMERA_FOCUS_FWD, c.y - GAME_H / CAMERA_FOCUS_UP };
}


bool GameInit(Game *g) {
    if (!LevelLoad(&g->level, LVL_PATH )) {
        TraceLog(LOG_ERROR, "Failed to load level");
        return false;
    }
    PlayerInit(&g->player, PLAYER_SPAWN);
    CameraInit(&g->camera);
    CameraSnap(&g->camera, CameraFocus(&g->player));
    g->editing = false;
    g->showDebug = false;

    return true;
}

void GameFrame(Game *g, const Input *in, float frameDt) {
    if (in->toggleEdit) {
        g->editing = !g->editing;
        if (!g->editing) { // leaving editor mode
            // PlayerInit(&g->player, PLAYER_SPAWN); dont want to reinitialize player
            CameraSnap(&g->camera, CameraFocus(&g->player));
        }
    }

    if (g->editing) {
        CameraScroll(&g->camera, in->moveX, in->moveY, frameDt);
        if (in->panHeld) {
            CameraPan(&g->camera, in->mouseDelta.x * CAMERA_MOUSE_GAIN, in->mouseDelta.y * CAMERA_MOUSE_GAIN);
        }
        EditorUpdate(&g->level, in, g->camera, LVL_PATH);
    }

    if (in->toggleDebug) g->showDebug = !g->showDebug;
}

void GameUpdate(Game *g, const Input *in, float dt) {
    if (g->editing) return;
    PlayerUpdate(&g->player, in, &g->level, dt);
    CameraFollow(&g->camera, CameraFocus(&g->player), dt);
}

void GameDraw(const Game *g, const Input *in) {
    Camera2D cam = g->camera;
    cam.target.x = floorf(cam.target.x);
    cam.target.y = floorf(cam.target.y);
    Rectangle view = CameraView(&cam);
    
    BeginMode2D(cam);
        LevelDraw(&g->level, view);
        PlayerDraw(&g->player);
        if (g->editing) EditorDraw(in, cam, view);
    EndMode2D();

    if (g->editing) EditorDrawHud();
}
