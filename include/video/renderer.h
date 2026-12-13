#pragma once
#include "psp/types.h"
#include "psp/display.h"
#include "quantum/r4m_parser.h"
#include <vector>

namespace Game {
    class Player;
    class EnemyDrone;
}

// Renderer API
bool HAL_InitVideo(const char* window_title, int scale);
void HAL_ShutdownVideo();
void HAL_SetCurrentFramebuffer(void* buffer, int bufferwidth, int pixelformat);
void HAL_PresentFrame();
bool HAL_PollWindowEvents();

void HAL_SetWireframeMode(bool enabled);
bool HAL_GetWireframeMode();

// Access internal test framebuffer
u32* HAL_GetDebugFramebuffer();

// 3D Level Rendering Pipeline
struct Camera3D {
    float x = 0.0f;
    float y = 50.0f;
    float z = -150.0f;
    float yaw = 0.0f;    // Radians
    float pitch = 0.2f;  // Radians
    float fov = 60.0f;   // Degrees
};

void HAL_Clear3D(u32 clearColor);
void HAL_Render3DMap(const Quantum::LevelMap& map, const Camera3D& camera, bool wireframe);
void HAL_RenderPlayer(const Game::Player& player, const Camera3D& camera);
void HAL_RenderEnemies(const std::vector<Game::EnemyDrone>& enemies, const Camera3D& camera);
void HAL_RenderHUD(const Game::Player& player);
void HAL_RenderExitPortal(const Quantum::Vector3& pos, float time, const Camera3D& camera, bool active);
struct Particle3D {
    Quantum::Vector3 pos;
    Quantum::Vector3 vel;
    float life = 0.0f;
    float maxLife = 1.0f;
    float size = 0.8f;
    float gravity = -30.0f;
    u32 color = 0xFFFFFFFF;
};

struct Shockwave3D {
    Quantum::Vector3 pos;
    float radius = 2.0f;
    float maxRadius = 28.0f;
    float life = 0.0f;
    float maxLife = 0.5f;
    u32 color = 0xFF00FF88;
};

struct ProjectileVisual {
    Quantum::Vector3 pos;
    u32 outerColor = 0xFF0055FF;
    u32 innerColor = 0xFF00CCFF;
    float scale = 1.0f;
};

void HAL_RenderProjectiles(const std::vector<ProjectileVisual>& projectiles, float time, const Camera3D& camera);
void HAL_RenderOrbs(const std::vector<Quantum::Vector3>& positions, float time, const Camera3D& camera);
void HAL_RenderParticles(const std::vector<Particle3D>& particles, const Camera3D& camera);
void HAL_RenderShockwaves(const std::vector<Shockwave3D>& shockwaves, const Camera3D& camera);
void HAL_DrawString(int x, int y, const char* str, u32 color);
void HAL_DrawPanel(int x, int y, int w, int h, u32 fillABGR, u32 borderABGR);
