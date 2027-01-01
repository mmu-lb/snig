#include "camera.h"
#include "config.h"
#include "level.h"
#include <math.h>
#include <raylib.h>
#include <raymath.h>

Viewport ViewportCompute(float sw, float sh) {
    if (sw < 1) sw = 1;                              // minimised window
    if (sh < 1) sh = 1;

    float aspect = sw / sh;
    float a = Clamp(aspect, VIEW_MIN_ASPECT, VIEW_MAX_ASPECT);

    float drawW, drawH;
    if (aspect > a) { drawH = sh; drawW = sh * a; }  // too wide: bars left and right
    else            { drawW = sw; drawH = sw / a; }  // fits, or too narrow: bars top and bottom

    return (Viewport){
        .zoom   = drawH / GAME_H,
        .viewW  = GAME_H * a,
        .screen = { floorf((sw - drawW) / 2), floorf((sh - drawH) / 2), drawW, drawH },
    };
}

static Vector2 DesiredTarget(Vector2 focus, const Viewport *v) {
  return (Vector2) {
    Clamp(focus.x - v->viewW / 2.0f, 0, LEVEL_COLS * TILE_SIZE - v->viewW),
    Clamp(focus.y - GAME_H / 2.0f,   0, LEVEL_ROWS * TILE_SIZE - GAME_H),
  };
}

void CameraInit(Camera2D *c) {
  *c = (Camera2D) { .zoom = CAMERA_DEFAULT_ZOOM };
}

void CameraScroll(Camera2D *c, float dx, float dy, float dt, const Viewport *v) {  // dx & dy are 1 || -1
  CameraPan(c, dx * CAMERA_SPEED * dt, dy * CAMERA_SPEED * dt, v);
}

void CameraPan(Camera2D *c, float dx, float dy, const Viewport *v) {  // dx & dy in world units
  c->target.x += dx;
  c->target.y += dy;

  c->target.x = Clamp(c->target.x, 0, LEVEL_COLS * TILE_SIZE - v->viewW);
  c->target.y = Clamp(c->target.y, 0, LEVEL_ROWS * TILE_SIZE - GAME_H);
}

void CameraSnap(Camera2D *c, Vector2 focus, const Viewport *v) {
  c->target = DesiredTarget(focus, v);
}

void CameraFollow(Camera2D *c, Vector2 focus, float dt, const Viewport *v) {
  Vector2 want = DesiredTarget(focus, v);
  float t = 1.0f - expf(-CAMERA_FOLLOW_SPEED * dt);

  c->target.x += (want.x - c->target.x) * t;
  c->target.y += (want.y - c->target.y) * t;
}

// The visible part of the world, in world units.
Rectangle CameraView(const Camera2D *c, const Viewport *v) {
  return (Rectangle) { c->target.x, c->target.y, v->viewW, GAME_H };
}
