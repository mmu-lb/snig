#include "debug.h"
#include "game.h"
#include <raylib.h>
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
      const float entries = 4;
      float debug_y = entries * DEBUG_FONT_SIZE + 2 * DEBUG_MARGIN;
      Vector2 pos = (Vector2) {DEBUG_X + DEBUG_MARGIN, DEBUG_Y + DEBUG_MARGIN};

      Rectangle rec = {DEBUG_X, DEBUG_Y, DEBUG_W, debug_y};
      DrawRectangleRec(rec, Fade(DEBUG_BG, DEBUG_BG_ALPHA));

      DrawTextEx(debugFont, TextFormat("FPS: %d", GetFPS()), pos , DEBUG_FONT_SIZE, 1, DEBUG_FONT_COL);
      pos.y += DEBUG_FONT_SIZE;
      DrawTextEx(debugFont, TextFormat("Pos: (%.1f, %.1f)", g->player.box.x, g->player.box.y), pos , DEBUG_FONT_SIZE, 1, DEBUG_FONT_COL);
      pos.y += DEBUG_FONT_SIZE;
      DrawTextEx(debugFont, TextFormat("Vel: (%.1f, %.1f)", g->player.vel.x, g->player.vel.y), pos , DEBUG_FONT_SIZE, 1, DEBUG_FONT_COL);
      pos.y += DEBUG_FONT_SIZE;
      DrawTextEx(debugFont, TextFormat("Grounded: %s", g->player.onGround ? "true" : "false"), pos , DEBUG_FONT_SIZE, 1, DEBUG_FONT_COL);
  }
}
