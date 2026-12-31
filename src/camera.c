#include "camera.h"
#include "config.h"
#include "level.h"
#include <math.h>
#include <raylib.h>
#include <raymath.h>

static Vector2 DesiredTarget(Vector2 focus) {
  return (Vector2) {
    Clamp(focus.x - GAME_W / 2.0f, 0, LEVEL_COLS * TILE_SIZE - GAME_W),
    Clamp(focus.y - GAME_H / 2.0f, 0, LEVEL_ROWS * TILE_SIZE - GAME_H),
  };
}

void CameraInit(Camera2D *c) {
  *c = (Camera2D) { .zoom = CAMERA_DEFAULT_ZOOM};
}

void CameraScroll(Camera2D *c, float dx, float dy, float dt) {  // dx & dy are 1 || -1, i.e. directions
  CameraPan(c, dx * CAMERA_SPEED * dt, dy * CAMERA_SPEED * dt);
}

void CameraPan(Camera2D *c, float dx, float dy) { // dx & dy in pixels
  c->target.x += dx;
  c->target.y += dy;
  
  c->target.x = Clamp(c->target.x, 0, LEVEL_COLS * TILE_SIZE - GAME_W);
  c->target.y = Clamp(c->target.y, 0, LEVEL_ROWS * TILE_SIZE - GAME_H);
}

void CameraSnap(Camera2D *c, Vector2 focus) {
  c->target = DesiredTarget(focus);
}

void CameraFollow(Camera2D *c, Vector2 focus, float dt) {
  Vector2 want = DesiredTarget(focus);
  float t = 1.0f - expf(-CAMERA_FOLLOW_SPEED * dt);

  c->target.x += (want.x - c->target.x) * t;
  c->target.y += (want.y - c->target.y) * t;  
}

Rectangle CameraView(const Camera2D *c) {
  return (Rectangle) {c->target.x, c->target.y, GAME_W / c->zoom, GAME_H / c->zoom};
}
