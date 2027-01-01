#ifndef INPUT_HEADER
#define INPUT_HEADER

#include <stdbool.h>
#include <raylib.h>

typedef struct {
    float   moveX;
    float   moveY;
    bool    jumpPressed;

    bool    toggleDebug;
    bool    screenshot;

    bool    toggleEdit;
    bool    paint;
    bool    erase;
    bool    save;
    Vector2 mouse;
    Vector2 mouseDelta;
    bool    panHeld;
    
    int     brushSelect; // 0 = none, 1..9 = number key pressed this frame
    bool    flipH;
    bool    flipV;
} Input;

void InputPoll(Input *in, Vector2 mouse);
void InputEndStep(Input *in);

#endif
