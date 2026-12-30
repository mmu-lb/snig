#include "camera.h"
#include "config.h"
#include "level.h"
#include <raylib.h>
#include <raymath.h>

void CameraInit(Camera2D *c) {
  *c = (Camera2D) { .zoom = CAMERA_DEFAULT_ZOOM};
}

void CameraScroll(Camera2D *c, float dx, float dy, float dt) {
  c->target.x += dx * CAMERA_SPEED * dt;
  c->target.y += dy * CAMERA_SPEED * dt;
  
  c->target.x = Clamp(c->target.x, 0, LEVEL_COLS * TILE_SIZE - GAME_W);
  c->target.y = Clamp(c->target.y, 0, LEVEL_ROWS * TILE_SIZE - GAME_H);
}
