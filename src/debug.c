#include "debug.h"
#include "game.h"
#include "input.h"
#include <stdarg.h>
#include <raylib.h>
#include <stddef.h>
#include <stdio.h>

static Font debugFont;
static char lines[DEBUG_MAX_LINES][DEBUG_LINE_LENGTH];
static int  lineCount;

void DebugInit(void) {
    if (!FileExists(DEBUG_FONT)) TraceLog(LOG_ERROR, "Could not find debug font. Using default.", DEBUG_FONT);
    // LoadFontEx will use a default font if it has issues loading specified font.
    debugFont = LoadFontEx(DEBUG_FONT, DEBUG_FONT_SIZE, NULL, 0);
    SetTextureFilter(debugFont.texture, TEXTURE_FILTER_BILINEAR);
}

void DebugUnload(void) {
    UnloadFont(debugFont);
}

static void Line(const char *fmt, ...) {
    if (lineCount >= DEBUG_MAX_LINES) return;

    va_list args;
    va_start(args, fmt);
    vsnprintf(lines[lineCount++], DEBUG_LINE_LENGTH, fmt, args);
    va_end(args);
}


void DebugDraw(const Game *g, const Input *in) {
    if (!g->showDebug) return;

    lineCount = 0;
    Line("FPS: %d ", GetFPS());
    Line("Pos: (%.1f, %.1f) ", g->player.box.x, g->player.box.y);
    Line("Vel: (%.1f, %.1f) ", g->player.vel.x, g->player.vel.y);
    Line("Grounded: %s ", g->player.onGround ? "true" : "false");
    Line("Camera: (%.1f, %.1f) ", g->camera.target.x, g->camera.target.y);
    Line("Mouse Pos: (%.1f, %.1f)", in->mouse.x, in->mouse.y);
    Line("Mouse 1 | 2: (%s | %s)", IsMouseButtonDown(MOUSE_BUTTON_LEFT) ? "true": "false", IsMouseButtonDown(MOUSE_BUTTON_RIGHT) ? "true" : "false");
    Line("Player center: (%.1f, %.1f) ", PlayerCenter(&g->player).x, PlayerCenter(&g->player).y);
    Line("Player direction: %d ", g->player.dir);
    Line("Angle: %.1f ", g->player.angle * RAD2DEG);
    Line("Screen: %dx%d", GetScreenWidth(), GetScreenHeight());
    Line("Render: %dx%d", GetRenderWidth(), GetRenderHeight());
    Line("View: %.0f x %d (zoom %.2f)", g->view.viewW, GAME_H, g->view.zoom);

    Rectangle rec = {DEBUG_X, DEBUG_Y, DEBUG_W, lineCount * DEBUG_FONT_SIZE + 2 * DEBUG_MARGIN};
    DrawRectangleRec(rec, Fade(DEBUG_BG, DEBUG_BG_ALPHA));
    
    Vector2 pos = (Vector2) {DEBUG_X + DEBUG_MARGIN, DEBUG_Y + DEBUG_MARGIN};
    for (int i = 0; i < lineCount; i++) {
        DrawTextEx(debugFont, lines[i], pos, DEBUG_FONT_SIZE, DEBUG_FONT_SPACING, DEBUG_FONT_COLOUR);
        pos.y += DEBUG_FONT_SIZE;
    }
        
    DrawLine(GetScreenWidth() / 2, 0, GetScreenWidth() / 2, GetScreenHeight(), RAYWHITE);
    DrawLine(0, GetScreenHeight() / 2, GetScreenWidth(), GetScreenHeight() / 2, RAYWHITE);
}
