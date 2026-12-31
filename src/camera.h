#ifndef CAMERA_HEADER
#define CAMERA_HEADER

#include <raylib.h>

#define CAMERA_SPEED        600.0f
#define CAMERA_DEFAULT_ZOOM 1.0f
#define CAMERA_FOLLOW_SPEED 8.0f
#define CAMERA_FOCUS_UP     8.0f
#define CAMERA_FOCUS_FWD    10.0f

#define CAMERA_MOUSE_GAIN   5.0f

void CameraInit(Camera2D *c);
void CameraScroll(Camera2D *c, float dx, float dy, float dt);
void CameraPan(Camera2D *c, float dx, float dy);
void CameraFollow(Camera2D *c, Vector2 focus, float dt);
void CameraSnap(Camera2D *c, Vector2 focus);

Rectangle CameraView(const Camera2D *c);

#endif
