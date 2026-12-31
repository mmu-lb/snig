#include "level.h"
#include "config.h"
#include <math.h>
#include <raylib.h>
#include <stdio.h>
#include <errno.h>

void LevelInit(Level *lvl) {
    *lvl = (Level){0};
}

bool LevelLoad(Level *lvl, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) {
        if (errno == ENOENT) { // file does not exist
            LevelInit(lvl);
            if (!LevelSave(lvl, path)) {
                perror("No level file found. Could not save blank file");
                return false;
            }
            TraceLog(LOG_INFO, "No level file found - created blank level.");
            return true;
        } else {
            perror("Could not access level file");
            return false;
        }
    }

    static Level tmp;
    bool ok = true;
    for (int row = 0; ok && row < LEVEL_ROWS; row++) {
      for (int col = 0; ok && col < LEVEL_COLS; col++) {
        if (fscanf(f, "%d", &tmp.grid[row][col]) != 1) ok = false;
        if (ok && col < LEVEL_COLS - 1 && fgetc(f) != ',') ok = false;
      }
    }
    
    fclose(f);
    if (ok) *lvl = tmp;
    return ok;
}

bool LevelSave(const Level *lvl, const char *path) {
    FILE *f = fopen(path, "w");
    if (!f) return false;

    for (int row = 0; row < LEVEL_ROWS; row++) {
        for (int col = 0; col < LEVEL_COLS; col++) {
          fprintf(f, "%d%c", lvl->grid[row][col], col < LEVEL_COLS - 1 ? ',' : '\n');
        }
    }

    bool ok = !ferror(f);
    if (fclose(f) != 0) ok = false;
    return ok;
}

bool LevelSolidAt(const Level *lvl, int tx, int ty) {
    if (tx < 0 || tx >= LEVEL_COLS) return true;    // side walls
    if (ty < 0 || ty >= LEVEL_ROWS) return false;   // open above and below
    return lvl->grid[ty][tx] == TILE_SOLID;
}

bool LevelOverlaps(const Level *lvl, Rectangle r) {
    int x0 = (int)floorf(r.x / TILE_SIZE);
    int x1 = (int)floorf((r.x + r.width  - 0.001f) / TILE_SIZE);
    int y0 = (int)floorf(r.y / TILE_SIZE);
    int y1 = (int)floorf((r.y + r.height - 0.001f) / TILE_SIZE);
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (LevelSolidAt(lvl, x, y)) return true;
    return false;
}

void LevelDraw(const Level *lvl, Rectangle v) {
    TileRange t = LevelTilesInView(v);
    
    for (int row = t.r0; row <= t.r1; row++) {
        for (int col = t.c0; col <= t.c1; col++) {
            if (lvl->grid[row][col] == TILE_SOLID) {
                DrawRectangle(col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE, TILE_SIZE, BLUE);
            }
        }
    }
}

TileRange LevelTilesInView(Rectangle v) {
    TileRange t = {
        .c0 = (int)floorf(v.x / TILE_SIZE),
        .r0 = (int)floorf(v.y / TILE_SIZE),
        .c1 = (int)floorf((v.x + v.width)  / TILE_SIZE),
        .r1 = (int)floorf((v.y + v.height) / TILE_SIZE),
    };

    if (t.c0 < 0) t.c0 = 0;
    if (t.r0 < 0) t.r0 = 0;
    if (t.c1 > LEVEL_COLS - 1) t.c1 = LEVEL_COLS - 1;
    if (t.r1 > LEVEL_ROWS - 1) t.r1 = LEVEL_ROWS - 1;

    return t;
}
