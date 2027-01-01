#ifndef EDITOR_HEADER
#define EDITOR_HEADER

#include "input.h"
#include "level.h"
#include <raylib.h>

#define GRID_COLOUR DARKGRAY

void EditorUpdate(Level *lvl, const Input *input, Camera2D camera, Rectangle view, const char *path);
void EditorDraw(const Input *input, Camera2D camera, Rectangle view);
void EditorDrawHud(void);

#endif
