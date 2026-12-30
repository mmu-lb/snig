#ifndef DEBUG_HEADER
#define DEBUG_HEADER

#include "game.h"

#define DEBUG_X            5
#define DEBUG_Y            5
#define DEBUG_W            160
#define DEBUG_MARGIN       5
#define DEBUG_FONT         "/usr/share/fonts/TTF/RobotoMono-Regular.ttf"
#define DEBUG_FONT_SIZE    16
#define DEBUG_FONT_COLOUR  BLACK
#define DEBUG_FONT_SPACING 0.0f
#define DEBUG_BG           DARKGREEN
#define DEBUG_BG_ALPHA     0.8f
#define DEBUG_MAX_LINES    16
#define DEBUG_LINE_LENGTH  64

void DebugInit(void);
void DebugUnload(void);
void DebugDraw(const Game *g);

#endif
