#ifndef LEVEL_HEADER
#define LEVEL_HEADER

#include <raylib.h>
#include <stdbool.h>
#include "config.h"

#define LEVEL_COLS 128
#define LEVEL_ROWS 64

typedef enum {
  TILE_EMPTY = 0,
  TILE_FLAT  = 1,
  TILE_SLOPE = 2
} TileType;

typedef struct {
  TileType tileType;
  bool flipX;           // mirror left-right
  bool flipY;           // mirror up-down (solid is above the surface)
  float x1, y1, x2, y2; // 0..1 tile units, the slope "/" as two points. Origin bottom-left, y up.
} Tile;

typedef struct {
  Tile grid[LEVEL_ROWS][LEVEL_COLS];
} Level;

typedef struct {
  int c0, c1, r0, r1;
} TileRange;

void LevelInit(Level *lvl);
bool LevelLoad(Level *lvl, const char *path);
bool LevelSave(const Level *lvl, const char *path);
bool LevelSolidAt(const Level *lvl, int tx, int ty);
bool LevelOverlaps(const Level *lvl, Rectangle r);
void LevelDraw(const Level *lvl, Rectangle view);
void LevelDrawTile(const Tile *tile, int x, int y, Color c);
bool LevelSurfaceAt(const Level *lvl, float x, float footY, float reach, float *outY, float *outAngle);

TileRange LevelTilesInView(Rectangle view);

#endif
