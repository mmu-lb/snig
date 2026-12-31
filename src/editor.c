#include "editor.h"
#include "camera.h"
#include "config.h"
#include "input.h"
#include "level.h"
#include <math.h>
#include <raylib.h>
#include <stdbool.h>

static bool TileUnderMouse(const Input *in, Camera2D cam, int *col, int *row) {
    if (in->mouse.x < 0 || in->mouse.y < 0 || in->mouse.x >= GAME_W || in->mouse.y >= GAME_H) return false;

    Vector2 w = GetScreenToWorld2D(in->mouse, cam);
    *col = (int) floorf(w.x / TILE_SIZE);
    *row = (int) floorf(w.y / TILE_SIZE);

    return *col >= 0 && *col < LEVEL_COLS && *row >= 0 && *row < LEVEL_ROWS; 
}
void EditorUpdate(Level *lvl, const Input *in, Camera2D cam, const char *path) {
    int col, row;
    if (TileUnderMouse(in, cam, &col, &row)) {
        if (in->paint) lvl->grid[row][col] = TILE_SOLID;
        if (in->erase) lvl->grid[row][col] = TILE_EMPTY;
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
    if (TileUnderMouse(in, cam, &col, &row)) DrawRectangleLines(col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE, TILE_SIZE, RED);
}

void EditorDrawHud(void) {
    // blank, want no HUD for now.
    // DrawText("EDIT  LMB: place  RMB: erase  Ctrl+S: save  E: play", 4, 4, 10, WHITE);
}
