#include "psp/ctrl.h"
#include <SDL2/SDL.h>
#include <cstring>
#include <cstdio>

static int g_SamplingMode = PSP_CTRL_MODE_ANALOG;
static int g_SamplingCycle = 0;
static SceCtrlData g_CurrentPadState = { 0, 0, 128, 128, {0} };
static SDL_GameController* g_GameController = nullptr;
static float g_MouseDx = 0.0f;
static float g_MouseDy = 0.0f;
static float g_MouseWheel = 0.0f;
static bool  g_MouseCaptured = false;
static bool  g_MouseCaptureAllowed = true;

extern "C" {

int sceCtrlSetSamplingCycle(int cycle) {
    g_SamplingCycle = cycle;
    return 0;
}

int sceCtrlSetSamplingMode(int mode) {
    g_SamplingMode = mode;
    return 0;
}

int sceCtrlReadBufferPositive(SceCtrlData* pad_data, int count) {
    if (!pad_data || count <= 0) return 0;
    
    // Copy current mapped state
    for (int i = 0; i < count; ++i) {
        pad_data[i] = g_CurrentPadState;
        pad_data[i].TimeStamp = SDL_GetTicks();
    }
    return count;
}

void Input_PollController() {
    HAL_UpdateInputState();
}

} // extern "C"

void HAL_UpdateInputState() {
    u32 buttons = 0;
    u8 lx = 128;
    u8 ly = 128;

    // Open first available controller if not open
    if (!g_GameController && SDL_NumJoysticks() > 0) {
        for (int i = 0; i < SDL_NumJoysticks(); ++i) {
            if (SDL_IsGameController(i)) {
                g_GameController = SDL_GameControllerOpen(i);
                if (g_GameController) {
                    printf("[Input] Game Controller connected: %s\n", SDL_GameControllerName(g_GameController));
                    break;
                }
            }
        }
    }

    // 1. Keyboard fallback / mapping
    const Uint8* keystate = SDL_GetKeyboardState(nullptr);
    if (keystate) {
        // D-Pad
        if (keystate[SDL_SCANCODE_UP])     buttons |= PSP_CTRL_UP;
        if (keystate[SDL_SCANCODE_DOWN])   buttons |= PSP_CTRL_DOWN;
        if (keystate[SDL_SCANCODE_LEFT])   buttons |= PSP_CTRL_LEFT;
        if (keystate[SDL_SCANCODE_RIGHT])  buttons |= PSP_CTRL_RIGHT;

        // Action Buttons (PlayStation face layout: J = Square, K = Cross, I = Triangle, L = Circle)
        if (keystate[SDL_SCANCODE_K] || keystate[SDL_SCANCODE_SPACE])  buttons |= PSP_CTRL_CROSS;     // Jump / Accept
        if (keystate[SDL_SCANCODE_J])                                  buttons |= PSP_CTRL_SQUARE;    // Light Attack
        if (keystate[SDL_SCANCODE_I])                                  buttons |= PSP_CTRL_TRIANGLE;  // Heavy Attack
        if (keystate[SDL_SCANCODE_L] || keystate[SDL_SCANCODE_ESCAPE]) buttons |= PSP_CTRL_CIRCLE;    // Action / Cancel

        // Triggers / Bumpers (Q = L, E = R)
        if (keystate[SDL_SCANCODE_Q])     buttons |= PSP_CTRL_LTRIGGER;
        if (keystate[SDL_SCANCODE_E])     buttons |= PSP_CTRL_RTRIGGER;

        // Start / Select
        if (keystate[SDL_SCANCODE_RETURN]) buttons |= PSP_CTRL_START;
        if (keystate[SDL_SCANCODE_TAB])    buttons |= PSP_CTRL_SELECT;

        // Analog stick via WASD
        int stick_x = 0;
        int stick_y = 0;
        if (keystate[SDL_SCANCODE_A]) stick_x -= 127;
        if (keystate[SDL_SCANCODE_D]) stick_x += 127;
        if (keystate[SDL_SCANCODE_W]) stick_y -= 127;
        if (keystate[SDL_SCANCODE_S]) stick_y += 127;
        lx = (u8)(128 + stick_x);
        ly = (u8)(128 + stick_y);
    }

    // 1b. Mouse buttons (PC Combat: Left Click = Light Attack, Right Click = Heavy Attack)
    Uint32 mouseMask = SDL_GetMouseState(nullptr, nullptr);
    if (mouseMask & SDL_BUTTON(SDL_BUTTON_LEFT))  buttons |= PSP_CTRL_SQUARE;
    if (mouseMask & SDL_BUTTON(SDL_BUTTON_RIGHT)) buttons |= PSP_CTRL_TRIANGLE;

    // 1c. PC Utility Hotkeys (Edge-triggered: C = Camera Mode, P = Pause, R = Restart, M = Mute)
    if (keystate) {
        static bool prevC = false, prevP = false, prevR = false, prevM = false;
        bool curC = keystate[SDL_SCANCODE_C] != 0;
        bool curP = keystate[SDL_SCANCODE_P] != 0;
        bool curR = keystate[SDL_SCANCODE_R] != 0;
        bool curM = keystate[SDL_SCANCODE_M] != 0;
        extern bool g_CamTogglePressed;
        extern bool g_PausePressed;
        extern bool g_RestartPressed;
        extern bool g_MutePressed;
        if (curC && !prevC) g_CamTogglePressed = true;
        if (curP && !prevP) g_PausePressed = true;
        if (curR && !prevR) g_RestartPressed = true;
        if (curM && !prevM) g_MutePressed = true;
        prevC = curC;
        prevP = curP;
        prevR = curR;
        prevM = curM;
    }

    // 2. Physical Gamepad mapping (if connected)
    if (g_GameController && SDL_GameControllerGetAttached(g_GameController)) {
        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_DPAD_UP))    buttons |= PSP_CTRL_UP;
        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_DPAD_DOWN))  buttons |= PSP_CTRL_DOWN;
        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_DPAD_LEFT))  buttons |= PSP_CTRL_LEFT;
        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) buttons |= PSP_CTRL_RIGHT;

        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_A))          buttons |= PSP_CTRL_CROSS;
        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_B))          buttons |= PSP_CTRL_CIRCLE;
        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_X))          buttons |= PSP_CTRL_SQUARE;
        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_Y))          buttons |= PSP_CTRL_TRIANGLE;

        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_LEFTSHOULDER))  buttons |= PSP_CTRL_LTRIGGER;
        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)) buttons |= PSP_CTRL_RTRIGGER;
        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_START))         buttons |= PSP_CTRL_START;
        if (SDL_GameControllerGetButton(g_GameController, SDL_CONTROLLER_BUTTON_BACK))          buttons |= PSP_CTRL_SELECT;

        // Analog Left Stick
        Sint16 axis_x = SDL_GameControllerGetAxis(g_GameController, SDL_CONTROLLER_AXIS_LEFTX);
        Sint16 axis_y = SDL_GameControllerGetAxis(g_GameController, SDL_CONTROLLER_AXIS_LEFTY);
        // Deadzone threshold (8000 out of 32767)
        if (abs(axis_x) > 8000) {
            lx = (u8)((axis_x / 256) + 128);
        }
        if (abs(axis_y) > 8000) {
            ly = (u8)((axis_y / 256) + 128);
        }
    }

    g_CurrentPadState.Buttons = buttons;
    g_CurrentPadState.Lx = lx;
    g_CurrentPadState.Ly = ly;
}

void HAL_AddMouseDelta(float dx, float dy) {
    g_MouseDx += dx;
    g_MouseDy += dy;
}

void HAL_AddMouseWheel(float delta) {
    g_MouseWheel += delta;
}

void HAL_ConsumeMouseDelta(float& outDx, float& outDy) {
    outDx = g_MouseDx;
    outDy = g_MouseDy;
    g_MouseDx = 0.0f;
    g_MouseDy = 0.0f;
}

float HAL_ConsumeMouseWheel() {
    float w = g_MouseWheel;
    g_MouseWheel = 0.0f;
    return w;
}

void HAL_SetMouseCaptured(bool captured) {
    g_MouseCaptured = captured;
    SDL_SetRelativeMouseMode(captured ? SDL_TRUE : SDL_FALSE);
}

bool HAL_IsMouseCaptured() {
    return g_MouseCaptured;
}

void HAL_SetMouseCaptureAllowed(bool allowed) {
    g_MouseCaptureAllowed = allowed;
    if (!allowed && g_MouseCaptured) {
        HAL_SetMouseCaptured(false);
    }
}

bool HAL_IsMouseCaptureAllowed() {
    return g_MouseCaptureAllowed;
}

bool g_CamTogglePressed = false;
bool g_PausePressed = false;
bool g_RestartPressed = false;
bool g_MutePressed = false;

bool HAL_ConsumeCameraTogglePressed() {
    bool v = g_CamTogglePressed;
    g_CamTogglePressed = false;
    return v;
}

bool HAL_ConsumePausePressed() {
    bool v = g_PausePressed;
    g_PausePressed = false;
    return v;
}

void HAL_TriggerPausePressed() {
    g_PausePressed = true;
}

bool HAL_ConsumeRestartPressed() {
    bool v = g_RestartPressed;
    g_RestartPressed = false;
    return v;
}

bool HAL_ConsumeMutePressed() {
    bool v = g_MutePressed;
    g_MutePressed = false;
    return v;
}
