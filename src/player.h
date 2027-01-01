#ifndef PLAYER_HEADER
#define PLAYER_HEADER

#define PLAYER_W      12
#define PLAYER_H      20
#define PLAYER_COLOUR RED
#define PLAYER_SPAWN  ((Vector2){ 600, 600 })

#define MOVE     120.0f
#define JUMP     340.0f
#define MAX_FALL 400.0f

#define AIR_ACCEL         500.0f   // px/s^2, how fast air speed changes
#define ANGLE_RESET_SPEED 5.0f     // rad/s, how fast the player straightens up in the air
#define STEP_UP           8.0f     // ledges and ramp lips up to this high are walked over
#define SENSOR_REACH      8.0f     // how far from the feet we look for ground (must exceed MAX_FALL/60)

#include <raylib.h>
#include <stdbool.h>
#include "level.h"
#include "config.h"
#include "input.h"

typedef struct {
  Rectangle box;
  Vector2   vel;
  int       dir;      // direction facing, 1 || -1
  bool      onGround;
  float     angle;    // radians, angle of the surface underfoot (0 = flat)
} Player;

void PlayerInit(Player *p, Vector2 pos);
void PlayerUpdate(Player *p, const Input *in, const Level *lvl, float dt);
void PlayerDraw(const Player *p);
Vector2 PlayerCenter(const Player *p);

#endif
