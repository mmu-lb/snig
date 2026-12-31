#ifndef LEVEL_HEADER
#define LEVEL_HEADER

#include <raylib.h>
#include <stdbool.h>
#include "config.h"

#define LEVEL_COLS 128
#define LEVEL_ROWS 64

typedef enum {
  TILE_EMPTY = 0,
  TILE_SOLID = 1
} TileType;

typedef struct {
  int grid[LEVEL_ROWS][LEVEL_COLS];
} Level;

typedef struct {
  int c0;
  int c1;
  int r0;
  int r1;
} TileRange;

void LevelInit(Level *lvl);
bool LevelLoad(Level *lvl, const char *path);
bool LevelSave(const Level *lvl, const char *path);
bool LevelSolidAt(const Level *lvl, int tx, int ty);
bool LevelOverlaps(const Level *lvl, Rectangle r);
void LevelDraw(const Level *lvl, Rectangle view);

TileRange LevelTilesInView(Rectangle view);

#endif
