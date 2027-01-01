#ifndef CAMERA_HEADER
#define CAMERA_HEADER

#include <raylib.h>

#define CAMERA_SPEED        600.0f
#define CAMERA_DEFAULT_ZOOM 1.0f
#define CAMERA_FOLLOW_SPEED 8.0f
#define CAMERA_FOCUS_UP     8.0f
#define CAMERA_FOCUS_FWD    10.0f

#define CAMERA_MOUSE_GAIN   5.0f

#define VIEW_MIN_ASPECT     (4.0f / 3.0f)    // narrower than this gets bars top and bottom
#define VIEW_MAX_ASPECT     (21.0f / 9.0f)   // wider than this gets bars left and right

// How the game's view sits in the window. The view is always GAME_H world units tall.
typedef struct {
    float     zoom;     // window pixels per world unit
    float     viewW;    // visible width in world units
    Rectangle screen;   // where the view is drawn, in window pixels; outside it are the bars
} Viewport;

Viewport ViewportCompute(float screenW, float screenH);

void CameraInit(Camera2D *c);
void CameraScroll(Camera2D *c, float dx, float dy, float dt, const Viewport *v);
void CameraPan(Camera2D *c, float dx, float dy, const Viewport *v);
void CameraFollow(Camera2D *c, Vector2 focus, float dt, const Viewport *v);
void CameraSnap(Camera2D *c, Vector2 focus, const Viewport *v);

Rectangle CameraView(const Camera2D *c, const Viewport *v);

#endif
