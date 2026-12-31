#include <math.h>
#include <raylib.h>
#include "player.h"
#include "level.h"

void PlayerInit(Player *p, Vector2 pos) {
  *p = (Player) {
    .box = { pos.x, pos.y, PLAYER_W, PLAYER_H},
    .dir = 1
  };
}

void PlayerUpdate(Player *p, const Input *in, const Level *lvl, float dt) {
    p->vel.x = in->moveX * MOVE;
    p->vel.y += GRAVITY * dt;
    if (p->vel.y > MAX_FALL) p->vel.y = MAX_FALL;

    if (in->jumpPressed && p->onGround) p->vel.y = -JUMP;

    // flip direction if movement is in diferent direction
    if (in->moveX > 0) {
        p->dir = 1;
    } else if (in->moveX < 0) {
        p->dir = -1;
    }

    // X axis
    p->box.x += p->vel.x * dt;
    if (LevelOverlaps(lvl, p->box)) {
        if (p->vel.x > 0)
            p->box.x = floorf((p->box.x + p->box.width) / TILE_SIZE) * TILE_SIZE - p->box.width;
        else if (p->vel.x < 0)
            p->box.x = (floorf(p->box.x / TILE_SIZE) + 1) * TILE_SIZE;
        p->vel.x = 0;
    }

    // Y axis
    p->onGround = false;
    p->box.y += p->vel.y * dt;
    if (LevelOverlaps(lvl, p->box)) {
        if (p->vel.y > 0) {
            p->box.y = floorf((p->box.y + p->box.height) / TILE_SIZE) * TILE_SIZE - p->box.height;
            p->onGround = true;
        } else if (p->vel.y < 0) {
            p->box.y = (floorf(p->box.y / TILE_SIZE) + 1) * TILE_SIZE;
        }
        p->vel.y = 0;
    }
}

void PlayerDraw(const Player *p) {
    DrawRectangle((int)p->box.x, (int)p->box.y, (int)p->box.width, (int)p->box.height, PLAYER_COLOUR);
    DrawCircle(p->box.x + p->box.width / 2 + p->dir * 0.25 * p->box.width, p->box.y + p->box.height / 3, 1.0f, BLACK);
}

Vector2 PlayerCenter(const Player *p) {
    return (Vector2) { p->box.x + p->box.width / 2, p->box.y + p->box.height / 2};
}
