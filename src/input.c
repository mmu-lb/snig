#include <raylib.h>
#include "input.h"

void InputPoll(Input *in, Vector2 mouse) {
    in->moveX = (float)((IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) - (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)));
    in->moveY = (float)((IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) - (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)));
        
    if (IsKeyPressed(KEY_SPACE)) in->jumpPressed = true;

    in->toggleEdit = IsKeyPressed(KEY_E);
    in->save = IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_S);

    in->paint = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    in->erase = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);

    in->mouse = mouse;

    in->toggleDebug = IsKeyPressed(KEY_Q);
}

void InputEndStep(Input *in) {
    in->jumpPressed = false;
}
