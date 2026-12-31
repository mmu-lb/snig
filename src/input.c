#include <raylib.h>
#include "input.h"

void InputPoll(Input *in, Vector2 mouse) {
    in->moveX = (float)((IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) - (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)));
    in->moveY = (float)((IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) - (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)));
        
    if (IsKeyPressed(KEY_SPACE)) in->jumpPressed = true;

    in->toggleEdit = IsKeyPressed(KEY_E);
    in->save = IsKeyPressed(KEY_F5);

    in->paint = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    in->erase = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);

    in->mouseDelta = (Vector2) { mouse.x - in->mouse.x, mouse.y - in->mouse.y };
    in->mouse = mouse;

    in->panHeld = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);   

    in->toggleDebug = IsKeyPressed(KEY_Q);
}

void InputEndStep(Input *in) {
    in->jumpPressed = false;
}
