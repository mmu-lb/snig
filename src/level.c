#include "level.h"
#include "config.h"
#include <math.h>
#include <raylib.h>
#include <stdio.h>
#include <errno.h>

static bool TileValid(const Tile *t) {
    float v[4] = { t->x1, t->y1, t->x2, t->y2 };
    for (int i = 0; i < 4; i++)
        if (!(v[i] >= 0 && v[i] <= 1)) return false;     // also rejects NaN
    return t->x1 <= t->x2 && t->y1 <= t->y2;             // canonical "/" only
}

static bool ReadTile(FILE *f, Tile *t) {
    int type;
    if (fscanf(f, "%d", &type) != 1 || type < TILE_EMPTY || type > TILE_SLOPE) return false;

    *t = (Tile){ .tileType = (TileType)type };
    if (type < TILE_SLOPE) return true;                  // empty and flat have no extra fields

    int flags;
    if (fscanf(f, ":%f:%f:%f:%f:%d", &t->x1, &t->y1, &t->x2, &t->y2, &flags) != 5) return false;
    if (flags < 0 || flags > 3) return false;
    t->flipX = flags & 1;
    t->flipY = (flags & 2) != 0;
    return TileValid(t);
}

// Surface height (0..1 of a tile) at position t (0..1) across the tile, or -1 if no surface there.
// angle: radians, 0 = flat, negative = rises to the right.
static float TileHeightAt(const Tile *tile, float t, float *angle) {
    *angle = 0;
    if (tile->tileType == TILE_FLAT) return 1;
    if (tile->tileType != TILE_SLOPE) return -1;

    if (tile->flipX) t = 1.0f - t;

    float h;
    if (t <= tile->x1)      h = tile->y1;                // flat to the left of the left point
    else if (t >= tile->x2) h = tile->y2;                // flat to the right of the right point
    else {
        float s = (tile->y2 - tile->y1) / (tile->x2 - tile->x1);   // safe: x1 < t < x2 here
        h = tile->y1 + s * (t - tile->x1);
        *angle = -atanf(s);
    }

    if (tile->flipX) *angle = -*angle;
    return h > 0 ? h : -1;
}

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
        if (!ReadTile(f, &tmp.grid[row][col])) ok = false;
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
            const Tile *t = &lvl->grid[row][col];
            fprintf(f, "%d", (int)t->tileType);
            if (t->tileType >= TILE_SLOPE)
                fprintf(f, ":%g:%g:%g:%g:%d", t->x1, t->y1, t->x2, t->y2,
                        (t->flipX ? 1 : 0) | (t->flipY ? 2 : 0));
            fputc(col < LEVEL_COLS - 1 ? ',' : '\n', f);
        }
    }

    bool ok = !ferror(f);
    if (fclose(f) != 0) ok = false;
    return ok;
}

bool LevelSolidAt(const Level *lvl, int tx, int ty) {
    if (tx < 0 || tx >= LEVEL_COLS) return true;    // side walls
    if (ty < 0 || ty >= LEVEL_ROWS) return false;   // open above and below
    return lvl->grid[ty][tx].tileType == TILE_FLAT; // slopes are handled by LevelSurfaceAt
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

// Draws one tile column by column, so what you see matches the collision exactly.
void LevelDrawTile(const Tile *tile, int x, int y, Color c) {
    if (tile->tileType == TILE_FLAT) {
        DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, c);
        return;
    }
    for (int i = 0; i < TILE_SIZE; i++) {
        float a;
        float h = TileHeightAt(tile, (i + 0.5f) / TILE_SIZE, &a);
        int ih = (int)roundf(h * TILE_SIZE);
        if (ih > 0) DrawRectangle(x + i, tile->flipY ? y : y + TILE_SIZE - ih, 1, ih, c);
    }
}

// Finds the highest floor surface in the column of x, within `reach` px of footY.
bool LevelSurfaceAt(const Level *lvl, float x, float footY, float reach, float *outY, float *outAngle) {
    int col = (int)floorf(x / TILE_SIZE);
    if (col < 0 || col >= LEVEL_COLS) return false;

    int footRow = (int)floorf(footY / TILE_SIZE);
    float t = (x - col * TILE_SIZE) / TILE_SIZE;     // 0..1 across the tile
    bool found = false;

    for (int row = footRow - 1; row <= footRow + 1; row++) {
        if (row < 0 || row >= LEVEL_ROWS) continue;

        const Tile *tile = &lvl->grid[row][col];
        if (tile->flipY) continue;                   // ceilings need the rotating-sensor model, later

        float a;
        float h = TileHeightAt(tile, t, &a);
        if (h < 0) continue;

        float y = (row + 1) * TILE_SIZE - h * TILE_SIZE;
        if (fabsf(y - footY) > reach) continue;

        if (!found || y < *outY) {                   // smaller y = higher up
            *outY = y;
            *outAngle = a;
            found = true;
        }
    }
    return found;
}

void LevelDraw(const Level *lvl, Rectangle v) {
    TileRange t = LevelTilesInView(v);
    for (int row = t.r0; row <= t.r1; row++) {
        for (int col = t.c0; col <= t.c1; col++) {
            const Tile *tile = &lvl->grid[row][col];
            if (tile->tileType != TILE_EMPTY)
                LevelDrawTile(tile, col * TILE_SIZE, row * TILE_SIZE, BLUE);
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
