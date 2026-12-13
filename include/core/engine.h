#pragma once
#include "psp/types.h"
#include "video/renderer.h"
#include "entities/player.h"
#include "entities/enemy.h"
#include "quantum/r4s_parser.h"
#include <string>
#include <vector>

class Engine {
public:
    static Engine& Instance();

    bool Init(int argc, char* argv[]);
    void Run();
    void Shutdown();

    bool IsRunning() const { return m_Running; }
    void RequestExit() { m_Running = false; }

    Game::Player& GetPlayer() { return m_Player; }
    const Quantum::StratWad& GetStratWad() const { return m_StratWad; }

private:
    Engine() = default;
    ~Engine() = default;

    void MainLoop();  // Decompiled from 0x0008E298
    void Tick(float dt);
    void Render();
    void RenderDebugOverlay();
    void ResetStage();

    bool m_Running = false;
    bool m_TestMode = false;
    bool m_TitleScreen = true;
    bool m_Paused = false;
    bool m_ClassicCameraMode = false;
    int  m_TitleSelection = 0;
    int  m_PauseSelection = 0;
    u32  m_PrevButtons = 0;
    u32  m_FrameCounter = 0;

    Camera3D m_Camera;
    float m_CamYaw = 0.0f;
    float m_CamPitch = 0.28f;
    float m_CamDist = 52.0f;
    float m_CurrentCamPitch = 0.28f;
    float m_CurrentCamDist = 52.0f;
    float m_LastPlayerHP = 100.0f;
    std::string m_InitialLevel = "11_01";

    Game::Player m_Player;
    std::vector<Game::EnemyDrone> m_Enemies;
    Quantum::StratWad m_StratWad;
    bool m_WireframeMode = false;

    // Level progression
    Quantum::Vector3 m_ExitPortalPos = {-70.0f, -39.94f, 250.0f};
    bool m_PortalActive = false;
    bool m_LevelComplete = false;
    float m_LevelCompleteTimer = 0.0f;
    float m_GameTime = 0.0f;
    int m_Wave = 1;
    float m_WaveBannerTimer = 0.0f;

    // Combat polish, projectiles & collectibles
    struct PlayerProjectile {
        Quantum::Vector3 pos;
        Quantum::Vector3 vel;
        float life = 0.0f;
        float damage = 35.0f;
        float gravity = 0.0f;
        bool isSeedBomb = false;
    };
    struct EnergyOrb {
        Quantum::Vector3 pos;
        Quantum::Vector3 vel;
        float life = 20.0f;
    };
    std::vector<PlayerProjectile> m_Projectiles;
    std::vector<EnergyOrb> m_Orbs;
    std::vector<Particle3D> m_Particles;
    std::vector<Shockwave3D> m_Shockwaves;
    Game::AlienForm m_LastForm = Game::AlienForm::BEN_TENNYSON;
    int m_ComboCount = 0;
    int m_BestCombo = 0;
    int m_Score = 0;
    float m_ComboTimer = 0.0f;
    float m_StageTime = 0.0f;
    float m_CameraShake = 0.0f;

    void SpawnParticleBurst(const Quantum::Vector3& origin, int count, u32 color,
                            float speed, float size, float life, float gravity = -30.0f);
    void SpawnShockwave(const Quantum::Vector3& origin, float maxRadius, float life, u32 color);
};
