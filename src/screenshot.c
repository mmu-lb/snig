#include "config.h"
#include "screenshot.h"
#include <raylib.h>
#include <rlgl.h>
#include <time.h>

void ScreenshotSave(void) {
  if (!DirectoryExists(SCREENSHOT_FOLDER) && MakeDirectory(SCREENSHOT_FOLDER) != 1) {
    TraceLog(LOG_ERROR, "Could not create screenshot folder %s", SCREENSHOT_FOLDER);
    return;
  }

  char name[64] = "shot.png";
  time_t now = time(NULL);
  struct tm *t = localtime(&now);

  if (t) strftime(name, sizeof name, "shot-%Y%m%d-%H%M%S.png", t);
  const char *path = TextFormat("%s/%s", SCREENSHOT_FOLDER, name);

  rlDrawRenderBatchActive();         // flush drawing that is still queued, so it is in the picture
  Image img = LoadImageFromScreen(); // reads the framebuffer as it stands now
  bool ok = ExportImage(img, path);
  UnloadImage(img);

  if (ok) TraceLog(LOG_INFO, "Screenshot saved: %s", path);
  else    TraceLog(LOG_ERROR, "Could not save screenshot: %s", path);
}
