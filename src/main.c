#include <raylib.h>
#include <math.h>
#include "config.h"
#include "game.h"
#include "input.h"
#include "debug.h"
#include "screenshot.h"

int main(void) {
    // set flags for window init. some flags must be set before init, others can be changed after.
    // HIGHDPI needed for this laptop, check other systems.
    SetConfigFlags(FLAG_WINDOW_HIGHDPI | FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_W, WINDOW_H, WINDOW_TITLE);

    // create a game struct, set elements to 0.
    Game game = {0};
    // if the game fails to init, close and exit.
    if(!GameInit(&game)) {
        TraceLog(LOG_ERROR, "Failed to initialize game. Exit.");
        CloseWindow();
        return 1;
    }

    // init the debug menu.
    DebugInit();

    // STEP is the time interval used for calculating physics updates.
    const float STEP = 1.0f / PHYSICS_HZ;
    // accumulator. every frame, the frame time (or a cap if frame time was too large) is added to acc.
    // when acc >= STEP, game is updated, and a STEP interval is decremented from acc.
    // a cap is needed so that an excessive gap in frames would add a large number to acc, which would then do
    // a large number of physics updates in one go at the next frame. This would also delay next frame.
    float acc = 0.0f;

    // create input struct, set elements to 0.
    Input in = {0};

    // the loop content follows the classic input -> update -> draw order.
    while (!WindowShouldClose()) { // runs every frame
        // polls input
        InputPoll(&in, GetMousePosition());
        // does game updates for the frame. note this differs from game update every physics step.
        GameFrame(&game, &in, GetFrameTime());
        // accumulator update as outlined further above. drives physics interval updates
        acc += fminf(GetFrameTime(), 0.25f);
        while (acc >= STEP) {
            GameUpdate(&game, &in, STEP);
            // some inputs need to survive the frame they originated from.
            // for example if jump is pressed in a frame, but no physics is updated because acc has not grown enough
            // the jump input needs to survive. InputEndStep is in the physics loop and unlatches this jump input, and others if added.
            // also if multiple steps are run in a frame, the second step will clear the input from the first.
            InputEndStep(&in);
            acc -= STEP;
        }
        
        BeginDrawing();
            //background needs clearing every frame, otherwise artifacts from previous frame will show behind new frame if there are gaps.
            ClearBackground(BLACK);
            // my draw functions
            GameDraw(&game, &in);
            // debug drawn after everything else, so it lands on top.
            //
            if (in.screenshot) ScreenshotSave();
            DebugDraw(&game, &in);
        EndDrawing();
    }
    // debug uses resources, e.g font. needs unloading.
    DebugUnload();
    // needed to unload window. raylib. destroys opengl context. must be last unload call.
    CloseWindow();
    return 0;
}
