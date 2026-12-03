#pragma once
#include "Player.hpp"
#include "Level.hpp"
#include "ParticleSystem.hpp"
#include "AudioEngine.hpp"
#include "InputManager.hpp"
#include "CollisionEngine.hpp"
#include "Constants.hpp"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <memory>

// ============================================================
// Game — Main game class, owns everything
// (OOP: Composition — Game HAS a Player, Level, ParticleSystem, etc.)
// (Design Pattern: State pattern for game states)
// ============================================================

class Game {
public:
    Game();
    void run();

private:
    // ---- State machine (OOP: Enum Class) ----
    enum class GameState {
        MENU,
        INTRO_STORY,
        LEVEL_SELECT,
        PLAYING,
        DEAD,
        RESPAWNING,
        WIN_LEVEL,
        BETWEEN_LEVELS,
        WIN_GAME
    };
    GameState state = GameState::MENU;

    // ---- Core systems (OOP: Composition) ----
    sf::RenderWindow window;
    sf::Font font;
    Player player;
    LevelManager levelManager;
    ParticleSystem particles;
    Level currentLevel;
    int currentLevelIndex = 0;
    int totalDeaths = 0;

    // ---- Level Progression & Level Select ----
    int highestUnlockedLevel = 0;
    int lastPlayedLevel = 0;
    std::vector<bool> levelCompleted;
    std::vector<int> levelDeaths;
    int selectedLevelIndex = 0;

    // ---- Save & Load system (persistent progress) ----
    void saveGame();
    bool loadGame();

    // ---- Mobile Touch Controls (Level Devil Style) ----
    bool touchLeftHeld = false;
    bool touchRightHeld = false;
    bool touchJumpHeld = false;
    void handlePointerInput(float x, float y, bool isDown);
    void releasePointerInput();
    void drawTouchControls();

    // ---- Timing ----
    float deathTimer = 0;
    float winTimer = 0;
    float gameTime = 0;

    // ---- Screen effects & Transitions ----
    float shakeAmount = 0;
    float shakeTimer = 0;
    float wipeProgress = 0;
    int wipeDirection = 0;  // 0=none, 1=closing, -1=opening
    GameState pendingNextState = GameState::PLAYING;
    bool reloadOnWipe = false;
    int targetLevelOnWipe = -1;

    // Transition card info
    std::string transitionTitle;
    std::string transitionSubtitle;
    std::string transitionDsa;
    float transitionCardTimer = 0;

    // ---- Death messages ----
    std::string deathLine;
    static const std::vector<std::string> DEATH_LINES;

    // ---- Theme ----
    bool darkTheme = false; // Default to Level Devil's signature warm parchment theme
    struct Theme {
        sf::Color paper, grid;
        sf::Color solid, solidTop;
        sf::Color danger, accent;
        sf::Color door, doorInner;
        sf::Color hudBg, hudText;
        sf::Color blood, bloodDark;
        sf::Color overlayText;
    };
    Theme theme;
    void applyTheme();

    // ---- Game loop phases ----
    void processEvents();
    void update(float dt);
    void render();

    // ---- State-specific updates ----
    void updateMenu(float dt);
    void updateStoryIntro(float dt);
    void updateLevelSelect(float dt);
    void updatePlaying(float dt);
    void updateDead(float dt);
    void updateWinLevel(float dt);
    void updateWinGame(float dt);

    // ---- Story Intro (GBA Style) ----
    struct StorySlide {
        std::string speaker;
        std::string subtitle;
        std::string text;
        std::string expression; // "crying", "phone", "panic", "warning", "sprint"
    };
    std::vector<StorySlide> storySlides;
    int currentStorySlide = 0;
    float storyTypewriterTimer = 0.0f;
    int storyCharsVisible = 0;
    bool storyTypingFinished = false;
    float storyPhoneRingingTimer = 0.0f;
    sf::Texture texGbaBg;
    sf::Texture texGbaPortrait;
    bool hasGbaTextures = false;
    bool loadStoryTextures();
    void initStory();
    void startStoryIntro();
    void advanceStorySlide();

    // ---- Game actions ----
    void loadLevel(int index);
    void startGame(int startLevel = 0);
    void restartLevelInstant();
    void killPlayer();
    void winLevel();
    void shake(float amount, float duration);
    void startWipe(GameState nextState, bool reloadCurrent = false, int targetLevel = -1);

    // ---- Collision helpers ----
    std::vector<AABB> collectAllSolids() const;
    std::vector<AABB> collectAllKillZones() const;

    // ---- Rendering helpers ----
    void drawBackground();
    void drawLevel();
    void drawHUD();
    void drawMenu();
    void drawStoryIntro();
    void drawLevelSelect();
    void drawDeathOverlay();
    void drawWinOverlay();
    void drawWinGameScreen();
    void drawWipe();
    void drawText(const std::string& text, float x, float y,
                  int size, sf::Color color, bool centered = false);
    void drawCapsule(float x, float y, float w, float h,
                     sf::Color fill, sf::Color outline, float outlineThickness = 0);

    // ---- Font loading ----
    bool loadFont();
};
