#ifndef DEBUG_HEADER
#define DEBUG_HEADER

#include "game.h"

#define DEBUG_X         5
#define DEBUG_Y         5
#define DEBUG_W         165
#define DEBUG_MARGIN    5
#define DEBUG_FONT      "/usr/share/fonts/TTF/RobotoMono-Regular.ttf"
#define DEBUG_FONT_SIZE 16
#define DEBUG_FONT_COL  BLACK
#define DEBUG_BG        DARKGREEN
#define DEBUG_BG_ALPHA  0.8f

void DebugInit(void);
void DebugUnload(void);
void DebugDraw(const Game *g);

#endif
