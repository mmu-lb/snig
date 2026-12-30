#include "debug.h"
#include "game.h"
#include <raylib.h>
#include <stddef.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>

static Font debugFont;

void DebugInit(void) {
    debugFont = LoadFontEx(DEBUG_FONT, 30, NULL, 0);
    SetTextureFilter(debugFont.texture, TEXTURE_FILTER_BILINEAR);
    GuiSetFont(debugFont);
    GuiSetStyle(DEFAULT, TEXT_SIZE, 12);  
}

void DebugUnload(void) {
    UnloadFont(debugFont); }

void DebugDraw(const Game *g) {
    if (g->showDebug) {
        const char * messages[] = {
            TextFormat("FPS: %d ", GetFPS()),
            TextFormat("Pos: (%.1f, %.1f) ", g->player.box.x, g->player.box.y),
            TextFormat("Vel: (%.1f, %.1f) ", g->player.vel.x, g->player.vel.y),
            TextFormat("Grounded: %s ", g->player.onGround ? "true" : "false"),
        };
        const size_t entries = sizeof(messages) / sizeof(messages[0]);

        float debug_y = entries * DEBUG_FONT_SIZE + 2 * DEBUG_MARGIN;
        Vector2 pos = (Vector2){DEBUG_X + DEBUG_MARGIN, DEBUG_Y + DEBUG_MARGIN};
        Rectangle rec = {DEBUG_X, DEBUG_Y, DEBUG_W, debug_y};
        DrawRectangleRec(rec, Fade(DEBUG_BG, DEBUG_BG_ALPHA));
    
        for (size_t i = 0; i < entries; i++) {
            DrawTextEx(debugFont, messages[i], pos, DEBUG_FONT_SIZE, DEBUG_FONT_SPACING, DEBUG_FONT_COLOUR);
            pos.y += DEBUG_FONT_SIZE;
        }
    }
}
