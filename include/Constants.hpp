#pragma once

// ============================================================
// AlgoTrap — Game Constants
// Physics tuned from studying reference platformer implementations
// ============================================================

namespace Constants {

// Window
constexpr int WINDOW_W = 960;
constexpr int WINDOW_H = 540;
constexpr const char* GAME_TITLE = "bachhaooo!!!";
constexpr int FPS = 60;
constexpr float FIXED_DT = 1.0f / FPS;

// Player dimensions
constexpr float PLAYER_W = 26.0f;
constexpr float PLAYER_H = 32.0f;

// Player physics — tuned for responsive, snappy platforming
constexpr float MOVE_SPEED       = 265.0f;   // target horizontal speed
constexpr float GROUND_ACCEL     = 2600.0f;  // ground acceleration
constexpr float AIR_ACCEL        = 1800.0f;  // air acceleration (slightly less control)
constexpr float GRAVITY          = 2150.0f;  // downward acceleration
constexpr float JUMP_VELOCITY    = -645.0f;  // initial jump speed (negative = up)
constexpr float TERMINAL_VEL     = 980.0f;   // max fall speed
constexpr float COYOTE_TIME      = 0.10f;    // grace period after leaving ground
constexpr float JUMP_BUFFER      = 0.12f;    // pre-land jump buffer
constexpr float JUMP_CUT_VEL     = -220.0f;  // velocity cap when jump released early

// Trap physics
constexpr float COLLAPSE_GRAVITY = 2400.0f;
constexpr float FALLBLOCK_GRAVITY= 3000.0f;
constexpr float CRUSHER_SLAM     = 1500.0f;
constexpr float CRUSHER_RISE     = 240.0f;
constexpr float SAW_SPEED        = 130.0f;
constexpr float SPRING_POWER     = -980.0f;
constexpr float CONVEYOR_FORCE   = 150.0f;

// Timing
constexpr float DEATH_DURATION   = 0.85f;
constexpr float WIN_DELAY        = 0.80f;
constexpr float SHAKE_DECAY      = 4.0f;

// Grid
constexpr float TILE = 48.0f;

} // namespace Constants
