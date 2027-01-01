#ifndef GAME_HEADER
#define GAME_HEADER

#include <raylib.h>
#include <stdbool.h>
#include "level.h"
#include "player.h"
#include "input.h"
#include "camera.h"

typedef struct {
  Level    level;
  Player   player;
  Camera2D camera;
  Viewport view;
  bool     editing;
  bool     showDebug;
} Game;

bool GameInit(Game *game);
void GameFrame(Game *game, const Input *in, float frameDt);
void GameUpdate(Game *game, const Input *in, float dt);
void GameDraw(const Game *g, const Input *in);

#endif
