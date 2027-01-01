#include "editor.h"
#include "config.h"
#include "input.h"
#include "level.h"
#include <math.h>
#include <raylib.h>
#include <stdbool.h>

// Canonical shapes only (slopes rising to the right). H and V flip them.
static const Tile brushTiles[] = {
    { .tileType = TILE_FLAT },                                                        // 1  solid block
    { .tileType = TILE_SLOPE, .x1 = 0,    .y1 = 0,    .x2 = 1,    .y2 = 1    },       // 2  45 degrees
    { .tileType = TILE_SLOPE, .x1 = 0,    .y1 = 0,    .x2 = 1,    .y2 = 0.5f },       // 3  26 degrees, low half
    { .tileType = TILE_SLOPE, .x1 = 0,    .y1 = 0.5f, .x2 = 1,    .y2 = 1    },       // 4  26 degrees, high half
    { .tileType = TILE_SLOPE, .x1 = 0,    .y1 = 0,    .x2 = 0.5f, .y2 = 1    },       // 5  63 degrees, lower tile
    { .tileType = TILE_SLOPE, .x1 = 0.5f, .y1 = 0,    .x2 = 1,    .y2 = 1    },       // 6  63 degrees, upper tile
    { .tileType = TILE_SLOPE, .x1 = 0,    .y1 = 0.5f, .x2 = 1,    .y2 = 0.5f },       // 7  half-height block
};
static Tile brush = { .tileType = TILE_FLAT };

static bool TileUnderMouse(const Input *in, Camera2D cam, Rectangle view, int *col, int *row) {
    Vector2 w = GetScreenToWorld2D(in->mouse, cam);
    if (w.x < view.x || w.y < view.y || w.x >= view.x + view.width || w.y >= view.y + view.height) return false;

    *col = (int) floorf(w.x / TILE_SIZE);
    *row = (int) floorf(w.y / TILE_SIZE);

    return *col >= 0 && *col < LEVEL_COLS && *row >= 0 && *row < LEVEL_ROWS;
}

void EditorUpdate(Level *lvl, const Input *in, Camera2D cam, Rectangle view, const char *path) {
    int n = (int)(sizeof brushTiles / sizeof brushTiles[0]);
    if (in->brushSelect >= 1 && in->brushSelect <= n) {
        bool fx = brush.flipX, fy = brush.flipY;        // keep the current flips
        brush = brushTiles[in->brushSelect - 1];
        brush.flipX = fx;
        brush.flipY = fy;
    }
    if (in->flipH) brush.flipX = !brush.flipX;
    if (in->flipV) brush.flipY = !brush.flipY;

    int col, row;
    if (TileUnderMouse(in, cam, view, &col, &row)) {
        if (in->paint) lvl->grid[row][col] = brush;
        if (in->erase) lvl->grid[row][col] = (Tile){0};
    }

    if (in->save) {
        if (LevelSave(lvl, path)) {
            TraceLog(LOG_INFO, "Saved %s", path);
        } else {
            TraceLog(LOG_ERROR, "Could not save %s.", path);
        }
    }
}

void EditorDraw(const Input *in, Camera2D cam, Rectangle view) {
    TileRange t = LevelTilesInView(view);

    for (int r = t.r0; r <= t.r1 + 1; r++) DrawLine(t.c0 * TILE_SIZE, r * TILE_SIZE, (t.c1 + 1) * TILE_SIZE, r * TILE_SIZE, GRID_COLOUR);
    for (int c = t.c0; c <= t.c1 + 1; c++) DrawLine(c * TILE_SIZE, t.r0 * TILE_SIZE, c * TILE_SIZE, (t.r1 + 1) * TILE_SIZE, GRID_COLOUR);

    int col, row;
    if (TileUnderMouse(in, cam, view, &col, &row)) {
        LevelDrawTile(&brush, col * TILE_SIZE, row * TILE_SIZE, Fade(RED, 0.5f));
        DrawRectangleLines(col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE, TILE_SIZE, RED);
    }
}

void EditorDrawHud(void) {
    // blank, want no HUD for now.
}
