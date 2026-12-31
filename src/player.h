#ifndef PLAYER_HEADER
#define PLAYER_HEADER

#define PLAYER_W      12
#define PLAYER_H      20
#define PLAYER_COLOUR RED
#define PLAYER_SPAWN  ((Vector2){ 600, 600 })

#define MOVE     120.0f
#define JUMP     340.0f
#define MAX_FALL 400.0f

#include <raylib.h>
#include <stdbool.h>
#include "level.h"
#include "config.h"
#include "input.h"

typedef struct {
  Rectangle box;
  Vector2   vel;
  int      dir; // direction facing, 1 || -1
  bool      onGround;
} Player;

void PlayerInit(Player *p, Vector2 pos);
void PlayerUpdate(Player *p, const Input *in, const Level *lvl, float dt);
void PlayerDraw(const Player *p);
Vector2 PlayerCenter(const Player *p);

#endif
