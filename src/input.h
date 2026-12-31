#ifndef INPUT_HEADER
#define INPUT_HEADER

#include <stdbool.h>
#include <raylib.h>

typedef struct {
    float   moveX;
    float   moveY;
    bool    jumpPressed;

    bool    toggleDebug;

    bool    toggleEdit;
    bool    paint;
    bool    erase;
    bool    save;
    Vector2 mouse;
    Vector2 mouseDelta;
    bool    panHeld;
} Input;

void InputPoll(Input *in, Vector2 mouse);
void InputEndStep(Input *in);

#endif
