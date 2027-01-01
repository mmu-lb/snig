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

// Recompute how the view sits in the window, and point the camera at it.
static void SyncView(Game *g) {
    g->view = ViewportCompute((float)GetScreenWidth(), (float)GetScreenHeight());
    g->camera.zoom   = g->view.zoom;
    g->camera.offset = (Vector2){ g->view.screen.x, g->view.screen.y };   // where the target appears on screen
    CameraPan(&g->camera, 0, 0, &g->view);                                 // re-clamp after a resize
}

static void Bar(int x, int y, int w, int h) {
    if (w > 0 && h > 0) DrawRectangle(x, y, w, h, BLACK);
}

// Cover everything in the window outside the view. Anything drawn past the view's edge is hidden.
static void DrawBars(Rectangle s) {
    int sw = GetScreenWidth(), sh = GetScreenHeight();
    int x0 = (int)s.x, y0 = (int)s.y;
    int x1 = (int)ceilf(s.x + s.width), y1 = (int)ceilf(s.y + s.height);

    Bar(0,  0,  x0,      sh);     // left
    Bar(x1, 0,  sw - x1, sh);     // right
    Bar(0,  0,  sw,      y0);     // top
    Bar(0,  y1, sw,      sh - y1); // bottom
}

bool GameInit(Game *g) {
    if (!LevelLoad(&g->level, LVL_PATH )) {
        TraceLog(LOG_ERROR, "Failed to load level");
        return false;
    }
    PlayerInit(&g->player, PLAYER_SPAWN);
    CameraInit(&g->camera);
    SyncView(g);
    CameraSnap(&g->camera, CameraFocus(&g->player), &g->view);
    g->editing = false;
    g->showDebug = false;

    return true;
}

void GameFrame(Game *g, const Input *in, float frameDt) {
    SyncView(g);

    if (in->toggleEdit) {
        g->editing = !g->editing;
        if (!g->editing) { // leaving editor mode
            CameraSnap(&g->camera, CameraFocus(&g->player), &g->view);
        }
    }

    if (g->editing) {
        CameraScroll(&g->camera, in->moveX, in->moveY, frameDt, &g->view);
        if (in->panHeld) {
            // mouseDelta is in window pixels; dividing by zoom makes it world units
            CameraPan(&g->camera,
                      in->mouseDelta.x / g->view.zoom * CAMERA_MOUSE_GAIN,
                      in->mouseDelta.y / g->view.zoom * CAMERA_MOUSE_GAIN,
                      &g->view);
        }
        EditorUpdate(&g->level, in, g->camera, CameraView(&g->camera, &g->view), LVL_PATH);
    }

    if (in->toggleDebug) g->showDebug = !g->showDebug;
}

void GameUpdate(Game *g, const Input *in, float dt) {
    if (g->editing) return;
    PlayerUpdate(&g->player, in, &g->level, dt);
    CameraFollow(&g->camera, CameraFocus(&g->player), dt, &g->view);
}

void GameDraw(const Game *g, const Input *in) {
    const Viewport *v = &g->view;

    // Inside BeginMode2D raylib works in physical pixels on a HiDPI window, but everywhere else in
    // logical ones. dpi is 2 on your display and 1 on a normal one.
    float dpi = (float)GetRenderWidth() / fmaxf((float)GetScreenWidth(), 1.0f);

    Camera2D cam = g->camera;                      // logical: used for the mouse and for the view rectangle
    Camera2D drawCam = cam;                        // physical: used only for drawing
    drawCam.zoom   = cam.zoom * dpi;
    drawCam.offset = (Vector2){ cam.offset.x * dpi, cam.offset.y * dpi };

    // snap to whole physical pixels so tile edges don't shimmer
    // (drop this later if your textures look better without it)
    drawCam.target.x = floorf(cam.target.x * drawCam.zoom) / drawCam.zoom;
    drawCam.target.y = floorf(cam.target.y * drawCam.zoom) / drawCam.zoom;
    cam.target = drawCam.target;

    Rectangle view = CameraView(&cam, v);

    DrawRectangleRec(v->screen, (Color) { 25, 25, 30, 255 });

    BeginMode2D(drawCam);
        LevelDraw(&g->level, view);
        PlayerDraw(&g->player);
        if (g->editing) EditorDraw(in, cam, view);
    EndMode2D();

    DrawBars(v->screen);

    if (g->editing) EditorDrawHud();
}
