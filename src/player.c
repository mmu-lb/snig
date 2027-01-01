#include <math.h>
#include <raylib.h>
#include "player.h"
#include "level.h"

static float Approach(float v, float target, float maxDelta) {
    if (v < target) return fminf(v + maxDelta, target);
    if (v > target) return fmaxf(v - maxDelta, target);
    return target;
}

// Two foot sensors; the player stands on whichever surface is higher.
static void ResolveSlopes(Player *p, const Level *lvl, bool wasGround) {
    if (!wasGround && p->vel.y < 0) return;          // rising in the air: never land

    float foot = p->box.y + p->box.height;
    float xs[2] = { p->box.x, p->box.x + p->box.width - 0.01f };
    float best = 0, bestAngle = 0;
    bool found = false;

    for (int i = 0; i < 2; i++) {
        float y, a;
        if (!LevelSurfaceAt(lvl, xs[i], foot, SENSOR_REACH, &y, &a)) continue;
        if (!wasGround && y > foot) continue;        // airborne: land only once the foot reaches it
        if (!found || y < best) { best = y; bestAngle = a; found = true; }
    }
    if (!found) return;                              // no ground: stays airborne

    p->box.y = best - p->box.height;
    p->angle = bestAngle;
    p->onGround = true;
}

void PlayerInit(Player *p, Vector2 pos) {
    *p = (Player) {
        .box = { pos.x, pos.y, PLAYER_W, PLAYER_H },
        .dir = 1
    };
}

void PlayerUpdate(Player *p, const Input *in, const Level *lvl, float dt) {
    bool wasGround = p->onGround;
    bool jumped = false;

    // flip direction if movement is in a different direction
    if (in->moveX > 0) p->dir = 1;
    else if (in->moveX < 0) p->dir = -1;

    if (wasGround) {
        // move along the surface: tangent = (cos a, sin a), normal = (sin a, -cos a)
        float gsp = in->moveX * MOVE;
        p->vel = (Vector2){ cosf(p->angle) * gsp, sinf(p->angle) * gsp };

        if (in->jumpPressed) {                       // jump along the normal
            p->vel.x += sinf(p->angle) * JUMP;
            p->vel.y -= cosf(p->angle) * JUMP;
            jumped = true;
        }
    } else {
        p->vel.x = Approach(p->vel.x, in->moveX * MOVE, AIR_ACCEL * dt);
        p->vel.y += GRAVITY * dt;
        if (p->vel.y > MAX_FALL) p->vel.y = MAX_FALL;
        p->angle = Approach(p->angle, 0, ANGLE_RESET_SPEED * dt);
    }

    // X axis. On the ground the lowest STEP_UP px are ignored, so ramp lips don't snag.
    p->box.x += p->vel.x * dt;
    Rectangle body = p->box;
    if (wasGround) body.height -= STEP_UP;
    if (LevelOverlaps(lvl, body)) {
        if (p->vel.x > 0)
            p->box.x = floorf((p->box.x + p->box.width) / TILE_SIZE) * TILE_SIZE - p->box.width;
        else if (p->vel.x < 0)
            p->box.x = (floorf(p->box.x / TILE_SIZE) + 1) * TILE_SIZE;
        p->vel.x = 0;
    }

    // Y axis. While walking, the sensors place the feet, so only test boxes when airborne.
    p->onGround = false;
    p->box.y += p->vel.y * dt;
    if ((!wasGround || jumped) && LevelOverlaps(lvl, p->box)) {
        if (p->vel.y > 0) {
            p->box.y = floorf((p->box.y + p->box.height) / TILE_SIZE) * TILE_SIZE - p->box.height;
            p->onGround = true;
        } else if (p->vel.y < 0) {
            p->box.y = (floorf(p->box.y / TILE_SIZE) + 1) * TILE_SIZE;
        }
        p->vel.y = 0;
    }

    if (!jumped) ResolveSlopes(p, lvl, wasGround);
}

void PlayerDraw(const Player *p) {
    float cx   = p->box.x + p->box.width / 2;
    float drop = p->onGround ? (p->box.width / 2) * fabsf(tanf(p->angle)) : 0;   // so the sprite doesn't hover
    float fy   = p->box.y + p->box.height + drop;                                 // feet, bottom centre

    Rectangle r = { cx, fy, p->box.width, p->box.height };
    DrawRectanglePro(r, (Vector2){ p->box.width / 2, p->box.height }, p->angle * RAD2DEG, PLAYER_COLOUR);

    Vector2 e = { p->dir * 0.25f * p->box.width, -p->box.height * (2.0f / 3.0f) };   // eye, relative to the feet
    float s = sinf(p->angle), c = cosf(p->angle);
    DrawCircleV((Vector2){ cx + e.x * c - e.y * s, fy + e.x * s + e.y * c }, 1.0f, BLACK);
}

Vector2 PlayerCenter(const Player *p) {
    return (Vector2) { p->box.x + p->box.width / 2, p->box.y + p->box.height / 2 };
}
