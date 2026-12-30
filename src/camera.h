#ifndef CAMERA_HEADER
#define CAMERA_HEADER

#include <raylib.h>

#define CAMERA_SPEED        600.0f
#define CAMERA_DEFAULT_ZOOM 1.0f

void CameraInit(Camera2D *c);
void CameraScroll(Camera2D *c, float dx, float dy, float dt);

#endif
