#include "core/engine.h"
#include "audio/audio.h"
#include "psp/ctrl.h"
#include "psp/display.h"
#include "psp/kernel.h"
#include "video/renderer.h"
#include "quantum/streamer.h"
#include <cstdio>
#include <cmath>
#include <cstring>
#include <algorithm>

Engine& Engine::Instance() {
    static Engine s_Instance;
    return s_Instance;
}

bool Engine::Init(int argc, char* argv[]) {
    printf("==================================================\n");
    printf("  Ben 10: Protector of Earth - PC Port (Quantum)  \n");
    printf("  High Voltage Software / Sony PSP HAL Wrapper   \n");
    printf("==================================================\n");

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--test") == 0) {
            m_TestMode = true;
            printf("[Engine] Running in automated test mode (120 frames @ 60 FPS).\n");
        }
        if (strcmp(argv[i], "--level") == 0 && i + 1 < argc) {
            m_InitialLevel = argv[++i];
        }
    }

    // Initialize Video & SDL2 Subsystems (2x scale = 960x544)
    if (!HAL_InitVideo("Ben 10: Protector of Earth (PC Port)", 2)) {
        return false;
    }

    // Initialize Quantum Engine Volatile Memory Pool
    Engine_VolatileMemInit();

    // Set Controller Sampling Mode
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    // Load Level 11_01 via CStreamManager (0x00081F5C)
    printf("[Engine] Loading starting level: %s\n", m_InitialLevel.c_str());
    Quantum::StreamManager::Instance().LoadMapAndStrats(m_InitialLevel);

    // Load Strat WAD (Entities, Spawners, Triggers)
    std::string stratPath = "assets/levels/" + m_InitialLevel + "/" + m_InitialLevel + ".r4s";
    m_StratWad.Load(stratPath);

    // Spawn Ben 10 and Enemies for this stage
    ResetStage();
    printf("[Engine] Spawned Ben 10 and %zu Vilgax Drones in arena\n", m_Enemies.size());

    // Initialize Audio Engine & BGM (Decompiled 0x0008E120)
    Audio::AudioEngine::Instance().Init();

    m_Running = true;
    m_TitleScreen = !m_TestMode;
    m_FrameCounter = 0;
    return true;
}

void Engine::Shutdown() {
    printf("[Engine] Shutting down...\n");
    Audio::AudioEngine::Instance().Shutdown();
    HAL_ShutdownVideo();
    m_Running = false;
}

void Engine::Run() {
    MainLoop();
}

// Reconstructed main loop lifecycle based on 0x0008E298
void Engine::MainLoop() {
    while (m_Running) {
        // 1. Check Window / OS Events
        if (!HAL_PollWindowEvents()) {
            m_Running = false;
            break;
        }

        // 2. Poll Input (Input_PollController @ 0x0007141C)
        Input_PollController();

        // 3. Engine Tick / Simulation
        float dt = HAL_GetDeltaTime();
        Tick(dt);

        // 4. Render Frame
        Render();

        // 5. Present Frame to Display
        HAL_PresentFrame();

        // 6. Synchronize with VBlank (60 FPS limiter @ 0x0008E4D0)
        Engine_WaitVblank(1);

        m_FrameCounter++;
    }
}

void Engine::Tick(float dt) {
    m_GameTime += dt;

    if (m_TestMode && m_FrameCounter >= 120) {
        printf("[Engine] Test run reached %u frames successfully. Exiting.\n", m_FrameCounter);
        m_Running = false;
    }

    SceCtrlData pad;
    sceCtrlReadBufferPositive(&pad, 1);

    u32 newlyPressed = pad.Buttons & ~m_PrevButtons;
    m_PrevButtons = pad.Buttons;

    static bool s_PrevStickUp = false;
    static bool s_PrevStickDown = false;
    bool stickUp = (pad.Ly < 60);
    bool stickDown = (pad.Ly > 196);
    bool menuUp = (newlyPressed & PSP_CTRL_UP) || (stickUp && !s_PrevStickUp);
    bool menuDown = (newlyPressed & PSP_CTRL_DOWN) || (stickDown && !s_PrevStickDown);
    bool menuConfirm = (newlyPressed & (PSP_CTRL_CROSS | PSP_CTRL_START)) != 0;
    s_PrevStickUp = stickUp;
    s_PrevStickDown = stickDown;

    // Exit shortcut: Select + Start
    if ((pad.Buttons & PSP_CTRL_SELECT) && (pad.Buttons & PSP_CTRL_START)) {
        printf("[Engine] Select + Start pressed. Exiting.\n");
        m_Running = false;
    }

    bool gameplayActive = !m_TestMode && !m_TitleScreen && !m_Paused &&
                          !m_LevelComplete && m_Player.GetHealth() > 0.0f;
    HAL_SetMouseCaptureAllowed(gameplayActive);
    Audio::AudioEngine::Instance().SetMusicDucked(m_TitleScreen || m_Paused || m_Player.GetHealth() <= 0.0f);

    // PC Hotkeys: Camera Mode (C), Pause (P/ESC), Restart (R), Mute (M)
    if (HAL_ConsumeCameraTogglePressed() && !m_TitleScreen) {
        m_ClassicCameraMode = !m_ClassicCameraMode;
        if (m_ClassicCameraMode) {
            m_CamYaw = 0.0f;
            m_CamPitch = 0.36f;
            m_CamDist = 64.0f;
        } else {
            m_CamPitch = 0.28f;
            m_CamDist = 52.0f;
        }
        printf("[Engine] Camera Mode -> %s\n", m_ClassicCameraMode ? "2.5D CLASSIC" : "3D ORBIT");
    }
    if (HAL_ConsumePausePressed() && !m_TestMode) {
        if (m_TitleScreen) {
            m_Running = false;
        } else if (m_Player.GetHealth() <= 0.0f || m_LevelComplete) {
            ResetStage();
            m_TitleScreen = true;
            m_TitleSelection = 0;
        } else {
            m_Paused = !m_Paused;
            if (m_Paused) m_PauseSelection = 0;
            Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_MENU_MOVE);
            printf("[Engine] %s\n", m_Paused ? "Paused" : "Resumed");
        }
    }
    if (HAL_ConsumeRestartPressed() && !m_TestMode && !m_TitleScreen) {
        ResetStage();
        printf("[Engine] Stage restarted!\n");
    }
    if (HAL_ConsumeMutePressed()) {
        bool nextMusic = !Audio::AudioEngine::Instance().IsMusicEnabled();
        Audio::AudioEngine::Instance().SetMusicEnabled(nextMusic);
        printf("[Engine] BGM %s\n", nextMusic ? "Enabled" : "Muted");
    }

    if (m_TitleScreen) {
        m_CamYaw += dt * 0.24f;
        if (menuUp) {
            m_TitleSelection = (m_TitleSelection + 3) % 4;
            Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_MENU_MOVE);
        } else if (menuDown) {
            m_TitleSelection = (m_TitleSelection + 1) % 4;
            Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_MENU_MOVE);
        } else if (menuConfirm) {
            Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_OMNITRIX_SELECT);
            if (m_TitleSelection == 0) {
                bool camMode = m_ClassicCameraMode;
                ResetStage();
                m_ClassicCameraMode = camMode;
                m_TitleScreen = false;
                printf("[Engine] Game Started!\n");
            } else if (m_TitleSelection == 1) {
                m_ClassicCameraMode = !m_ClassicCameraMode;
                if (m_ClassicCameraMode) {
                    m_CamYaw = 0.0f;
                    m_CamPitch = 0.36f;
                    m_CamDist = 64.0f;
                } else {
                    m_CamPitch = 0.28f;
                    m_CamDist = 52.0f;
                }
            } else if (m_TitleSelection == 2) {
                Audio::AudioEngine::Instance().SetMusicEnabled(!Audio::AudioEngine::Instance().IsMusicEnabled());
            } else if (m_TitleSelection == 3) {
                m_Running = false;
            }
        }
    } else if (m_Paused) {
        if (menuUp) {
            m_PauseSelection = (m_PauseSelection + 5) % 6;
            Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_MENU_MOVE);
        } else if (menuDown) {
            m_PauseSelection = (m_PauseSelection + 1) % 6;
            Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_MENU_MOVE);
        } else if (menuConfirm) {
            Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_OMNITRIX_SELECT);
            if (m_PauseSelection == 0) {
                m_Paused = false;
            } else if (m_PauseSelection == 1) {
                ResetStage();
            } else if (m_PauseSelection == 2) {
                m_ClassicCameraMode = !m_ClassicCameraMode;
                if (m_ClassicCameraMode) {
                    m_CamYaw = 0.0f;
                    m_CamPitch = 0.36f;
                    m_CamDist = 64.0f;
                } else {
                    m_CamPitch = 0.28f;
                    m_CamDist = 52.0f;
                }
            } else if (m_PauseSelection == 3) {
                Audio::AudioEngine::Instance().SetMusicEnabled(!Audio::AudioEngine::Instance().IsMusicEnabled());
            } else if (m_PauseSelection == 4) {
                ResetStage();
                m_TitleScreen = true;
                m_TitleSelection = 0;
            } else if (m_PauseSelection == 5) {
                m_Running = false;
            }
        }
    } else if ((m_Player.GetHealth() <= 0.0f || m_LevelComplete) && !m_TestMode && menuConfirm) {
        Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_OMNITRIX_SELECT);
        ResetStage();
    }

    // PC Mouse Orbit Camera Input (Mouse Look + Scroll Zoom)
    float mdx = 0.0f, mdy = 0.0f;
    HAL_ConsumeMouseDelta(mdx, mdy);
    if (!m_ClassicCameraMode && !m_Paused && !m_TitleScreen) {
        m_CamYaw += mdx * 0.0045f;
        m_CamPitch = std::clamp(m_CamPitch + mdy * 0.0035f, 0.05f, 1.10f);
    }

    float wheel = HAL_ConsumeMouseWheel();
    if (std::abs(wheel) > 0.01f) {
        m_CamDist = std::clamp(m_CamDist - wheel * 5.0f, 22.0f, 110.0f);
    }

    if (!m_TitleScreen && !m_Paused && m_Player.GetHealth() > 0.0f) {
        if (!m_LevelComplete) {
            m_StageTime += dt;
        }
        // Sample terrain height beneath Ben 10
        const Quantum::LevelMap* map = Quantum::StreamManager::Instance().GetCurrentMap();
        float groundHeight = -39.94f;
        if (map) {
            const auto& curPos = m_Player.GetPosition();
            float sampledY = groundHeight;
            if (Quantum::SampleGroundHeight(*map, curPos.x, curPos.z, curPos.y, sampledY)) {
                groundHeight = sampledY;
            }
        }

        // Update Player (Ben 10) Physics, Camera-Relative Input, and Omnitrix State
        m_Player.Update(dt, pad, m_CamYaw, groundHeight);
        if (m_Player.GetCurrentForm() != m_LastForm) {
            m_LastForm = m_Player.GetCurrentForm();
            const auto& tPos = m_Player.GetPosition();
            SpawnParticleBurst({tPos.x, tPos.y + 4.0f, tPos.z}, 16, 0xFF00FF66, 26.0f, 1.3f, 0.55f, -10.0f);
            SpawnShockwave(tPos, 16.0f, 0.35f, 0xFF00FF66);
        }

        // Handle Alien Signature Special Moves (RMB / Triangle)
        if (m_Player.ConsumeSpecialTriggered()) {
            const auto form = m_Player.GetCurrentForm();
            const auto& pPos = m_Player.GetPosition();
            float yaw = m_Player.GetYaw();
            if (form == Game::AlienForm::HEATBLAST) {
                PlayerProjectile proj;
                proj.pos = {pPos.x + std::sin(yaw) * 4.0f, pPos.y + 6.0f, pPos.z + std::cos(yaw) * 4.0f};
                proj.vel = {std::sin(yaw) * 115.0f, 0.0f, std::cos(yaw) * 115.0f};
                proj.life = 1.6f;
                proj.damage = 35.0f;
                m_Projectiles.push_back(proj);
                SpawnParticleBurst(proj.pos, 8, 0xFF00AAFF, 18.0f, 1.1f, 0.35f, -15.0f);
                m_CameraShake = std::max(m_CameraShake, 0.45f);
            } else if (form == Game::AlienForm::WILDVINE) {
                PlayerProjectile bomb;
                bomb.pos = {pPos.x + std::sin(yaw) * 4.0f, pPos.y + 6.5f, pPos.z + std::cos(yaw) * 4.0f};
                bomb.vel = {std::sin(yaw) * 70.0f, 32.0f, std::cos(yaw) * 70.0f};
                bomb.life = 2.2f;
                bomb.damage = 55.0f;
                bomb.gravity = -85.0f;
                bomb.isSeedBomb = true;
                m_Projectiles.push_back(bomb);
                SpawnParticleBurst(bomb.pos, 10, 0xFF22FF44, 18.0f, 1.1f, 0.35f, -15.0f);
                m_CameraShake = std::max(m_CameraShake, 0.55f);
            } else if (form == Game::AlienForm::FOUR_ARMS) {
                SpawnShockwave(pPos, 32.0f, 0.45f, 0xFF0055FF);
                SpawnParticleBurst({pPos.x, pPos.y + 1.5f, pPos.z}, 18, 0xFF00AAFF, 36.0f, 1.4f, 0.5f, -45.0f);
                m_CameraShake = std::max(m_CameraShake, 1.3f);
                for (auto& enemy : m_Enemies) {
                    if (enemy.IsDead()) continue;
                    const auto& ePos = enemy.GetPosition();
                    float dx = ePos.x - pPos.x;
                    float dz = ePos.z - pPos.z;
                    float distSq = dx * dx + dz * dz;
                    if (distSq <= 32.0f * 32.0f) {
                        float dist = std::sqrt(std::max(0.01f, distSq));
                        enemy.TakeDamage(38.0f, {dx / dist, 0.0f, dz / dist});
                        m_Score += 30;
                    }
                }
            } else if (form == Game::AlienForm::XLR8 || form == Game::AlienForm::CANNONBOLT) {
                u32 dashCol = (form == Game::AlienForm::XLR8) ? 0xFFFFCC00 : 0xFFEAEAEA;
                SpawnParticleBurst({pPos.x, pPos.y + 2.5f, pPos.z}, 12, dashCol, 22.0f, 1.1f, 0.4f, -18.0f);
                m_CameraShake = std::max(m_CameraShake, 0.7f);
            } else if (form == Game::AlienForm::BEN_TENNYSON) {
                SpawnParticleBurst({pPos.x, pPos.y + 2.5f, pPos.z}, 10, 0xFF00FF88, 20.0f, 0.95f, 0.35f, -15.0f);
            }
        }

        auto spawnOrbs = [&](const Quantum::Vector3& ePos) {
            for (int k = 0; k < 2; ++k) {
                float angle = static_cast<float>(k) * 3.14159f + m_GameTime;
                EnergyOrb orb;
                orb.pos = {ePos.x, ePos.y + 3.0f, ePos.z};
                orb.vel = {std::cos(angle) * 14.0f, 18.0f, std::sin(angle) * 14.0f};
                orb.life = 22.0f;
                m_Orbs.push_back(orb);
            }
        };

        // Update Enemies (Vilgax Drones AI, Combat, Lasers)
        int aliveDrones = 0;
        for (size_t i = 0; i < m_Enemies.size(); ++i) {
            auto& enemy = m_Enemies[i];
            bool wasDead = enemy.IsDead();
            float prevHp = enemy.GetHealth();
            enemy.Update(dt, m_Player);

            if (enemy.GetHealth() < prevHp) {
                m_ComboCount++;
                m_BestCombo = std::max(m_BestCombo, m_ComboCount);
                m_ComboTimer = 3.5f;
                m_Score += 25;
                m_CameraShake = std::max(m_CameraShake, 0.5f);
                const auto& ePos = enemy.GetPosition();
                SpawnParticleBurst({ePos.x, ePos.y + 5.5f, ePos.z}, 10, 0xFF00FFFF, 28.0f, 1.0f, 0.35f, -35.0f);
            }
            if (!wasDead && enemy.IsDead()) {
                m_Score += 150;
                m_CameraShake = std::max(m_CameraShake, 1.5f);
                const auto& ePos = enemy.GetPosition();
                SpawnParticleBurst({ePos.x, ePos.y + 5.5f, ePos.z}, 20, 0xFF0055FF, 38.0f, 1.6f, 0.65f, -25.0f);
                SpawnShockwave(ePos, 22.0f, 0.4f, 0xFF00AAFF);
                spawnOrbs(ePos);
            }
            if (!enemy.IsDead()) aliveDrones++;
        }

        // Update Player Projectiles (Heatblast Fireballs & Wildvine Seed Bombs)
        for (size_t i = 0; i < m_Projectiles.size(); ) {
            auto& p = m_Projectiles[i];
            p.vel.y += p.gravity * dt;
            p.pos.x += p.vel.x * dt;
            p.pos.y += p.vel.y * dt;
            p.pos.z += p.vel.z * dt;
            p.life -= dt;
            if ((m_FrameCounter % 2) == 0) {
                u32 trailCol = p.isSeedBomb ? 0xFF22DD44 : 0xFF0088FF;
                SpawnParticleBurst(p.pos, 1, trailCol, 6.0f, 0.9f, 0.22f, 5.0f);
            }

            bool hitEnemy = false;
            for (auto& enemy : m_Enemies) {
                if (enemy.IsDead()) continue;
                const auto& ePos = enemy.GetPosition();
                float dx = p.pos.x - ePos.x;
                float dy = p.pos.y - (ePos.y + 5.0f);
                float dz = p.pos.z - ePos.z;
                if (dx * dx + dy * dy + dz * dz < 8.5f * 8.5f) {
                    hitEnemy = true;
                    break;
                }
            }

            bool hitGround = false;
            if (p.isSeedBomb) {
                float projGround = groundHeight;
                if (map) {
                    Quantum::SampleGroundHeight(*map, p.pos.x, p.pos.z, p.pos.y + 4.0f, projGround);
                }
                if (p.pos.y <= projGround + 0.5f) {
                    p.pos.y = projGround + 0.5f;
                    hitGround = true;
                }
            }

            if (p.isSeedBomb && (hitEnemy || hitGround || p.life <= 0.0f)) {
                SpawnShockwave(p.pos, 26.0f, 0.45f, 0xFF22FF44);
                SpawnParticleBurst(p.pos, 22, 0xFF22FF44, 38.0f, 1.5f, 0.55f, -35.0f);
                m_CameraShake = std::max(m_CameraShake, 1.35f);
                Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_PLAYER_SMASH);
                for (auto& enemy : m_Enemies) {
                    if (enemy.IsDead()) continue;
                    const auto& ePos = enemy.GetPosition();
                    float dx = ePos.x - p.pos.x;
                    float dz = ePos.z - p.pos.z;
                    float distSq = dx * dx + dz * dz;
                    if (distSq <= 26.0f * 26.0f) {
                        bool wasDead = enemy.IsDead();
                        float dist = std::sqrt(std::max(0.01f, distSq));
                        enemy.TakeDamage(p.damage, {dx / dist, 0.0f, dz / dist});
                        m_ComboCount++;
                        m_BestCombo = std::max(m_BestCombo, m_ComboCount);
                        m_ComboTimer = 3.5f;
                        m_Score += 40;
                        if (!wasDead && enemy.IsDead()) {
                            m_Score += 150;
                            SpawnShockwave(ePos, 22.0f, 0.4f, 0xFF00AAFF);
                            spawnOrbs(ePos);
                        }
                    }
                }
                m_Projectiles.erase(m_Projectiles.begin() + i);
            } else if (!p.isSeedBomb && hitEnemy) {
                for (auto& enemy : m_Enemies) {
                    if (enemy.IsDead()) continue;
                    const auto& ePos = enemy.GetPosition();
                    float dx = p.pos.x - ePos.x;
                    float dy = p.pos.y - (ePos.y + 5.0f);
                    float dz = p.pos.z - ePos.z;
                    if (dx * dx + dy * dy + dz * dz < 8.5f * 8.5f) {
                        bool wasDead = enemy.IsDead();
                        float vLen = std::sqrt(p.vel.x * p.vel.x + p.vel.z * p.vel.z);
                        Quantum::Vector3 kbDir = (vLen > 0.01f) ? Quantum::Vector3{p.vel.x / vLen, 0.0f, p.vel.z / vLen} : Quantum::Vector3{0.0f, 0.0f, 1.0f};
                        enemy.TakeDamage(p.damage, kbDir);
                        m_ComboCount++;
                        m_BestCombo = std::max(m_BestCombo, m_ComboCount);
                        m_ComboTimer = 3.5f;
                        m_Score += 35;
                        m_CameraShake = std::max(m_CameraShake, 1.1f);
                        SpawnParticleBurst(p.pos, 14, 0xFF0066FF, 32.0f, 1.3f, 0.45f, -30.0f);
                        if (!wasDead && enemy.IsDead()) {
                            m_Score += 150;
                            SpawnShockwave(ePos, 22.0f, 0.4f, 0xFF00AAFF);
                            spawnOrbs(ePos);
                        }
                        break;
                    }
                }
                m_Projectiles.erase(m_Projectiles.begin() + i);
            } else if (p.life <= 0.0f) {
                m_Projectiles.erase(m_Projectiles.begin() + i);
            } else {
                ++i;
            }
        }

        // Update Omnitrix / Health Orbs
        const auto& playerPos = m_Player.GetPosition();
        for (size_t i = 0; i < m_Orbs.size(); ) {
            auto& orb = m_Orbs[i];
            orb.life -= dt;
            orb.vel.y -= 38.0f * dt;
            orb.pos.x += orb.vel.x * dt;
            orb.pos.y += orb.vel.y * dt;
            orb.pos.z += orb.vel.z * dt;

            float orbGround = groundHeight;
            if (map) {
                Quantum::SampleGroundHeight(*map, orb.pos.x, orb.pos.z, orb.pos.y + 4.0f, orbGround);
            }
            if (orb.pos.y < orbGround + 1.5f) {
                orb.pos.y = orbGround + 1.5f;
                orb.vel.y = 0.0f;
                orb.vel.x *= 0.85f;
                orb.vel.z *= 0.85f;
            }

            float dx = playerPos.x - orb.pos.x;
            float dy = (playerPos.y + 4.0f) - orb.pos.y;
            float dz = playerPos.z - orb.pos.z;
            float distSq = dx * dx + dy * dy + dz * dz;
            if (distSq < 26.0f * 26.0f && distSq > 0.01f) {
                float dist = std::sqrt(distSq);
                orb.pos.x += (dx / dist) * 55.0f * dt;
                orb.pos.y += (dy / dist) * 55.0f * dt;
                orb.pos.z += (dz / dist) * 55.0f * dt;
            }
            if (distSq < 6.5f * 6.5f) {
                m_Player.Heal(12.0f);
                m_Player.AddOmnitrixCharge(15.0f);
                m_Score += 50;
                SpawnParticleBurst(orb.pos, 8, 0xFF00FF7F, 18.0f, 0.85f, 0.3f, 12.0f);
                Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_OMNITRIX_SELECT);
                m_Orbs.erase(m_Orbs.begin() + i);
            } else if (orb.life <= 0.0f) {
                m_Orbs.erase(m_Orbs.begin() + i);
            } else {
                ++i;
            }
        }

        if (m_ComboTimer > 0.0f) {
            m_ComboTimer -= dt;
            if (m_ComboTimer <= 0.0f) m_ComboCount = 0;
        }
        m_CameraShake = std::max(0.0f, m_CameraShake - dt * 4.5f);

        // Update 3D Particles
        for (size_t i = 0; i < m_Particles.size(); ) {
            auto& pt = m_Particles[i];
            pt.life -= dt;
            if (pt.life <= 0.0f) {
                m_Particles.erase(m_Particles.begin() + i);
                continue;
            }
            pt.vel.y += pt.gravity * dt;
            pt.pos.x += pt.vel.x * dt;
            pt.pos.y += pt.vel.y * dt;
            pt.pos.z += pt.vel.z * dt;
            ++i;
        }

        // Update Expanding Ground Shockwaves
        for (size_t i = 0; i < m_Shockwaves.size(); ) {
            auto& sw = m_Shockwaves[i];
            sw.life -= dt;
            if (sw.life <= 0.0f || sw.maxLife <= 0.0f) {
                m_Shockwaves.erase(m_Shockwaves.begin() + i);
                continue;
            }
            float progress = 1.0f - (sw.life / sw.maxLife);
            sw.radius = 2.0f + (sw.maxRadius - 2.0f) * progress;
            ++i;
        }

        if (m_WaveBannerTimer > 0.0f) {
            m_WaveBannerTimer = std::max(0.0f, m_WaveBannerTimer - dt);
        }

        // Wave progression & Exit Portal trigger
        if (aliveDrones == 0 && m_Wave == 1) {
            m_Wave = 2;
            m_WaveBannerTimer = 3.5f;
            Quantum::Vector3 bossPos{-75.0f, -39.94f, 155.0f};
            Quantum::Vector3 esc1{-115.0f, -39.94f, 125.0f};
            Quantum::Vector3 esc2{-35.0f, -39.94f, 125.0f};
            m_Enemies.emplace_back(bossPos, Game::EnemyType::COMMANDER_DRONE);
            m_Enemies.emplace_back(esc1, Game::EnemyType::VILGAX_DRONE);
            m_Enemies.emplace_back(esc2, Game::EnemyType::VILGAX_DRONE);
            SpawnShockwave(bossPos, 30.0f, 0.55f, 0xFF0055FF);
            SpawnParticleBurst({bossPos.x, bossPos.y + 6.0f, bossPos.z}, 20, 0xFF00AAFF, 34.0f, 1.5f, 0.55f, -20.0f);
            Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_PORTAL_ACTIVE);
            printf("[Engine] Wave 1 cleared! Spawning Wave 2: Commander Drone + escorts!\n");
        } else if (aliveDrones == 0 && m_Wave >= 2 && !m_PortalActive) {
            m_PortalActive = true;
            Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_PORTAL_ACTIVE);
            printf("[Engine] All Vilgax Drones cleared! Canyon Exit Portal active at (%.1f, %.1f, %.1f)\n",
                   m_ExitPortalPos.x, m_ExitPortalPos.y, m_ExitPortalPos.z);
        }

        // Check Player interaction with Exit Portal
        if (m_PortalActive) {
            const auto& pPos = m_Player.GetPosition();
            float pdx = pPos.x - m_ExitPortalPos.x;
            float pdz = pPos.z - m_ExitPortalPos.z;
            float portalDist = std::sqrt(pdx * pdx + pdz * pdz);

            if (portalDist < 16.0f && !m_LevelComplete) {
                m_LevelComplete = true;
                m_LevelCompleteTimer = 5.0f;
                m_Score += 500;
                Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_LEVEL_COMPLETE);
                printf("[Engine] Player reached Exit Portal! STAGE COMPLETE!\n");
            }
        }

        if (m_LevelComplete) {
            m_LevelCompleteTimer -= dt;
        }

        if (m_Player.GetHealth() < m_LastPlayerHP - 0.1f) {
            Audio::AudioEngine::Instance().PlaySFX(Audio::SFX_PLAYER_HIT);
            m_CameraShake = std::max(m_CameraShake, 0.9f);
        }
        m_LastPlayerHP = m_Player.GetHealth();
    }

    const Quantum::LevelMap* map = Quantum::StreamManager::Instance().GetCurrentMap();

    // Smooth Third-Person Orbit Camera with Level Raycast Clipping
    m_CurrentCamDist += (m_CamDist - m_CurrentCamDist) * std::min(1.0f, 8.0f * dt);
    m_CurrentCamPitch += (m_CamPitch - m_CurrentCamPitch) * std::min(1.0f, 8.0f * dt);

    const auto& pPos = m_Player.GetPosition();
    float lookAhead = (m_TitleScreen || m_ClassicCameraMode) ? 0.0f : 3.5f;
    float targetX = pPos.x + std::sin(m_Player.GetYaw()) * lookAhead;
    float targetY = pPos.y + 8.0f;
    float targetZ = pPos.z + std::cos(m_Player.GetYaw()) * lookAhead;

    float horizDist = m_CurrentCamDist * std::cos(m_CurrentCamPitch);
    float vertDist  = m_CurrentCamDist * std::sin(m_CurrentCamPitch);
    float desiredCamX = targetX - std::sin(m_CamYaw) * horizDist;
    float desiredCamZ = targetZ - std::cos(m_CamYaw) * horizDist;
    float desiredCamY = targetY + vertDist;

    if (map) {
        float clipT = Quantum::ClipCameraRay(*map, targetX, targetY, targetZ,
                                             desiredCamX, desiredCamY, desiredCamZ);
        desiredCamX = targetX + (desiredCamX - targetX) * clipT;
        desiredCamY = targetY + (desiredCamY - targetY) * clipT;
        desiredCamZ = targetZ + (desiredCamZ - targetZ) * clipT;

        float camGroundY = -39.94f;
        if (Quantum::SampleGroundHeight(*map, desiredCamX, desiredCamZ, desiredCamY, camGroundY)) {
            if (desiredCamY < camGroundY + 6.0f) {
                desiredCamY = camGroundY + 6.0f;
            }
        }
    }

    float followSpeed = std::min(1.0f, 10.0f * dt);
    m_Camera.x += (desiredCamX - m_Camera.x) * followSpeed;
    m_Camera.y += (desiredCamY - m_Camera.y) * followSpeed;
    m_Camera.z += (desiredCamZ - m_Camera.z) * followSpeed;

    if (m_CameraShake > 0.01f) {
        m_Camera.x += std::sin(m_GameTime * 55.0f) * m_CameraShake;
        m_Camera.y += std::cos(m_GameTime * 63.0f) * m_CameraShake * 0.7f;
    }

    // Camera look angle (faces Ben)
    float dx = targetX - m_Camera.x;
    float dz = targetZ - m_Camera.z;
    float dy = targetY - m_Camera.y;
    float xzDist = std::sqrt(dx * dx + dz * dz);
    m_Camera.yaw = std::atan2(dx, dz);
    m_Camera.pitch = std::clamp(std::atan2(-dy, std::max(1.0f, xzDist)), -0.35f, 1.15f);

    // Test mode simulated movement
    if (m_TestMode) {
        // Automatically cycle alien form during test mode to verify all states
        if (m_FrameCounter == 30)  m_Player.CycleAlien(1);  // Four Arms
        if (m_FrameCounter == 60)  m_Player.CycleAlien(1);  // Heatblast
        if (m_FrameCounter == 90)  m_Player.CycleAlien(1);  // XLR8
    }
}

void Engine::Render() {
    // 1. Clear Framebuffer to Canyon Night / Atmosphere Color (ABGR)
    HAL_Clear3D(0xFF1B1418);

    // 2. Render 3D Map Geometry (Solid Shaded with Depth Buffer & Lighting)
    const Quantum::LevelMap* map = Quantum::StreamManager::Instance().GetCurrentMap();
    if (map) {
        HAL_Render3DMap(*map, m_Camera, m_WireframeMode);
    }

    // 3. Render Exit Portal / Beacon, Projectiles & Orbs
    HAL_RenderExitPortal(m_ExitPortalPos, m_GameTime, m_Camera, m_PortalActive);
    if (!m_Projectiles.empty()) {
        std::vector<ProjectileVisual> projVisuals;
        projVisuals.reserve(m_Projectiles.size());
        for (const auto& p : m_Projectiles) {
            ProjectileVisual pv;
            pv.pos = p.pos;
            if (p.isSeedBomb) {
                pv.outerColor = 0xFF11AA22;
                pv.innerColor = 0xFF44FF66;
                pv.scale = 1.25f;
            }
            projVisuals.push_back(pv);
        }
        HAL_RenderProjectiles(projVisuals, m_GameTime, m_Camera);
    }
    if (!m_Orbs.empty()) {
        std::vector<Quantum::Vector3> orbPositions;
        orbPositions.reserve(m_Orbs.size());
        for (const auto& o : m_Orbs) orbPositions.push_back(o.pos);
        HAL_RenderOrbs(orbPositions, m_GameTime, m_Camera);
    }

    // 4. Render Enemies (Vilgax Drones + Laser Bolts + 3D Health Bars)
    HAL_RenderEnemies(m_Enemies, m_Camera);

    // 5. Render Player (Ben 10 / Active Alien) in Solid 3D
    HAL_RenderPlayer(m_Player, m_Camera);

    // 6. Render 3D Particles & Ground Shockwaves
    HAL_RenderShockwaves(m_Shockwaves, m_Camera);
    HAL_RenderParticles(m_Particles, m_Camera);

    if (m_TitleScreen) {
        HAL_DrawPanel(78, 52, 324, 174, 0xCC0B1018, 0xFF00FF88);
        HAL_DrawString(148, 66, "BEN 10: PROTECTOR OF EARTH", 0xFF00FF88);
        HAL_DrawString(120, 82, "QUANTUM ENGINE - NATIVE PC PORT (11_01)", 0xFF88CCFF);

        const char* camLabel = m_ClassicCameraMode ? "CAMERA: 2.5D CLASSIC" : "CAMERA: 3D ORBIT";
        const char* bgmLabel = Audio::AudioEngine::Instance().IsMusicEnabled() ? "BGM: ON" : "BGM: OFF";
        const char* opts[4] = { "START GAME", camLabel, bgmLabel, "EXIT" };

        for (int i = 0; i < 4; ++i) {
            int y = 108 + i * 18;
            bool sel = (i == m_TitleSelection);
            if (sel) {
                HAL_DrawPanel(122, y - 3, 236, 14, 0xCC183A28, 0xFF00FF88);
            }
            char line[64];
            snprintf(line, sizeof(line), "%s %s", sel ? ">" : " ", opts[i]);
            HAL_DrawString(140, y, line, sel ? 0xFF00FFFF : 0xFFDDDDDD);
        }

        HAL_DrawString(96, 194, "W/S OR UP/DOWN: SELECT   ENTER/SPACE: CONFIRM", 0xFFAAAAAA);
        HAL_DrawString(92, 208, "IN-GAME: WASD MOVE  LMB/RMB FIGHT  Q/E ALIEN", 0xFF88AAAA);
        return;
    }

    // 6. Render Game HUD (Ben 10 HP, Omnitrix, Alien Indicator)
    HAL_RenderHUD(m_Player);

    // 7. Render Diagnostics & Objective Overlay
    RenderDebugOverlay();

    int totalSecs = static_cast<int>(m_StageTime);
    int mins = totalSecs / 60;
    int secs = totalSecs % 60;
    char summaryBuf[96];
    snprintf(summaryBuf, sizeof(summaryBuf), "SCORE:%d  BEST COMBO:x%d  TIME:%02d:%02d",
             m_Score, m_BestCombo, mins, secs);

    // 8. Render Status Banners (Pause / Defeat / Victory)
    if (m_Paused) {
        HAL_DrawPanel(112, 54, 256, 152, 0xD40B1018, 0xFF00FFFF);
        HAL_DrawString(212, 64, "PAUSED", 0xFF00FFFF);

        const char* camLabel = m_ClassicCameraMode ? "CAMERA: 2.5D CLASSIC" : "CAMERA: 3D ORBIT";
        const char* bgmLabel = Audio::AudioEngine::Instance().IsMusicEnabled() ? "BGM: ON" : "BGM: OFF";
        const char* opts[6] = {
            "RESUME",
            "RESTART STAGE",
            camLabel,
            bgmLabel,
            "RETURN TO TITLE",
            "QUIT GAME"
        };

        for (int i = 0; i < 6; ++i) {
            int y = 84 + i * 17;
            bool sel = (i == m_PauseSelection);
            if (sel) {
                HAL_DrawPanel(130, y - 3, 220, 13, 0xCC183040, 0xFF00FFFF);
            }
            char line[64];
            snprintf(line, sizeof(line), "%s %s", sel ? ">" : " ", opts[i]);
            HAL_DrawString(146, y, line, sel ? 0xFF00FF88 : 0xFFDDDDDD);
        }
        HAL_DrawString(128, 190, "ESC/P: RESUME   ENTER/SPACE: SELECT", 0xFFAAAAAA);
    } else if (m_Player.GetHealth() <= 0.0f) {
        HAL_DrawPanel(84, 86, 312, 82, 0xD4180A0C, 0xFF2020FF);
        HAL_DrawString(138, 98, "OMNITRIX DEPLETED - DEFEATED!", 0xFF4444FF);
        HAL_DrawString(104, 118, summaryBuf, 0xFFFFFFFF);
        HAL_DrawString(114, 140, "ENTER / R: RETRY     ESC: TITLE", 0xFF88CCFF);
    } else if (m_LevelComplete) {
        HAL_DrawPanel(84, 82, 312, 92, 0xD40A1A10, 0xFF00FF88);
        HAL_DrawString(166, 94, "STAGE 1-1 CLEARED!", 0xFF00FF88);
        HAL_DrawString(104, 114, summaryBuf, 0xFF00FFFF);
        HAL_DrawString(124, 132, "NEXT AREA: 11_02 CATSKILL MOUNTAINS", 0xFFFFFFFF);
        HAL_DrawString(112, 150, "ENTER / R: REPLAY    ESC: TITLE", 0xFF88CCFF);
    } else if (m_WaveBannerTimer > 0.0f) {
        HAL_DrawPanel(128, 56, 224, 20, 0xCC0A1824, 0xFF00CCFF);
        HAL_DrawString(154, 62, "WAVE 2: COMMANDER DRONE!", 0xFF00CCFF);
    }
}

void Engine::RenderDebugOverlay() {
    u32* fb = HAL_GetDebugFramebuffer();
    if (!fb) return;

    int aliveDrones = 0;
    for (const auto& e : m_Enemies) if (!e.IsDead()) aliveDrones++;

    // Top-center objective & wave panel
    HAL_DrawPanel(138, 6, 228, 36, 0xB810141C, 0xFF2B4C5E);
    char waveBuf[64];
    snprintf(waveBuf, sizeof(waveBuf), "STAGE 1-1 | WAVE %d/2 | DRONES:%d", m_Wave, aliveDrones);
    HAL_DrawString(144, 11, waveBuf, 0xFF00FF88);

    if (m_LevelComplete) {
        HAL_DrawString(144, 25, "OBJ: MISSION COMPLETE!", 0xFF00FF00);
    } else if (m_PortalActive) {
        HAL_DrawString(144, 25, "OBJ: ENTER EXIT PORTAL BEACON", 0xFF00FF7F);
    } else {
        HAL_DrawString(144, 25, "OBJ: DEFEAT ALL VILGAX DRONES", 0xFFFFAA00);
    }

    // Top-right score, time & mode pill
    HAL_DrawPanel(370, 6, 104, 36, 0xB810141C, 0xFF2B4C5E);
    int totalSecs = static_cast<int>(m_StageTime);
    char rightTop[48];
    snprintf(rightTop, sizeof(rightTop), "SCR:%d %02d:%02d", m_Score, totalSecs / 60, totalSecs % 60);
    HAL_DrawString(375, 11, rightTop, 0xFF88CCFF);

    char rightBot[48];
    snprintf(rightBot, sizeof(rightBot), "CAM:%s BGM:%s",
             m_ClassicCameraMode ? "2.5D" : "3D",
             Audio::AudioEngine::Instance().IsMusicEnabled() ? "ON" : "OFF");
    HAL_DrawString(375, 25, rightBot, 0xFFCCCCCC);

    if (m_ComboCount >= 2) {
        HAL_DrawPanel(6, 72, 92, 16, 0xC0101824, 0xFF00CCFF);
        char cBuf[32];
        snprintf(cBuf, sizeof(cBuf), "COMBO x%d!", m_ComboCount);
        HAL_DrawString(12, 76, cBuf, 0xFF00CCFF);
    }

    // Analog Stick Input Visualizer (Bottom-Right radar)
    SceCtrlData pad;
    sceCtrlReadBufferPositive(&pad, 1);

    int center_x = PSP_SCREEN_WIDTH - 25;
    int center_y = PSP_SCREEN_HEIGHT - 25;
    int stick_off_x = (int)((pad.Lx - 128) * 0.12f);
    int stick_off_y = (int)((pad.Ly - 128) * 0.12f);

    // Draw circular boundary
    for (int dy = -15; dy <= 15; ++dy) {
        for (int dx = -15; dx <= 15; ++dx) {
            int dsq = dx * dx + dy * dy;
            if (dsq >= 13 * 13 && dsq <= 15 * 15) {
                int px = center_x + dx;
                int py = center_y + dy;
                if (px >= 0 && px < PSP_SCREEN_WIDTH && py >= 0 && py < PSP_SCREEN_HEIGHT) {
                    fb[py * PSP_SCREEN_BUFFER_WIDTH + px] = 0xFF448844;
                }
            }
        }
    }

    // Draw cursor
    for (int dy = -2; dy <= 2; ++dy) {
        for (int dx = -2; dx <= 2; ++dx) {
            int px = center_x + stick_off_x + dx;
            int py = center_y + stick_off_y + dy;
            if (px >= 0 && px < PSP_SCREEN_WIDTH && py >= 0 && py < PSP_SCREEN_HEIGHT) {
                fb[py * PSP_SCREEN_BUFFER_WIDTH + px] = 0xFF00FF00;
            }
        }
    }
}

void Engine::ResetStage() {
    Quantum::Vector3 spawnPos;
    m_StratWad.GetPlayerSpawn(spawnPos);
    m_Player.Reset(spawnPos);

    auto enemySpawns = m_StratWad.GetEnemies();
    m_Enemies.clear();
    for (const auto& spawn : enemySpawns) {
        m_Enemies.emplace_back(spawn.position, Game::EnemyType::VILGAX_DRONE);
    }
    if (m_Enemies.size() < 3) {
        m_Enemies.emplace_back(Quantum::Vector3{-85.0f, -39.94f, -40.0f});
        m_Enemies.emplace_back(Quantum::Vector3{-135.0f, -39.94f, 47.0f});
        m_Enemies.emplace_back(Quantum::Vector3{-40.0f, -39.94f, -90.0f});
    }

    m_PortalActive = false;
    m_LevelComplete = false;
    m_LevelCompleteTimer = 0.0f;
    m_Wave = 1;
    m_WaveBannerTimer = 0.0f;
    m_Paused = false;
    m_PauseSelection = 0;
    m_LastPlayerHP = m_Player.GetMaxHealth();
    m_Projectiles.clear();
    m_Orbs.clear();
    m_Particles.clear();
    m_Shockwaves.clear();
    m_LastForm = m_Player.GetCurrentForm();
    m_ComboCount = 0;
    m_BestCombo = 0;
    m_Score = 0;
    m_ComboTimer = 0.0f;
    m_StageTime = 0.0f;
    m_CameraShake = 0.0f;

    m_CurrentCamPitch = m_ClassicCameraMode ? 0.36f : m_CamPitch;
    m_CurrentCamDist = m_ClassicCameraMode ? 64.0f : m_CamDist;
    m_Camera.yaw = m_ClassicCameraMode ? 0.0f : m_CamYaw;
    m_Camera.pitch = m_ClassicCameraMode ? 0.36f : 0.25f;
    m_Camera.fov = 60.0f;
    m_Camera.x = spawnPos.x;
    m_Camera.y = spawnPos.y + 25.0f;
    m_Camera.z = spawnPos.z - 50.0f;
}

void Engine::SpawnParticleBurst(const Quantum::Vector3& origin, int count, u32 color,
                                float speed, float size, float life, float gravity) {
    for (int i = 0; i < count; ++i) {
        if (m_Particles.size() >= 240) {
            m_Particles.erase(m_Particles.begin());
        }
        float a = (static_cast<float>(i) / std::max(1, count)) * 6.2831853f + m_GameTime * 7.3f;
        float pitch = 0.25f + 0.65f * ((i % 3) * 0.5f);
        Particle3D pt;
        pt.pos = origin;
        pt.vel = {
            std::cos(a) * speed,
            speed * pitch,
            std::sin(a) * speed
        };
        pt.life = life * (0.8f + 0.2f * (i % 2));
        pt.maxLife = pt.life;
        pt.size = size;
        pt.gravity = gravity;
        pt.color = color;
        m_Particles.push_back(pt);
    }
}

void Engine::SpawnShockwave(const Quantum::Vector3& origin, float maxRadius, float life, u32 color) {
    Shockwave3D sw;
    sw.pos = origin;
    sw.radius = 2.0f;
    sw.maxRadius = maxRadius;
    sw.life = life;
    sw.maxLife = life;
    sw.color = color;
    m_Shockwaves.push_back(sw);
}
