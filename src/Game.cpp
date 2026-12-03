#include "Game.hpp"
#include "Constants.hpp"
#include "Vec2.hpp"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <optional>

using namespace Constants;

// ============================================================
// Death messages — shown on screen after dying
// ============================================================

const std::vector<std::string> Game::DEATH_LINES = {
    "OUCH.", "LOL.", "SKILL ISSUE.", "SO CLOSE.", "AGAIN?",
    "PERFECTLY PLANNED.", "THE ALGORITHM WINS.", "CLASSIC.",
    "WHO PUT THAT THERE?", "OOPS.", "TRY WALKING SLOWER.",
    "THAT ONE'S ON YOU.", "NICE ONE.", "CALCULATED.",
    "DATA STRUCTURE: DESTROYED.", "SEGMENTATION FAULT.",
    "INDEX OUT OF BOUNDS."
};

// ============================================================
// Constructor & Setup
// ============================================================

Game::Game()
    : window(sf::VideoMode({WINDOW_W, WINDOW_H}), GAME_TITLE,
             sf::Style::Titlebar | sf::Style::Close) {
    window.setFramerateLimit(FPS);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    int totalLvls = levelManager.getLevelCount();
    levelCompleted.assign(totalLvls, false);
    levelDeaths.assign(totalLvls, 0);

    loadFont();
    applyTheme();
    AudioEngine::instance().init();
    loadStoryTextures();
    initStory();
    if (!loadGame()) {
        startStoryIntro();
    } else {
        state = GameState::MENU;
    }
}

bool Game::loadFont() {
    // Prioritize clean, bold fonts installed on the system
    const char* fontPaths[] = {
        "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/TTF/JetBrainsMonoNerdFont-Bold.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/home/raj/.local/share/fonts/JetBrainsMono/JetBrainsMonoNerdFont-Bold.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/dejavu-sans-fonts/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
        "/usr/share/fonts/liberation-sans/LiberationSans-Bold.ttf",
        "/usr/share/fonts/TTF/LiberationSans-Bold.ttf",
        "/usr/share/fonts/noto/NotoSans-Bold.ttf",
        "/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf"
    };

    for (const auto* path : fontPaths) {
        if (font.openFromFile(path)) return true;
    }
    return false;
}

void Game::applyTheme() {
    if (darkTheme) {
        // Sleek Midnight / Dark Theme
        theme.paper      = sf::Color(18, 20, 27);
        theme.grid       = sf::Color(32, 36, 48, 90);
        theme.solid      = sf::Color(34, 38, 52);
        theme.solidTop   = sf::Color(64, 72, 94);
        theme.danger     = sf::Color(255, 75, 85);
        theme.accent     = sf::Color(255, 192, 42);
        theme.door       = sf::Color(255, 192, 42);
        theme.doorInner  = sf::Color(18, 20, 28);
        theme.hudBg      = sf::Color(26, 30, 42, 235);
        theme.hudText    = sf::Color(240, 243, 250);
        theme.blood      = sf::Color(255, 75, 85);
        theme.bloodDark  = sf::Color(180, 40, 50);
        theme.overlayText = sf::Color(240, 243, 250);
    } else {
        // Classic Level Devil Warm Sand / Parchment Theme
        theme.paper      = sf::Color(234, 228, 214);
        theme.grid       = sf::Color(218, 211, 196, 95);
        theme.solid      = sf::Color(28, 31, 38);
        theme.solidTop   = sf::Color(54, 60, 74);
        theme.danger     = sf::Color(232, 54, 68);
        theme.accent     = sf::Color(255, 184, 0);
        theme.door       = sf::Color(255, 184, 0);
        theme.doorInner  = sf::Color(36, 26, 6);
        theme.hudBg      = sf::Color(28, 31, 38, 230);
        theme.hudText    = sf::Color(245, 245, 250);
        theme.blood      = sf::Color(232, 54, 68);
        theme.bloodDark  = sf::Color(155, 28, 38);
        theme.overlayText = sf::Color(28, 31, 38);
    }

    // Propagate theme colors to all game objects
    GameObject::themeSolid     = theme.solid;
    GameObject::themeSolidTop  = theme.solidTop;
    GameObject::themeDanger    = theme.danger;
    GameObject::themeAccent    = theme.accent;
    GameObject::themeDoor      = theme.door;
    GameObject::themeDoorInner = theme.doorInner;
}

// ============================================================
// Main Game Loop
// ============================================================

void Game::run() {
    sf::Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f; // Cap delta to prevent physics glitches

        processEvents();
        update(dt);
        render();
    }
}

// ============================================================
// Event Processing
// ============================================================

void Game::processEvents() {
    InputManager& input = InputManager::instance();
    input.clearOneShots();

    while (const std::optional<sf::Event> eventOpt = window.pollEvent()) {
        const sf::Event& event = eventOpt.value();

        if (event.is<sf::Event::Closed>()) {
            window.close();
        }
        else if (const auto* mouseBtn = event.getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseBtn->button == sf::Mouse::Button::Left) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                float mx = static_cast<float>(mousePos.x);
                float my = static_cast<float>(mousePos.y);

                // Menu mouse clicks
                if (state == GameState::MENU) {
                    float cx = WINDOW_W / 2.0f;
                    // Play story / Continue button
                    if (mx >= cx - 130 && mx <= cx + 130 && my >= 256 && my <= 306) {
                        if (highestUnlockedLevel > 0) {
                            startGame(lastPlayedLevel);
                        } else {
                            startStoryIntro();
                        }
                    }
                    // Level select button
                    else if (mx >= cx - 130 && mx <= cx + 130 && my >= 310 && my <= 352) {
                        selectedLevelIndex = highestUnlockedLevel;
                        state = GameState::LEVEL_SELECT;
                    }
                    // Prologue Story button
                    else if (mx >= cx - 130 && mx <= cx + 130 && my >= 356 && my <= 400) {
                        startStoryIntro();
                    }
                }
                // Intro story clicks
                else if (state == GameState::INTRO_STORY) {
                    if ((mx >= 20 && mx <= 165 && my >= 12 && my <= 52) ||
                        (mx >= WINDOW_W - 175 && mx <= WINDOW_W - 35 && my >= 15 && my <= 45)) {
                        startGame(0);
                    } else {
                        advanceStorySlide();
                    }
                }
                // Level select mouse clicks
                else if (state == GameState::LEVEL_SELECT) {
                    float startX = 42.0f;
                    float startY = 104.0f;
                    float cardW  = 210.0f;
                    float cardH  = 80.0f;
                    float gapX   = 14.0f;
                    float gapY   = 12.0f;
                    int   currentTier = selectedLevelIndex / 12;

                    // Tier Tab Header clicks
                    if (my >= 62 && my <= 92) {
                        if (mx >= 60 && mx <= 320) {
                            selectedLevelIndex = 0;
                        } else if (mx >= 350 && mx <= 610) {
                            selectedLevelIndex = 12;
                        } else if (mx >= 640 && mx <= 900) {
                            selectedLevelIndex = 24;
                        }
                    }

                    // Prev / Next Tier buttons
                    if (my >= 392 && my <= 424) {
                        if (mx >= 60 && mx <= 230) {
                            selectedLevelIndex = std::max(0, selectedLevelIndex - 12);
                        } else if (mx >= 730 && mx <= 900) {
                            selectedLevelIndex = std::min(levelManager.getLevelCount() - 1, selectedLevelIndex + 12);
                        }
                    }

                    // Cards in active tier (12 cards)
                    for (int slot = 0; slot < 12; ++slot) {
                        int i = currentTier * 12 + slot;
                        if (i >= levelManager.getLevelCount()) break;

                        int col = slot % 4;
                        int row = slot / 4;
                        float cx = startX + col * (cardW + gapX);
                        float cy = startY + row * (cardH + gapY);

                        if (mx >= cx && mx <= cx + cardW && my >= cy && my <= cy + cardH) {
                            selectedLevelIndex = i;
                            if (i <= highestUnlockedLevel) {
                                startGame(i);
                            }
                            break;
                        }
                    }

                    // Back button
                    if (mx >= WINDOW_W / 2.0f - 80 && mx <= WINDOW_W / 2.0f + 80
                        && my >= 465 && my <= 500) {
                        state = GameState::MENU;
                    }
                }
                // Dead state mouse click = instant retry
                else if (state == GameState::DEAD) {
                    restartLevelInstant();
                }
                // In-Game top HUD clicks & mobile buttons
                else if (state == GameState::PLAYING) {
                    if (mx >= WINDOW_W - 170 && mx <= WINDOW_W - 16 && my >= 8 && my <= 48) {
                        selectedLevelIndex = currentLevelIndex;
                        state = GameState::LEVEL_SELECT;
                    } else {
                        handlePointerInput(mx, my, true);
                    }
                }
            }
        }
        else if (const auto* mouseRel = event.getIf<sf::Event::MouseButtonReleased>()) {
            if (mouseRel->button == sf::Mouse::Button::Left && state == GameState::PLAYING) {
                releasePointerInput();
            }
        }
        else if (const auto* mouseMove = event.getIf<sf::Event::MouseMoved>()) {
            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && state == GameState::PLAYING) {
                handlePointerInput(static_cast<float>(mouseMove->position.x),
                                   static_cast<float>(mouseMove->position.y), true);
            }
        }
        else if (const auto* touchBegan = event.getIf<sf::Event::TouchBegan>()) {
            float tx = static_cast<float>(touchBegan->position.x);
            float ty = static_cast<float>(touchBegan->position.y);
            if (state == GameState::PLAYING) {
                if (tx >= WINDOW_W - 170 && tx <= WINDOW_W - 16 && ty >= 8 && ty <= 48) {
                    selectedLevelIndex = currentLevelIndex;
                    state = GameState::LEVEL_SELECT;
                } else {
                    handlePointerInput(tx, ty, true);
                }
            } else if (state == GameState::DEAD) {
                restartLevelInstant();
            } else if (state == GameState::INTRO_STORY) {
                advanceStorySlide();
            }
        }
        else if (const auto* touchMoved = event.getIf<sf::Event::TouchMoved>()) {
            if (state == GameState::PLAYING) {
                handlePointerInput(static_cast<float>(touchMoved->position.x),
                                   static_cast<float>(touchMoved->position.y), true);
            }
        }
        else if (const auto* touchEnded = event.getIf<sf::Event::TouchEnded>()) {
            if (state == GameState::PLAYING) {
                releasePointerInput();
            }
        }
        else if (const auto* keyPress = event.getIf<sf::Event::KeyPressed>()) {
            input.handleKeyPress(keyPress->code);

            // ---- State-specific Key Actions ----

            if (state == GameState::MENU) {
                if (keyPress->code == sf::Keyboard::Key::Space ||
                    keyPress->code == sf::Keyboard::Key::Enter) {
                    if (highestUnlockedLevel > 0) {
                        startGame(lastPlayedLevel);
                    } else {
                        startStoryIntro();
                    }
                } else if (keyPress->code == sf::Keyboard::Key::L) {
                    selectedLevelIndex = highestUnlockedLevel;
                    state = GameState::LEVEL_SELECT;
                } else if (keyPress->code == sf::Keyboard::Key::S) {
                    startStoryIntro();
                }
            }
            else if (state == GameState::INTRO_STORY) {
                if (keyPress->code == sf::Keyboard::Key::Escape ||
                    keyPress->code == sf::Keyboard::Key::S) {
                    startGame(0);
                } else if (keyPress->code == sf::Keyboard::Key::Space ||
                           keyPress->code == sf::Keyboard::Key::Enter ||
                           keyPress->code == sf::Keyboard::Key::Z ||
                           keyPress->code == sf::Keyboard::Key::Right) {
                    advanceStorySlide();
                }
            }
            else if (state == GameState::LEVEL_SELECT) {
                int count = levelManager.getLevelCount();
                if (keyPress->code == sf::Keyboard::Key::Left || keyPress->code == sf::Keyboard::Key::A) {
                    selectedLevelIndex = (selectedLevelIndex > 0) ? selectedLevelIndex - 1 : count - 1;
                } else if (keyPress->code == sf::Keyboard::Key::Right || keyPress->code == sf::Keyboard::Key::D) {
                    selectedLevelIndex = (selectedLevelIndex + 1) % count;
                } else if (keyPress->code == sf::Keyboard::Key::Up || keyPress->code == sf::Keyboard::Key::W) {
                    if (selectedLevelIndex >= 4) selectedLevelIndex -= 4;
                } else if (keyPress->code == sf::Keyboard::Key::Down || keyPress->code == sf::Keyboard::Key::S) {
                    if (selectedLevelIndex + 4 < count) selectedLevelIndex += 4;
                } else if (keyPress->code == sf::Keyboard::Key::Q || keyPress->code == sf::Keyboard::Key::PageUp) {
                    selectedLevelIndex = std::max(0, selectedLevelIndex - 12);
                } else if (keyPress->code == sf::Keyboard::Key::E || keyPress->code == sf::Keyboard::Key::PageDown) {
                    selectedLevelIndex = std::min(count - 1, selectedLevelIndex + 12);
                } else if (keyPress->code == sf::Keyboard::Key::Space || keyPress->code == sf::Keyboard::Key::Enter) {
                    if (selectedLevelIndex <= highestUnlockedLevel) {
                        startGame(selectedLevelIndex);
                    }
                } else if (keyPress->code == sf::Keyboard::Key::Escape || keyPress->code == sf::Keyboard::Key::B) {
                    state = GameState::MENU;
                }
            }
            else if (state == GameState::PLAYING) {
                if (keyPress->code == sf::Keyboard::Key::R) {
                    restartLevelInstant();
                } else if (keyPress->code == sf::Keyboard::Key::L || keyPress->code == sf::Keyboard::Key::Escape) {
                    selectedLevelIndex = currentLevelIndex;
                    state = GameState::LEVEL_SELECT;
                }
            }
            else if (state == GameState::DEAD) {
                // Instant restart on R, Space, or Enter
                if (keyPress->code == sf::Keyboard::Key::R ||
                    keyPress->code == sf::Keyboard::Key::Space ||
                    keyPress->code == sf::Keyboard::Key::Enter) {
                    restartLevelInstant();
                } else if (keyPress->code == sf::Keyboard::Key::L || keyPress->code == sf::Keyboard::Key::Escape) {
                    selectedLevelIndex = currentLevelIndex;
                    state = GameState::LEVEL_SELECT;
                }
            }
            else if (state == GameState::WIN_GAME) {
                if (keyPress->code == sf::Keyboard::Key::Space ||
                    keyPress->code == sf::Keyboard::Key::Enter ||
                    keyPress->code == sf::Keyboard::Key::Escape) {
                    state = GameState::MENU;
                }
            }
        }
        else if (const auto* keyRelease = event.getIf<sf::Event::KeyReleased>()) {
            input.handleKeyRelease(keyRelease->code);
            if (state == GameState::PLAYING) {
                if (keyRelease->code == sf::Keyboard::Key::Space ||
                    keyRelease->code == sf::Keyboard::Key::Up ||
                    keyRelease->code == sf::Keyboard::Key::W) {
                    player.releaseJump();
                }
            }
        }
    }

    // Global keyboard toggles
    if (input.isMutePressed()) {
        AudioEngine::instance().toggleMute();
    }
    if (input.isThemePressed()) {
        darkTheme = !darkTheme;
        applyTheme();
    }
}

// ============================================================
// Update — State Machine
// ============================================================

void Game::update(float dt) {
    gameTime += dt;
    InputManager::instance().update(dt);
    AudioEngine::instance().update();
    particles.update(dt);

    // Screen shake decay
    shakeTimer = std::max(0.0f, shakeTimer - dt);
    if (shakeTimer <= 0) shakeAmount = 0;

    // Wipe transition execution
    if (wipeDirection != 0) {
        wipeProgress += wipeDirection * dt * 3.8f;
        if (wipeDirection > 0 && wipeProgress >= 1.0f) {
            wipeProgress = 1.0f;
            wipeDirection = -1; // Begin opening wipe

            // Midpoint actions: execute level load and transition state
            if (targetLevelOnWipe >= 0) {
                loadLevel(targetLevelOnWipe);
                targetLevelOnWipe = -1;
            } else if (reloadOnWipe) {
                loadLevel(currentLevelIndex);
                reloadOnWipe = false;
            }
            state = pendingNextState;
        } else if (wipeDirection < 0 && wipeProgress <= 0.0f) {
            wipeProgress = 0.0f;
            wipeDirection = 0;
        }
    }

    switch (state) {
        case GameState::MENU:
            updateMenu(dt);
            break;
        case GameState::INTRO_STORY:
            updateStoryIntro(dt);
            break;
        case GameState::LEVEL_SELECT:
            updateLevelSelect(dt);
            break;
        case GameState::PLAYING:
            updatePlaying(dt);
            break;
        case GameState::DEAD:
            updateDead(dt);
            break;
        case GameState::RESPAWNING:
            // Handled reliably by wipe midpoint transition
            break;
        case GameState::WIN_LEVEL:
            updateWinLevel(dt);
            break;
        case GameState::BETWEEN_LEVELS:
            // Handled reliably by wipe midpoint transition
            break;
        case GameState::WIN_GAME:
            updateWinGame(dt);
            break;
    }
}

void Game::updateMenu(float dt) {
    (void)dt;
}

void Game::updateStoryIntro(float dt) {
    storyPhoneRingingTimer += dt;
    if (currentStorySlide < 0 || currentStorySlide >= static_cast<int>(storySlides.size())) {
        return;
    }

    const auto& slide = storySlides[currentStorySlide];
    if (!storyTypingFinished) {
        storyTypewriterTimer += dt;
        int targetChars = static_cast<int>(storyTypewriterTimer * 46.0f); // 46 chars/sec
        if (targetChars > storyCharsVisible) {
            storyCharsVisible = targetChars;
            if (storyCharsVisible % 4 == 0) {
                AudioEngine::instance().playPop();
            }
        }
        if (storyCharsVisible >= static_cast<int>(slide.text.size())) {
            storyCharsVisible = static_cast<int>(slide.text.size());
            storyTypingFinished = true;
        }
    }
}

void Game::updateLevelSelect(float dt) {
    (void)dt;
}

void Game::updatePlaying(float dt) {
    InputManager& input = InputManager::instance();

    // Player input (Keyboard + Mobile On-Screen Buttons)
    int dir = 0;
    if (input.isLeftHeld() || touchLeftHeld) dir -= 1;
    if (input.isRightHeld() || touchRightHeld) dir += 1;
    player.move(dir);

    if (input.isJumpBuffered() || touchJumpHeld) {
        player.requestJump();
    }

    // Update player physics (gravity, movement, jump logic)
    player.update(dt);

    // Update all level objects
    for (auto& plat : currentLevel.platforms) {
        plat->update(dt);
    }
    for (auto& hazard : currentLevel.hazards) {
        hazard->updateWithPlayer(dt, player);
        hazard->update(dt);
    }
    if (currentLevel.door) {
        currentLevel.door->updateWithPlayer(dt, player);
    }
    for (auto& fakeDoor : currentLevel.fakeDoors) {
        fakeDoor->updateWithPlayer(dt, player);
    }

    // Check crumbling platforms
    for (auto& plat : currentLevel.platforms) {
        auto* crumble = dynamic_cast<CrumblingPlatform*>(plat.get());
        if (crumble && crumble->getState() == CrumblingPlatform::State::IDLE) {
            for (const auto& solid : crumble->getSolids()) {
                if (CollisionEngine::isStandingOn(player, solid)) {
                    crumble->onPlayerStand();
                }
            }
        }

        // Moving platform carry
        auto* moving = dynamic_cast<MovingPlatform*>(plat.get());
        if (moving) {
            Vec2 delta = moving->getDelta();
            for (const auto& solid : moving->getSolids()) {
                if (CollisionEngine::isStandingOn(player, solid)) {
                    player.position.x += delta.x;
                    player.position.y += delta.y;
                }
            }
        }
    }

    // Collect all solids and resolve collisions
    std::vector<AABB> solids = collectAllSolids();
    CollisionEngine::resolvePlayerCollisions(player, solids, dt);

    // Check if player is crushed inside a solid
    AABB playerInset = player.getHitbox().inset(4);
    for (const auto& s : solids) {
        if (playerInset.intersects(s)) {
            killPlayer();
            return;
        }
    }

    // Check kill zones from hazards
    std::vector<AABB> killZones = collectAllKillZones();
    if (CollisionEngine::checkPlayerKill(player, killZones)) {
        killPlayer();
        return;
    }

    // Check fake doors
    for (const auto& fd : currentLevel.fakeDoors) {
        auto zones = fd->getKillZones();
        if (CollisionEngine::checkPlayerKill(player, zones)) {
            killPlayer();
            return;
        }
    }

    // Check out of bounds
    if (CollisionEngine::isOutOfBounds(player, static_cast<float>(WINDOW_H))) {
        killPlayer();
        return;
    }

    // Check if player is near danger to trigger panic/sad face
    bool nearDanger = false;
    Vec2 pCenter = player.getCenter();
    for (const auto& kz : killZones) {
        float cx = kz.x + kz.w * 0.5f;
        float cy = kz.y + kz.h * 0.5f;
        float dx = cx - pCenter.x;
        float dy = cy - pCenter.y;
        if (dx * dx + dy * dy < 75.0f * 75.0f) {
            nearDanger = true;
            break;
        }
    }
    if (player.position.y > 430.0f) {
        nearDanger = true;
    }
    player.setPanicking(nearDanger);

    // Check win condition
    if (currentLevel.door && currentLevel.door->checkWin(player)) {
        winLevel();
    }
}

void Game::updateDead(float dt) {
    deathTimer += dt;

    // Keep updating traps for visual continuity
    for (auto& hazard : currentLevel.hazards) {
        hazard->update(dt);
    }

    // Wait for manual restart via input (Space, R, Enter)
    // No auto-restart so the player can read the text
}

void Game::updateWinLevel(float dt) {
    winTimer += dt;
    if (winTimer > WIN_DELAY && wipeDirection == 0) {
        int nextIdx = currentLevelIndex + 1;
        if (nextIdx >= levelManager.getLevelCount()) {
            state = GameState::WIN_GAME;
            winTimer = 0;
        } else {
            // Set transition card details
            transitionTitle = "LEVEL " + (nextIdx < 9 ? std::string("0") : std::string("")) + std::to_string(nextIdx + 1);
            transitionSubtitle = levelManager.getLevelName(nextIdx);
            transitionDsa = levelManager.getDsaConcept(nextIdx);

            startWipe(GameState::PLAYING, false, nextIdx);
        }
    }
}

void Game::updateWinGame(float dt) {
    (void)dt;
}

// ============================================================
// Save & Load System (Persistent Progress)
// ============================================================

void Game::saveGame() {
    std::ofstream out("save_data.dat");
    if (!out.is_open()) return;
    out << highestUnlockedLevel << " " << lastPlayedLevel << " " << totalDeaths << "\n";
    int count = levelManager.getLevelCount();
    out << count << "\n";
    for (int i = 0; i < count; ++i) {
        out << (i < static_cast<int>(levelCompleted.size()) && levelCompleted[i] ? 1 : 0) << " ";
    }
    out << "\n";
    for (int i = 0; i < count; ++i) {
        out << (i < static_cast<int>(levelDeaths.size()) ? levelDeaths[i] : 0) << " ";
    }
    out << "\n";
}

bool Game::loadGame() {
    std::ifstream in("save_data.dat");
    if (!in.is_open()) return false;
    int savedHighest = 0, savedLast = 0, savedDeaths = 0;
    if (!(in >> savedHighest >> savedLast >> savedDeaths)) return false;
    int count = 0;
    if (!(in >> count) || count <= 0) return false;

    int total = levelManager.getLevelCount();
    highestUnlockedLevel = std::clamp(savedHighest, 0, total - 1);
    lastPlayedLevel = std::clamp(savedLast, 0, total - 1);
    totalDeaths = std::max(0, savedDeaths);

    levelCompleted.assign(total, false);
    levelDeaths.assign(total, 0);

    for (int i = 0; i < count; ++i) {
        int c = 0;
        in >> c;
        if (i < total) levelCompleted[i] = (c == 1);
    }
    for (int i = 0; i < count; ++i) {
        int d = 0;
        in >> d;
        if (i < total) levelDeaths[i] = d;
    }
    return true;
}

// ============================================================
// Game Actions
// ============================================================

void Game::startGame(int startLevel) {
    currentLevelIndex = std::clamp(startLevel, 0, levelManager.getLevelCount() - 1);
    lastPlayedLevel = currentLevelIndex;
    saveGame();
    loadLevel(currentLevelIndex);
    state = GameState::PLAYING;
    wipeProgress = 0;
    wipeDirection = 0;
}

void Game::loadLevel(int index) {
    currentLevelIndex = index;
    currentLevel = levelManager.buildLevel(index);
    player.respawn(currentLevel.spawnPos);
    particles.clear();
    particles.clearStains();
}

void Game::restartLevelInstant() {
    totalDeaths++;
    if (currentLevelIndex >= 0 && currentLevelIndex < static_cast<int>(levelDeaths.size())) {
        levelDeaths[currentLevelIndex]++;
    }
    saveGame();
    loadLevel(currentLevelIndex);
    state = GameState::PLAYING;
    deathTimer = 0;
    wipeProgress = 0.0f;
    wipeDirection = 0;
}

void Game::killPlayer() {
    if (state != GameState::PLAYING) return;
    totalDeaths++;
    if (currentLevelIndex >= 0 && currentLevelIndex < static_cast<int>(levelDeaths.size())) {
        levelDeaths[currentLevelIndex]++;
    }
    saveGame();
    Vec2 center = player.getCenter();
    AudioEngine::instance().playDeath();
    particles.spawnBlood(center.x, center.y, theme.blood, theme.bloodDark);
    particles.spawnDust(center.x, center.y - 8.0f, 6, sf::Color(100, 180, 255));
    particles.addStain(center.x, std::min(center.y + 20.0f, 478.0f));
    shake(9, 0.3f);
    player.die();
    state = GameState::DEAD;
    deathTimer = 0;
    deathLine = DEATH_LINES[std::rand() % DEATH_LINES.size()];
}

void Game::winLevel() {
    state = GameState::WIN_LEVEL;
    winTimer = 0;

    // Record progress
    if (currentLevelIndex >= 0 && currentLevelIndex < static_cast<int>(levelCompleted.size())) {
        levelCompleted[currentLevelIndex] = true;
    }
    highestUnlockedLevel = std::max(highestUnlockedLevel, std::min(currentLevelIndex + 1, levelManager.getLevelCount() - 1));
    lastPlayedLevel = highestUnlockedLevel;
    saveGame();

    AudioEngine::instance().playWin();
    Vec2 center = player.getCenter();
    particles.spawnWinSparkle(center.x, center.y);
}

void Game::shake(float amount, float duration) {
    shakeAmount = std::max(shakeAmount, amount);
    shakeTimer = std::max(shakeTimer, duration);
}

void Game::startWipe(GameState nextState, bool reloadCurrent, int targetLevel) {
    pendingNextState = nextState;
    reloadOnWipe = reloadCurrent;
    targetLevelOnWipe = targetLevel;
    wipeProgress = 0.01f;
    wipeDirection = 1;
}

// ============================================================
// Collision Helpers
// ============================================================

std::vector<AABB> Game::collectAllSolids() const {
    std::vector<AABB> solids = currentLevel.staticSolids;
    for (const auto& plat : currentLevel.platforms) {
        auto platSolids = plat->getSolids();
        solids.insert(solids.end(), platSolids.begin(), platSolids.end());
    }
    for (const auto& hazard : currentLevel.hazards) {
        auto hazSolids = hazard->getSolids();
        solids.insert(solids.end(), hazSolids.begin(), hazSolids.end());
    }
    return solids;
}

std::vector<AABB> Game::collectAllKillZones() const {
    std::vector<AABB> kills;
    for (const auto& hazard : currentLevel.hazards) {
        auto zones = hazard->getKillZones();
        kills.insert(kills.end(), zones.begin(), zones.end());
    }
    return kills;
}

// ============================================================
// Rendering
// ============================================================

void Game::render() {
    window.clear(theme.paper);

    sf::View view = window.getDefaultView();
    if (shakeAmount > 0) {
        view.move({Util::randFloat(-shakeAmount, shakeAmount),
                  Util::randFloat(-shakeAmount, shakeAmount)});
    }
    window.setView(view);

    switch (state) {
        case GameState::MENU:
            drawMenu();
            break;
        case GameState::INTRO_STORY:
            drawStoryIntro();
            break;
        case GameState::LEVEL_SELECT:
            drawLevelSelect();
            break;
        case GameState::PLAYING:
        case GameState::DEAD:
        case GameState::RESPAWNING:
        case GameState::WIN_LEVEL:
        case GameState::BETWEEN_LEVELS:
            drawBackground();
            drawLevel();
            drawHUD();
            if (state == GameState::PLAYING) {
                drawTouchControls();
            }
            if (state == GameState::DEAD) {
                drawDeathOverlay();
            }
            if (state == GameState::WIN_LEVEL) {
                drawWinOverlay();
            }
            break;
        case GameState::WIN_GAME:
            drawWinGameScreen();
            break;
    }

    // Reset view for screen transitions
    window.setView(window.getDefaultView());

    // Draw wipe transition on top
    drawWipe();

    window.display();
}

void Game::drawBackground() {
    // Subtle geometric grid
    for (int x = 0; x <= WINDOW_W; x += static_cast<int>(TILE)) {
        sf::RectangleShape line({1, static_cast<float>(WINDOW_H)});
        line.setPosition({static_cast<float>(x), 0});
        line.setFillColor(theme.grid);
        window.draw(line);
    }
    for (int y = 0; y <= WINDOW_H; y += static_cast<int>(TILE)) {
        sf::RectangleShape line({static_cast<float>(WINDOW_W), 1});
        line.setPosition({0, static_cast<float>(y)});
        line.setFillColor(theme.grid);
        window.draw(line);
    }
}

void Game::drawLevel() {
    // Blood stains (persist until level restart)
    particles.drawStains(window, theme.blood);

    // Door
    if (currentLevel.door) {
        currentLevel.door->draw(window);
    }
    for (const auto& fd : currentLevel.fakeDoors) {
        fd->draw(window);
    }

    // Static solids (walls, floors) with crisp bevels matching Level Devil
    for (const auto& s : currentLevel.staticSolids) {
        if (s.x < -20 || s.x > WINDOW_W) continue;
        sf::RectangleShape rect({s.w, s.h});
        rect.setPosition({s.x, s.y});
        rect.setFillColor(theme.solid);
        window.draw(rect);

        // Top edge highlight
        if (s.h > 4.0f) {
            sf::RectangleShape topEdge({s.w, 2.0f});
            topEdge.setPosition({s.x, s.y});
            topEdge.setFillColor(theme.solidTop);
            window.draw(topEdge);
        }
    }

    // Dynamic platforms
    for (const auto& plat : currentLevel.platforms) {
        plat->draw(window);
    }

    // Hazards (traps)
    for (const auto& hazard : currentLevel.hazards) {
        hazard->draw(window);
    }

    // Player (including when dead so player sees the defeated sad face!)
    if (state == GameState::PLAYING || state == GameState::DEAD ||
        state == GameState::WIN_LEVEL || state == GameState::BETWEEN_LEVELS) {
        player.draw(window);
    }

    // Particles on top
    particles.draw(window);

    // Vignette overlay
    sf::RectangleShape vignette({static_cast<float>(WINDOW_W), static_cast<float>(WINDOW_H)});
    vignette.setPosition({0, 0});
    vignette.setFillColor(sf::Color(0, 0, 0, darkTheme ? 18 : 6));
    window.draw(vignette);
}


void Game::drawCapsule(float x, float y, float w, float h,
                        sf::Color fill, sf::Color outline, float outlineThickness) {
    sf::RectangleShape box({w, h});
    box.setPosition({x, y});
    box.setFillColor(fill);
    if (outlineThickness > 0) {
        box.setOutlineColor(outline);
        box.setOutlineThickness(outlineThickness);
    }
    window.draw(box);
}

void Game::drawHUD() {
    // ============================================================
    // TOP BAR: All information kept at the TOP ONLY (zero clutter below)
    // ============================================================

    // 1. Left Capsule: Level number + name
    float leftW = 220.0f;
    drawCapsule(16, 10, leftW, 34, theme.hudBg, theme.solidTop, 1.0f);

    std::string numStr = (currentLevelIndex < 9 ? "0" : "") + std::to_string(currentLevelIndex + 1);
    drawText("LVL " + numStr, 26, 19, 13, theme.accent, false);
    drawText(currentLevel.name, 86, 19, 12, theme.hudText, false);

    // Progress bar right underneath the left capsule
    {
        int total = levelManager.getLevelCount();
        float prog = static_cast<float>(currentLevelIndex) / static_cast<float>(total - 1);
        float barW = leftW;
        float barH = 3.0f;
        sf::RectangleShape barBg({barW, barH});
        barBg.setPosition({16, 45});
        barBg.setFillColor(sf::Color(theme.solidTop.r, theme.solidTop.g, theme.solidTop.b, 80));
        window.draw(barBg);
        sf::RectangleShape barFg({barW * prog, barH});
        barFg.setPosition({16, 45});
        sf::Color barCol = (currentLevelIndex >= 24) ? sf::Color(220, 70, 255)
                         : (currentLevelIndex >= 12) ? sf::Color(255, 60, 80)
                         : theme.accent;
        barFg.setFillColor(barCol);
        window.draw(barFg);
    }

    // 2. Center Capsule: Subtitle hint + DSA concept & complexity
    float centerW = 410.0f;
    float centerX = (WINDOW_W - centerW) / 2.0f;
    drawCapsule(centerX, 10, centerW, 34,
                sf::Color(theme.hudBg.r, theme.hudBg.g, theme.hudBg.b, 220), theme.solidTop, 1.0f);

    std::string compText = currentLevel.dsaComplexity.empty() ? "" : " [" + currentLevel.dsaComplexity + "]";
    if (!currentLevel.subtitle.empty()) {
        // Line 1: Subtitle
        drawText(currentLevel.subtitle, WINDOW_W / 2.0f, 15, 11, theme.hudText, true);
        // Line 2: DSA Concept
        drawText("DSA: " + currentLevel.dsaConcept + compText, WINDOW_W / 2.0f, 29, 10, theme.accent, true);
    } else {
        drawText("DSA: " + currentLevel.dsaConcept + compText, WINDOW_W / 2.0f, 20, 12, theme.accent, true);
    }

    // 3. Right Capsule 1: Death counter
    float deathX = WINDOW_W - 275.0f;
    drawCapsule(deathX, 10, 105, 34, theme.hudBg, theme.solidTop, 1.0f);
    drawText("DEATHS: " + std::to_string(totalDeaths), deathX + 52, 20, 12, theme.danger, true);

    // 4. Right Capsule 2: Controls
    float menuX = WINDOW_W - 160.0f;
    drawCapsule(menuX, 10, 144, 34, theme.hudBg, theme.solidTop, 1.0f);
    drawText("[R] RETRY  [L] LVLS", menuX + 72, 20, 11, theme.hudText, true);
}

void Game::handlePointerInput(float x, float y, bool isDown) {
    if (!isDown) {
        touchLeftHeld = false;
        touchRightHeld = false;
        touchJumpHeld = false;
        return;
    }

    // Left Button (Center: 80, 465, radius: 46)
    float dxL = x - 80.0f;
    float dyL = y - 465.0f;
    if (dxL * dxL + dyL * dyL <= 52.0f * 52.0f) {
        touchLeftHeld = true;
        touchRightHeld = false;
        return;
    }

    // Right Button (Center: 180, 465, radius: 46)
    float dxR = x - 180.0f;
    float dyR = y - 465.0f;
    if (dxR * dxR + dyR * dyR <= 52.0f * 52.0f) {
        touchRightHeld = true;
        touchLeftHeld = false;
        return;
    }

    // Jump Button (Center: WINDOW_W - 90, 455, radius: 56)
    float dxJ = x - (WINDOW_W - 90.0f);
    float dyJ = y - 455.0f;
    if (dxJ * dxJ + dyJ * dyJ <= 62.0f * 62.0f) {
        touchJumpHeld = true;
        return;
    }
}

void Game::releasePointerInput() {
    touchLeftHeld = false;
    touchRightHeld = false;
    touchJumpHeld = false;
}

void Game::drawTouchControls() {
    // -------------------------------------------------------------------------
    // Mobile Touch Controls — Level Devil Signature Translucent Aesthetic
    // -------------------------------------------------------------------------
    float rMove = 42.0f;
    float rJump = 50.0f;

    // 1. LEFT BUTTON (◀)
    sf::CircleShape btnLeft(rMove);
    btnLeft.setOrigin({rMove, rMove});
    btnLeft.setPosition({80.0f, 465.0f});
    btnLeft.setFillColor(touchLeftHeld ? sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, 200)
                                       : sf::Color(22, 24, 38, 140));
    btnLeft.setOutlineColor(touchLeftHeld ? sf::Color(255, 255, 255, 240)
                                         : sf::Color(220, 225, 245, 120));
    btnLeft.setOutlineThickness(2.0f);
    window.draw(btnLeft);

    sf::ConvexShape arrowL(3);
    arrowL.setPoint(0, {68.0f, 465.0f});
    arrowL.setPoint(1, {88.0f, 452.0f});
    arrowL.setPoint(2, {88.0f, 478.0f});
    arrowL.setFillColor(touchLeftHeld ? sf::Color(20, 20, 30) : sf::Color(255, 255, 255, 220));
    window.draw(arrowL);

    // 2. RIGHT BUTTON (▶)
    sf::CircleShape btnRight(rMove);
    btnRight.setOrigin({rMove, rMove});
    btnRight.setPosition({180.0f, 465.0f});
    btnRight.setFillColor(touchRightHeld ? sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, 200)
                                         : sf::Color(22, 24, 38, 140));
    btnRight.setOutlineColor(touchRightHeld ? sf::Color(255, 255, 255, 240)
                                           : sf::Color(220, 225, 245, 120));
    btnRight.setOutlineThickness(2.0f);
    window.draw(btnRight);

    sf::ConvexShape arrowR(3);
    arrowR.setPoint(0, {192.0f, 465.0f});
    arrowR.setPoint(1, {172.0f, 452.0f});
    arrowR.setPoint(2, {172.0f, 478.0f});
    arrowR.setFillColor(touchRightHeld ? sf::Color(20, 20, 30) : sf::Color(255, 255, 255, 220));
    window.draw(arrowR);

    // 3. JUMP BUTTON (▲)
    sf::CircleShape btnJump(rJump);
    btnJump.setOrigin({rJump, rJump});
    btnJump.setPosition({WINDOW_W - 90.0f, 455.0f});
    btnJump.setFillColor(touchJumpHeld ? sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, 210)
                                       : sf::Color(22, 24, 38, 150));
    btnJump.setOutlineColor(touchJumpHeld ? sf::Color(255, 255, 255, 240)
                                         : sf::Color(220, 225, 245, 130));
    btnJump.setOutlineThickness(2.5f);
    window.draw(btnJump);

    sf::ConvexShape arrowJ(3);
    arrowJ.setPoint(0, {WINDOW_W - 90.0f, 436.0f});
    arrowJ.setPoint(1, {WINDOW_W - 108.0f, 460.0f});
    arrowJ.setPoint(2, {WINDOW_W - 72.0f, 460.0f});
    arrowJ.setFillColor(touchJumpHeld ? sf::Color(20, 20, 30) : sf::Color(255, 255, 255, 230));
    window.draw(arrowJ);

    drawText("JUMP", WINDOW_W - 90.0f, 468.0f, 10,
             touchJumpHeld ? sf::Color(20, 20, 30) : sf::Color(220, 230, 255, 180), true);
}

void Game::drawMenu() {
    drawBackground();

    // Pulsing glow behind title
    float pulse = (std::sin(gameTime * 2.2f) * 0.5f + 0.5f);
    sf::CircleShape glow(130.f);
    glow.setOrigin({130.f, 130.f});
    glow.setPosition({WINDOW_W / 2.0f, 148.f});
    glow.setFillColor(sf::Color(
        theme.danger.r, theme.danger.g, theme.danger.b,
        static_cast<uint8_t>(22 * pulse)));
    window.draw(glow);

    // Title: bachhaooo!!!
    drawText("BACHHAOOO!!!", WINDOW_W / 2.0f, 115, 66, theme.danger, true);
    drawText("Curfew Emergency! Help Chhatakbhar escape back to hostel!", WINDOW_W / 2.0f, 185, 17,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 210), true);

    // Animated accent underline
    float lineW = 280 + std::sin(gameTime * 2.5f) * 40;
    sf::RectangleShape line({lineW, 3});
    line.setPosition({WINDOW_W / 2.0f - lineW / 2, 206});
    line.setFillColor(theme.accent);
    window.draw(line);

    float btnX = WINDOW_W / 2.0f - 130;

    // Continue / Play Story button — accent border glow
    float btnGlow = (std::sin(gameTime * 3.0f) * 0.5f + 0.5f);
    sf::Color btnBorder = sf::Color(
        theme.accent.r, theme.accent.g, theme.accent.b,
        static_cast<uint8_t>(180 + 75 * btnGlow));
    drawCapsule(btnX, 256, 260, 48, theme.hudBg, btnBorder, 2.2f);
    if (highestUnlockedLevel > 0) {
        drawText("CONTINUE  [SPACE]", WINDOW_W / 2.0f, 271, 16, theme.accent, true);
    } else {
        drawText("PLAY STORY  [SPACE]", WINDOW_W / 2.0f, 271, 16, theme.accent, true);
    }

    // Level Select button
    drawCapsule(btnX, 310, 260, 40, theme.hudBg, theme.solidTop, 1.5f);
    drawText("LEVEL SELECT  [L]", WINDOW_W / 2.0f, 322, 14, theme.hudText, true);

    // Prologue Story button
    drawCapsule(btnX, 356, 260, 40, theme.hudBg, sf::Color(240, 180, 50, 160), 1.5f);
    drawText("PROLOGUE STORY  [S]", WINDOW_W / 2.0f, 368, 13, sf::Color(255, 205, 70), true);

    // Progress summary
    int clearedCount = 0;
    for (bool c : levelCompleted) if (c) clearedCount++;
    int total = levelManager.getLevelCount();
    std::string progStr = std::to_string(clearedCount) + " / " + std::to_string(total) + " Levels Cleared";
    drawText(progStr, WINDOW_W / 2.0f, 412, 13,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 180), true);

    // Compact progress bar
    float pbarW = 260.f;
    float pbarX = WINDOW_W / 2.0f - pbarW / 2.f;
    sf::RectangleShape pbarBg({pbarW, 4.f});
    pbarBg.setPosition({pbarX, 430.f});
    pbarBg.setFillColor(sf::Color(theme.solidTop.r, theme.solidTop.g, theme.solidTop.b, 80));
    window.draw(pbarBg);
    float pbarFill = pbarW * (static_cast<float>(clearedCount) / static_cast<float>(total));
    if (pbarFill > 0) {
        sf::RectangleShape pbarFg({pbarFill, 4.f});
        pbarFg.setPosition({pbarX, 430.f});
        pbarFg.setFillColor(theme.accent);
        window.draw(pbarFg);
    }

    // Controls hint
    drawText("Move: ◀ ▶ / A D / Touch  |  Jump: ▲ / W / Space  |  [S] Story",
             WINDOW_W / 2.0f, 456, 12,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 140), true);
    drawText("Autosave Enabled • Your progress is saved automatically!",
             WINDOW_W / 2.0f, 478, 11,
             sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, 160), true);
}

bool Game::loadStoryTextures() {
    const char* bgPaths[] = {
        "gba_bg.png",
        "../gba_bg.png",
        "/home/raj/Documents/level_devil/gba_bg.png"
    };
    const char* portraitPaths[] = {
        "chhatakbhar_gba.png",
        "../chhatakbhar_gba.png",
        "/home/raj/Documents/level_devil/chhatakbhar_gba.png"
    };

    bool bgOk = false;
    for (const auto* p : bgPaths) {
        if (texGbaBg.loadFromFile(p)) {
            bgOk = true;
            break;
        }
    }

    bool portOk = false;
    for (const auto* p : portraitPaths) {
        if (texGbaPortrait.loadFromFile(p)) {
            portOk = true;
            break;
        }
    }

    hasGbaTextures = (bgOk && portOk);
    return hasGbaTextures;
}

void Game::initStory() {
    storySlides.clear();

    StorySlide s1;
    s1.speaker = "Chhatakbhar";
    s1.subtitle = "Lakeside Outing • Heart Pounding";
    s1.expression = "crying";
    s1.text =
        "*sob... sniffle*  Oh no, no, no!! My phone is buzzing violently!\n"
        "It's an incoming VIDEO CALL from PAPA!!";
    storySlides.push_back(s1);

    StorySlide s2;
    s2.speaker = "Chhatakbhar";
    s2.subtitle = "The Lie Unravels";
    s2.expression = "crying";
    s2.text =
        "I swore to mom and dad that I was quietly studying in my hostel room...\n"
        "...but my friends convinced me to sneak out for a road trip picnic by the lake!";
    storySlides.push_back(s2);

    StorySlide s3;
    s3.speaker = "Papa (Video Call)";
    s3.subtitle = "Cross-Verification Ultimatum";
    s3.expression = "phone";
    s3.text =
        "\"Chhatakbhar! Turn on your camera right now and show me your hostel desk!\n"
        "If you lied to me again, I will marry you off to a boy of MY choice at this age only!!\"";
    storySlides.push_back(s3);

    StorySlide s4;
    s4.speaker = "Chhatakbhar";
    s4.subtitle = "Existential Panic";
    s4.expression = "panic";
    s4.text =
        "MARRIED OFF TO A RANDOM STRANGER AT THIS AGE?! NO WAY! My life is over!!\n"
        "If I pick up now, he'll see the lake! I MUST sprint back to my hostel room right now!";
    storySlides.push_back(s4);

    StorySlide s5;
    s5.speaker = "Chhatakbhar";
    s5.subtitle = "The Algorithmic Gauntlet";
    s5.expression = "crying";
    s5.text =
        "The highway is jammed! The only shortcut is the deadly ALGOTRAP mountain trail!\n"
        "36 brutal algorithm traps stand between me and my hostel bed... I have to run!!";
    storySlides.push_back(s5);
}

void Game::startStoryIntro() {
    currentStorySlide = 0;
    storyTypewriterTimer = 0.0f;
    storyCharsVisible = 0;
    storyTypingFinished = false;
    storyPhoneRingingTimer = 0.0f;
    state = GameState::INTRO_STORY;
}

void Game::advanceStorySlide() {
    if (currentStorySlide < 0 || currentStorySlide >= static_cast<int>(storySlides.size())) {
        startGame(0);
        return;
    }

    const auto& slide = storySlides[currentStorySlide];
    if (!storyTypingFinished) {
        // Fast-forward text
        storyCharsVisible = static_cast<int>(slide.text.size());
        storyTypingFinished = true;
        AudioEngine::instance().playPop();
        return;
    }

    AudioEngine::instance().playJump();
    currentStorySlide++;
    if (currentStorySlide >= static_cast<int>(storySlides.size())) {
        startGame(0);
    } else {
        storyTypewriterTimer = 0.0f;
        storyCharsVisible = 0;
        storyTypingFinished = false;
    }
}

void Game::drawStoryIntro() {
    // =========================================================================
    // 1. GBA POKEMON OVERWORLD BACKGROUND (Lakeside Picnic Outing)
    // =========================================================================
    if (hasGbaTextures) {
        sf::Sprite bgSpr(texGbaBg);
        float sx = static_cast<float>(WINDOW_W) / static_cast<float>(texGbaBg.getSize().x);
        float sy = static_cast<float>(WINDOW_H) / static_cast<float>(texGbaBg.getSize().y);
        bgSpr.setScale({sx, sy});
        bgSpr.setPosition({0.0f, 0.0f});
        window.draw(bgSpr);

        // Water sparkles on the lake (right side of screen)
        for (int i = 0; i < 4; ++i) {
            float glintT = gameTime * 3.5f + i * 1.57f;
            float glintAlpha = (std::sin(glintT) * 0.5f + 0.5f);
            if (glintAlpha > 0.4f) {
                float gx = 700.0f + (i * 55.0f);
                float gy = 90.0f + ((i % 3) * 60.0f);
                sf::CircleShape glint(2.5f);
                glint.setPosition({gx, gy});
                glint.setFillColor(sf::Color(255, 255, 255, static_cast<uint8_t>(glintAlpha * 220)));
                window.draw(glint);
            }
        }
    } else {
        // Fallback clean retro background
        drawBackground();
    }

    // GBA Retro LCD scanlines (very subtle)
    for (int y = 0; y < WINDOW_H; y += 4) {
        sf::RectangleShape scanline({static_cast<float>(WINDOW_W), 1.0f});
        scanline.setPosition({0.0f, static_cast<float>(y)});
        scanline.setFillColor(sf::Color(0, 0, 0, 16));
        window.draw(scanline);
    }

    if (currentStorySlide < 0 || currentStorySlide >= static_cast<int>(storySlides.size())) {
        return;
    }
    const auto& slide = storySlides[currentStorySlide];
    bool isPapaSpeaking = (slide.speaker.find("Papa") != std::string::npos);

    // =========================================================================
    // 2. CHARACTER PORTRAIT (Chhatakbhar Crying - positioned like Lumi in ref image)
    // =========================================================================
    float pX = 85.0f;
    float pY = 95.0f;
    float breathY = std::sin(gameTime * 3.2f) * 2.0f;
    float sobTremble = (!isPapaSpeaking) ? (std::sin(gameTime * 28.0f) * 1.6f) : 0.0f;

    if (hasGbaTextures) {
        sf::Sprite portSpr(texGbaPortrait);
        float pScale = 0.325f;
        portSpr.setScale({pScale, pScale});
        portSpr.setPosition({pX + sobTremble, pY + breathY});
        window.draw(portSpr);

        // Falling anime teardrops running down cheeks
        float tearCycle = std::fmod(gameTime * 2.6f, 1.0f);
        float tearY = pY + 225.0f + tearCycle * 45.0f + breathY;
        sf::CircleShape tearL(3.2f);
        tearL.setPosition({pX + 118.0f + sobTremble, tearY});
        tearL.setFillColor(sf::Color(100, 215, 255, static_cast<uint8_t>(255 * (1.0f - tearCycle))));
        window.draw(tearL);

        sf::CircleShape tearR(3.2f);
        tearR.setPosition({pX + 164.0f + sobTremble, tearY + 5.0f});
        tearR.setFillColor(sf::Color(100, 215, 255, static_cast<uint8_t>(255 * (1.0f - tearCycle))));
        window.draw(tearR);

        // Anime sweat drop when panicked
        if (slide.expression == "panic" || slide.expression == "crying") {
            float swX = pX + 195.0f + sobTremble;
            float swY = pY + 120.0f + breathY;
            sf::CircleShape sweatCirc(5.0f);
            sweatCirc.setPosition({swX, swY});
            sweatCirc.setFillColor(sf::Color(120, 220, 255, 230));
            window.draw(sweatCirc);

            sf::ConvexShape sweatTip(3);
            sweatTip.setPoint(0, {swX + 1.0f, swY + 2.0f});
            sweatTip.setPoint(1, {swX + 9.0f, swY + 2.0f});
            sweatTip.setPoint(2, {swX + 5.0f, swY - 6.0f});
            sweatTip.setFillColor(sf::Color(120, 220, 255, 230));
            window.draw(sweatTip);

            sf::CircleShape sweatHi(1.5f);
            sweatHi.setPosition({swX + 2.0f, swY + 2.0f});
            sweatHi.setFillColor(sf::Color(255, 255, 255, 240));
            window.draw(sweatHi);
        }
    } else if (player.hasTextures()) {
        // Fallback using loaded sad face
        const sf::Texture& sadTex = player.getSadTexture();
        sf::Sprite portSpr(sadTex);
        float sH = 220.0f;
        float sc = sH / static_cast<float>(sadTex.getSize().y);
        portSpr.setScale({sc, sc});
        portSpr.setPosition({pX + sobTremble + 40.0f, pY + 90.0f + breathY});
        window.draw(portSpr);
    }

    // =========================================================================
    // 3. POKÉMON / GBA STYLE DIALOGUE BOX (Exact match to reference image!)
    // =========================================================================
    float boxX = 65.0f;
    float boxY = 370.0f;
    float boxW = WINDOW_W - 130.0f; // 830 px
    float boxH = 142.0f;

    // A. Soft Drop Shadow
    sf::RectangleShape shadow({boxW, boxH});
    shadow.setPosition({boxX + 3.0f, boxY + 4.0f});
    shadow.setFillColor(sf::Color(0, 0, 0, 100));
    window.draw(shadow);

    // B. Crisp Solid White Outer Frame (3.5px border)
    sf::RectangleShape outerFrame({boxW, boxH});
    outerFrame.setPosition({boxX, boxY});
    outerFrame.setFillColor(sf::Color(255, 255, 255));
    window.draw(outerFrame);

    // C. Dark Blue Inner Bevel Outline (like Pokémon FireRed / Emerald)
    sf::RectangleShape innerBevel({boxW - 6.0f, boxH - 6.0f});
    innerBevel.setPosition({boxX + 3.0f, boxY + 3.0f});
    innerBevel.setFillColor(sf::Color(16, 38, 85));
    window.draw(innerBevel);

    // D. Main Pokémon Deep Royal Blue Fill
    sf::RectangleShape mainBox({boxW - 10.0f, boxH - 10.0f});
    mainBox.setPosition({boxX + 5.0f, boxY + 5.0f});
    mainBox.setFillColor(sf::Color(35, 75, 148));
    window.draw(mainBox);

    // E. Glossy Top Bevel Highlight Strip
    sf::RectangleShape topGloss({boxW - 14.0f, 3.0f});
    topGloss.setPosition({boxX + 7.0f, boxY + 7.0f});
    topGloss.setFillColor(sf::Color(68, 122, 215, 175));
    window.draw(topGloss);

    // =========================================================================
    // 4. FLOATING NAMEPLATE PILL (Top-left of dialogue box, like Lumi in ref image)
    // =========================================================================
    float tagX = boxX + 35.0f;
    float tagY = boxY - 18.0f;
    float tagW = isPapaSpeaking ? 220.0f : 160.0f;
    float tagH = 34.0f;

    // Tag shadow
    sf::RectangleShape tagShadow({tagW, tagH});
    tagShadow.setPosition({tagX + 2.0f, tagY + 2.0f});
    tagShadow.setFillColor(sf::Color(0, 0, 0, 80));
    window.draw(tagShadow);

    // Tag dark outline
    sf::RectangleShape tagBorder({tagW, tagH});
    tagBorder.setPosition({tagX, tagY});
    tagBorder.setFillColor(sf::Color(45, 42, 40));
    window.draw(tagBorder);

    // Tag cream body
    sf::RectangleShape tagBody({tagW - 4.0f, tagH - 4.0f});
    tagBody.setPosition({tagX + 2.0f, tagY + 2.0f});
    tagBody.setFillColor(sf::Color(246, 243, 238));
    window.draw(tagBody);

    // Icon box on the left inside pill
    float iconBoxX = tagX + 6.0f;
    float iconBoxY = tagY + 5.0f;
    float iconSize = tagH - 14.0f; // 20px
    sf::RectangleShape iconBg({iconSize, iconSize});
    iconBg.setPosition({iconBoxX, iconBoxY});
    iconBg.setFillColor(isPapaSpeaking ? sf::Color(255, 215, 215) : sf::Color(255, 222, 226));
    iconBg.setOutlineColor(isPapaSpeaking ? sf::Color(210, 60, 60) : sf::Color(215, 95, 105));
    iconBg.setOutlineThickness(1.0f);
    window.draw(iconBg);

    if (!isPapaSpeaking) {
        // Pixel Heart icon (like Lumi's in reference!)
        sf::CircleShape h1(2.8f); h1.setFillColor(sf::Color(225, 45, 60));
        h1.setPosition({iconBoxX + 2.0f, iconBoxY + 3.0f});
        sf::CircleShape h2(2.8f); h2.setFillColor(sf::Color(225, 45, 60));
        h2.setPosition({iconBoxX + 8.0f, iconBoxY + 3.0f});
        sf::ConvexShape hTip(3);
        hTip.setPoint(0, {iconBoxX + 2.0f, iconBoxY + 6.5f});
        hTip.setPoint(1, {iconBoxX + 14.0f, iconBoxY + 6.5f});
        hTip.setPoint(2, {iconBoxX + 8.0f, iconBoxY + 13.0f});
        hTip.setFillColor(sf::Color(225, 45, 60));
        window.draw(h1);
        window.draw(h2);
        window.draw(hTip);
    } else {
        // Red phone caller icon
        sf::RectangleShape handset({9.0f, 9.0f});
        handset.setPosition({iconBoxX + 5.0f, iconBoxY + 5.0f});
        handset.setFillColor(sf::Color(220, 35, 45));
        window.draw(handset);
    }

    // Name text
    drawText(slide.speaker, tagX + 34.0f, tagY + 8.0f, 13, sf::Color(35, 30, 30), false);

    // =========================================================================
    // 5. TYPEWRITER DIALOGUE TEXT (White, crisp, line-by-line)
    // =========================================================================
    std::string visibleText = slide.text.substr(0, storyCharsVisible);
    std::istringstream stream(visibleText);
    std::string line;
    int lineIdx = 0;
    float textX = boxX + 32.0f;
    float textY = boxY + 30.0f;

    while (std::getline(stream, line)) {
        // Text drop shadow (1px black) for maximum readability
        drawText(line, textX + 1.0f, textY + lineIdx * 32.0f + 1.0f, 16, sf::Color(10, 20, 45, 200), false);
        // Main white text
        drawText(line, textX, textY + lineIdx * 32.0f, 16, sf::Color(255, 255, 255), false);
        lineIdx++;
    }

    // Bouncing Pokémon Red/Yellow Down-Arrow (when typing finished)
    if (storyTypingFinished) {
        float bounceY = std::sin(gameTime * 8.5f) * 3.5f;
        float ax = boxX + boxW - 36.0f;
        float ay = boxY + boxH - 26.0f + bounceY;

        // Draw cute retro arrow
        sf::ConvexShape arrow(3);
        arrow.setPoint(0, {ax - 7.0f, ay - 6.0f});
        arrow.setPoint(1, {ax + 7.0f, ay - 6.0f});
        arrow.setPoint(2, {ax, ay + 3.0f});
        arrow.setFillColor(sf::Color(255, 225, 75));
        arrow.setOutlineColor(sf::Color(220, 40, 40));
        arrow.setOutlineThickness(1.5f);
        window.draw(arrow);
    }

    // =========================================================================
    // 6. TOP-RIGHT RETRO COMMUNICATOR (Incoming Video Call Alert Widget)
    // =========================================================================
    float callW = 295.0f;
    float callH = 46.0f;
    float buzzOffset = isPapaSpeaking ? (std::sin(gameTime * 45.0f) * 2.2f) : (std::sin(gameTime * 18.0f) * 0.8f);
    float callX = WINDOW_W - callW - 24.0f + buzzOffset;
    float callY = 16.0f;

    // Dark GBA cartridge style call pill
    drawCapsule(callX, callY, callW, callH, sf::Color(18, 22, 38, 235),
                isPapaSpeaking ? sf::Color(255, 75, 75) : sf::Color(255, 180, 50), 1.8f);

    // Flashing red video record dot
    float redPulse = std::sin(gameTime * 10.0f) * 0.5f + 0.5f;
    sf::CircleShape recDot(5.0f);
    recDot.setPosition({callX + 16.0f, callY + 17.0f});
    recDot.setFillColor(sf::Color(255, 45, 55, static_cast<uint8_t>(180 + 75 * redPulse)));
    window.draw(recDot);

    drawText("INCOMING VIDEO CALL: PAPA", callX + 32.0f, callY + 8.0f, 11,
             isPapaSpeaking ? sf::Color(255, 110, 110) : sf::Color(255, 215, 80), false);
    drawText("GPS Telemetry • Curfew Cross-Verify", callX + 32.0f, callY + 26.0f, 9,
             sf::Color(190, 205, 230, 200), false);

    // =========================================================================
    // 7. TOP-LEFT RETRO SKIP BUTTON
    // =========================================================================
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    float mx = static_cast<float>(mousePos.x);
    float my = static_cast<float>(mousePos.y);
    float skipX = 24.0f;
    float skipY = 16.0f;
    float skipW = 135.0f;
    float skipH = 32.0f;
    bool isSkipHovered = (mx >= skipX && mx <= skipX + skipW && my >= skipY && my <= skipY + skipH);

    drawCapsule(skipX, skipY, skipW, skipH,
                isSkipHovered ? sf::Color(55, 22, 28, 230) : sf::Color(24, 28, 48, 220),
                isSkipHovered ? sf::Color(255, 120, 120) : sf::Color(140, 160, 220), 1.2f);
    drawText("[ESC / S] SKIP ▶▶", skipX + 14.0f, skipY + 8.0f, 11,
             isSkipHovered ? sf::Color(255, 170, 170) : sf::Color(220, 230, 255), false);
}

void Game::drawLevelSelect() {
    drawBackground();

    // Header
    drawText("LEVEL SELECT", WINDOW_W / 2.0f, 20, 32, theme.accent, true);

    int clearedCount = 0;
    for (bool c : levelCompleted) if (c) clearedCount++;
    int total = levelManager.getLevelCount();
    std::string statusText = "Cleared: " + std::to_string(clearedCount) + " / " +
                             std::to_string(total) +
                             "   •   Total Deaths: " + std::to_string(totalDeaths);
    drawText(statusText, WINDOW_W / 2.0f, 44, 12,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 180), true);

    int currentTier = selectedLevelIndex / 12;

    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    float mx = static_cast<float>(mousePos.x);
    float my = static_cast<float>(mousePos.y);

    // 3 Tier Header Tabs
    struct TabInfo {
        std::string label;
        sf::Color activeCol;
        sf::Color inactiveCol;
        float x, w;
    };
    TabInfo tabs[3] = {
        {"TIER 1: FOUNDATIONS (01-12)", theme.accent, sf::Color(100, 160, 220, 120), 50.0f, 265.0f},
        {"TIER 2: NIGHTMARE \u2620 (13-24)", sf::Color(255, 80, 90), sf::Color(200, 70, 80, 120), 345.0f, 265.0f},
        {"TIER 3: HELLFIRE \u2620\u26A1 (25-36)", sf::Color(230, 80, 255), sf::Color(180, 60, 210, 120), 640.0f, 265.0f}
    };

    for (int t = 0; t < 3; ++t) {
        bool isActive = (currentTier == t);
        bool isTabHovered = (mx >= tabs[t].x && mx <= tabs[t].x + tabs[t].w && my >= 62 && my <= 92);
        sf::Color borderCol = isActive ? tabs[t].activeCol : (isTabHovered ? sf::Color(200, 200, 210) : sf::Color(theme.solidTop.r, theme.solidTop.g, theme.solidTop.b, 90));
        float borderThick = isActive ? 2.0f : 1.0f;
        sf::Color tabFill = isActive ? sf::Color(theme.hudBg.r + 14, theme.hudBg.g + 14, theme.hudBg.b + 18) : theme.hudBg;

        drawCapsule(tabs[t].x, 62, tabs[t].w, 30, tabFill, borderCol, borderThick);
        drawText(tabs[t].label, tabs[t].x + tabs[t].w / 2.0f, 70, 11, isActive ? tabs[t].activeCol : tabs[t].inactiveCol, true);
    }

    // Grid layout: 4 columns x 3 rows = 12 cards for current tier
    float startX = 42.0f;
    float startY = 104.0f;
    float cardW  = 210.0f;
    float cardH  = 80.0f;
    float gapX   = 14.0f;
    float gapY   = 12.0f;

    for (int slot = 0; slot < 12; ++slot) {
        int i = currentTier * 12 + slot;
        if (i >= total) break;

        int col = slot % 4;
        int row = slot / 4;
        float cx = startX + col * (cardW + gapX);
        float cy = startY + row * (cardH + gapY);

        bool isUnlocked  = (i <= highestUnlockedLevel);
        bool isCompleted = (i < static_cast<int>(levelCompleted.size()) && levelCompleted[i]);
        bool isSelected  = (i == selectedLevelIndex);
        bool isHovered   = (mx >= cx && mx <= cx + cardW && my >= cy && my <= cy + cardH);
        bool isHellfire  = (i >= 24);
        bool isNightmare = (i >= 12 && i < 24);

        // Card colors
        sf::Color borderColor = theme.solidTop;
        float borderThickness = 1.0f;
        sf::Color cardFill    = theme.hudBg;

        if (isHellfire && isUnlocked) {
            float hf = std::sin(gameTime * 3.5f + i * 0.9f) * 0.5f + 0.5f;
            borderColor = sf::Color(
                static_cast<uint8_t>(200 + 55 * hf),
                static_cast<uint8_t>(50 + 60 * hf),
                static_cast<uint8_t>(225 + 30 * hf),
                static_cast<uint8_t>(190 + 65 * hf));
            borderThickness = 2.0f;
            cardFill = sf::Color(
                static_cast<uint8_t>(theme.hudBg.r + 14),
                static_cast<uint8_t>(theme.hudBg.g + 2),
                static_cast<uint8_t>(theme.hudBg.b + 14));
        } else if (isNightmare && isUnlocked) {
            float nm = std::sin(gameTime * 3.f + i * 0.8f) * 0.5f + 0.5f;
            borderColor = sf::Color(
                static_cast<uint8_t>(200 + 55 * nm),
                static_cast<uint8_t>(30 + 30 * nm),
                40,
                static_cast<uint8_t>(180 + 75 * nm));
            borderThickness = 2.0f;
            cardFill = sf::Color(
                static_cast<uint8_t>(theme.hudBg.r + 12),
                static_cast<uint8_t>(theme.hudBg.g + 2),
                static_cast<uint8_t>(theme.hudBg.b + 2));
        }

        if (isSelected || isHovered) {
            borderColor = isHellfire ? sf::Color(240, 90, 255) : (isNightmare ? sf::Color(255, 80, 80) : theme.accent);
            borderThickness = 2.5f;
            cardFill = sf::Color(theme.hudBg.r + 18, theme.hudBg.g + 18, theme.hudBg.b + 20);
        } else if (isCompleted && !isNightmare && !isHellfire) {
            borderColor = sf::Color(80, 200, 100);
            borderThickness = 1.5f;
        } else if (!isUnlocked) {
            borderColor = sf::Color(theme.solidTop.r, theme.solidTop.g, theme.solidTop.b, 60);
            cardFill = sf::Color(theme.hudBg.r, theme.hudBg.g, theme.hudBg.b, 140);
        }

        drawCapsule(cx, cy, cardW, cardH, cardFill, borderColor, borderThickness);

        // Level number
        std::string numStr = (i < 9 ? "0" : "") + std::to_string(i + 1);
        sf::Color numColor = isUnlocked ? (isHellfire ? sf::Color(230, 90, 255) : (isNightmare ? sf::Color(255, 100, 80) : theme.accent))
                                        : sf::Color(110, 110, 120);
        drawText("LVL " + numStr, cx + 10, cy + 7, 12, numColor, false);

        // Tier badges
        if (isHellfire && isUnlocked) {
            drawText("\u2620\u26A1", cx + cardW - 30, cy + 7, 12, sf::Color(230, 90, 255, 220), false);
        } else if (isNightmare && isUnlocked) {
            drawText("\u2620", cx + cardW - 22, cy + 7, 13, sf::Color(255, 70, 70, 200), false);
        }

        // Level name
        std::string lvlName = levelManager.getLevelName(i);
        sf::Color nameColor = isUnlocked ? theme.hudText : sf::Color(95, 95, 105);
        drawText(lvlName, cx + 10, cy + 24, 12, nameColor, false);

        // Status
        if (isCompleted) {
            int d = (i < static_cast<int>(levelDeaths.size())) ? levelDeaths[i] : 0;
            drawText("CLEARED (\u2620 " + std::to_string(d) + ")", cx + 10, cy + 47, 10,
                     sf::Color(80, 200, 100), false);
        } else if (isUnlocked) {
            drawText("PLAYABLE ▶", cx + 10, cy + 47, 10, isHellfire ? sf::Color(230, 90, 255) : theme.accent, false);
        } else {
            drawText("LOCKED", cx + 10, cy + 47, 10, sf::Color(110, 110, 120), false);
        }

        // DSA tag inside card
        std::string dsa = levelManager.getDsaConcept(i);
        sf::Color dsaCol = isHellfire
            ? sf::Color(230, 90, 255, isUnlocked ? 180 : 70)
            : (isNightmare ? sf::Color(255, 100, 80, isUnlocked ? 170 : 70)
                           : sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, isUnlocked ? 160 : 65));
        drawText("• " + dsa, cx + 10, cy + 62, 9, dsaCol, false);
    }

    // Tier summary and Prev/Next buttons below cards
    bool isPrevHovered = (mx >= 60 && mx <= 230 && my >= 392 && my <= 424);
    bool isNextHovered = (mx >= 730 && mx <= 900 && my >= 392 && my <= 424);

    drawCapsule(60, 392, 170, 30, theme.hudBg, isPrevHovered ? theme.accent : theme.solidTop, 1.2f);
    drawText("[Q] ◀ PREV TIER", 145, 400, 11, isPrevHovered ? theme.accent : theme.hudText, true);

    drawCapsule(730, 392, 170, 30, theme.hudBg, isNextHovered ? theme.accent : theme.solidTop, 1.2f);
    drawText("NEXT TIER [E] ▶", 815, 400, 11, isNextHovered ? theme.accent : theme.hudText, true);

    std::string tierDesc = (currentTier == 0) ? "Tier 1: Core Algorithms & Foundational Data Structures"
                         : (currentTier == 1) ? "Tier 2: Concurrent Systems, Dynamic Memory & Tree Structures"
                                              : "Tier 3: NP-Hard Chaos, Heuristic Searches & Turing Halting Trials";
    sf::Color tierDescCol = (currentTier == 2) ? sf::Color(220, 80, 255, 200)
                          : (currentTier == 1) ? sf::Color(255, 90, 90, 200)
                                               : sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 170);
    drawText(tierDesc, WINDOW_W / 2.0f, 401, 11, tierDescCol, true);

    // Selected level preview capsule
    std::string selName = levelManager.getLevelName(selectedLevelIndex);
    std::string selDsa  = levelManager.getDsaConcept(selectedLevelIndex);
    std::string selComp = levelManager.getDsaComplexity(selectedLevelIndex);
    std::string selNum  = (selectedLevelIndex < 9 ? "0" : "") + std::to_string(selectedLevelIndex + 1);

    sf::Color selCol = (selectedLevelIndex >= 24) ? sf::Color(230, 90, 255)
                     : (selectedLevelIndex >= 12 ? sf::Color(255, 90, 90) : theme.accent);

    drawCapsule(WINDOW_W / 2.0f - 310, 429, 620, 26,
                sf::Color(theme.hudBg.r, theme.hudBg.g, theme.hudBg.b, 225),
                sf::Color(selCol.r, selCol.g, selCol.b, 130), 1.0f);
    drawText("LVL " + selNum + ": " + selName + "  •  " + selDsa + "  [" + selComp + "]",
             WINDOW_W / 2.0f, 436, 11, selCol, true);

    // Back button
    bool isBackHovered = (mx >= WINDOW_W / 2.0f - 80 && mx <= WINDOW_W / 2.0f + 80 && my >= 465 && my <= 495);
    drawCapsule(WINDOW_W / 2.0f - 80, 465, 160, 30, theme.hudBg, isBackHovered ? theme.accent : theme.solidTop, 1.2f);
    drawText("[ESC] BACK", WINDOW_W / 2.0f, 473, 12, isBackHovered ? theme.accent : theme.hudText, true);

    drawText("Arrow Keys / Mouse to Select  •  Q / E Switch Tier  •  Space / Enter to Play",
             WINDOW_W / 2.0f, 508, 11,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 130), true);
}

void Game::drawDeathOverlay() {
    float alpha = Util::clamp(deathTimer * 4.0f, 0, 1);

    // Red tint flash
    sf::RectangleShape flash({static_cast<float>(WINDOW_W), static_cast<float>(WINDOW_H)});
    flash.setFillColor(sf::Color(theme.danger.r, theme.danger.g, theme.danger.b,
                                  static_cast<uint8_t>(40 * alpha)));
    window.draw(flash);

    // 1. Transparent Person Cutout ONLY — NO background box!
    if (player.hasTextures()) {
        const sf::Texture& sadTex = player.getSadTexture();
        float cutoutH = 96.0f;
        float sW = static_cast<float>(sadTex.getSize().x);
        float sH = static_cast<float>(sadTex.getSize().y);
        float scale = cutoutH / sH;
        float cx = WINDOW_W / 2.0f;
        float cy = 56.0f;

        sf::Sprite sadSpr(sadTex);
        sadSpr.setOrigin({sW * 0.5f, sH * 0.5f});
        sadSpr.setScale({scale, scale});
        sadSpr.setPosition({cx, cy});
        sadSpr.setColor(sf::Color(255, 255, 255, static_cast<uint8_t>(255 * alpha)));
        window.draw(sadSpr);

        // Animated streaming tear drops from face cutout
        float tearCycle = std::fmod(deathTimer * 90.0f, 28.0f);
        for (float dx : {-16.0f, 16.0f}) {
            sf::CircleShape tear(2.6f);
            tear.setFillColor(sf::Color(90, 185, 255, static_cast<uint8_t>(220 * alpha)));
            tear.setPosition({cx + dx, cy + 22.0f + tearCycle});
            window.draw(tear);
        }
    }

    // 2. Roast message
    drawText(deathLine, WINDOW_W / 2.0f, 118.0f, 32,
             sf::Color(theme.danger.r, theme.danger.g, theme.danger.b,
                       static_cast<uint8_t>(255 * alpha)), true);

    // 3. Instant restart prompt
    float promptAlpha = Util::clamp(deathTimer * 6.0f, 0, 1);
    drawText("[ PRESS SPACE OR R TO RETRY ]", WINDOW_W / 2.0f, 148.0f, 13,
             sf::Color(theme.accent.r, theme.accent.g, theme.accent.b,
                       static_cast<uint8_t>(255 * promptAlpha)), true);

    // 4. Comprehensive DSA Concept Educational Panel
    if (deathTimer > 0.15f) {
        float hintAlpha = Util::clamp((deathTimer - 0.15f) * 4.0f, 0, 1);
        uint8_t cardAlpha = static_cast<uint8_t>(245 * hintAlpha);

        float cardW = 780.0f;
        float cardH = 320.0f;
        float cardX = (WINDOW_W - cardW) / 2.0f;
        float cardY = 175.0f;

        // Container card with border
        drawCapsule(cardX, cardY, cardW, cardH,
                    sf::Color(theme.hudBg.r, theme.hudBg.g, theme.hudBg.b, cardAlpha),
                    sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, cardAlpha),
                    1.8f);

        // Concept Header & Level name + Complexity
        std::string compHeader = currentLevel.dsaComplexity.empty() ? "" : "   [" + currentLevel.dsaComplexity + "]";
        drawText("💡 DSA: " + currentLevel.dsaConcept + compHeader, cardX + 24.0f, cardY + 20.0f, 14,
                 sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, cardAlpha), false);

        std::string lvlNum = (currentLevelIndex < 9 ? "0" : "") + std::to_string(currentLevelIndex + 1);
        drawText("LEVEL " + lvlNum + " • " + currentLevel.name, cardX + cardW - 200.0f, cardY + 22.0f, 12,
                 sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, static_cast<uint8_t>(180 * hintAlpha)), false);

        // Header separator
        sf::RectangleShape divider({cardW - 48.0f, 1.5f});
        divider.setPosition({cardX + 24.0f, cardY + 44.0f});
        divider.setFillColor(sf::Color(theme.solidTop.r, theme.solidTop.g, theme.solidTop.b, cardAlpha));
        window.draw(divider);

        // Detailed Multi-Line Explanation
        std::istringstream stream(currentLevel.dsaHint);
        std::string line;
        float textY = cardY + 58.0f;
        while (std::getline(stream, line)) {
            if (line.empty()) {
                textY += 8.0f;
                continue;
            }
            sf::Color col = sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, cardAlpha);
            int fontSize = 12;

            if (line.rfind("WHAT HAPPENED:", 0) == 0 ||
                line.rfind("THE TRAP MECHANIC:", 0) == 0 ||
                line.rfind("KEY TAKEAWAY:", 0) == 0) {
                col = sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, cardAlpha);
                fontSize = 13;
            }
            drawText(line, cardX + 24.0f, textY, fontSize, col, false);
            textY += 18.0f;
        }
    }
}

void Game::drawWinOverlay() {
    float alpha = Util::clamp(winTimer * 3.5f, 0, 1);

    // 1. Transparent Person Cutout ONLY — NO background box!
    if (player.hasTextures()) {
        const sf::Texture& happyTex = player.getHappyTexture();
        float cutoutH = 110.0f;
        float sW = static_cast<float>(happyTex.getSize().x);
        float sH = static_cast<float>(happyTex.getSize().y);
        float scale = cutoutH / sH;
        float cx = WINDOW_W / 2.0f;
        float bounceY = -std::abs(std::sin(winTimer * 8.0f)) * 8.0f;
        float cy = 80.0f + bounceY;

        sf::Sprite happySpr(happyTex);
        happySpr.setOrigin({sW * 0.5f, sH * 0.5f});
        happySpr.setScale({scale, scale});
        happySpr.setPosition({cx, cy});
        happySpr.setColor(sf::Color(255, 255, 255, static_cast<uint8_t>(255 * alpha)));
        window.draw(happySpr);
    }

    drawText("STAGE CLEARED!", WINDOW_W / 2.0f, 160.0f, 44,
             sf::Color(theme.accent.r, theme.accent.g, theme.accent.b,
                       static_cast<uint8_t>(255 * alpha)), true);

    drawText("MASTERED: " + currentLevel.dsaConcept, WINDOW_W / 2.0f, 205.0f, 17,
             theme.hudText, true);
}

void Game::drawWinGameScreen() {
    drawBackground();

    drawText("YOU CONQUERED ALGOTRAP", WINDOW_W / 2.0f, 150, 48,
             sf::Color(65, 200, 95), true);

    drawText("Total Deaths: " + std::to_string(totalDeaths), WINDOW_W / 2.0f, 220, 26,
             theme.hudText, true);

    // Roast evaluation based on deaths
    std::string roast;
    if (totalDeaths == 0) roast = "IMPOSSIBLE. Did you hack the memory buffer?!";
    else if (totalDeaths <= 30) roast = "Exceptional algorithmic precision!";
    else if (totalDeaths <= 80) roast = "The algorithm enjoyed testing your patience.";
    else if (totalDeaths <= 160) roast = "Have you considered checking boundary conditions?";
    else roast = "The floor has permanently memorized your coordinates.";

    drawText(roast, WINDOW_W / 2.0f, 265, 17,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 190), true);

    drawCapsule(WINDOW_W / 2.0f - 130, 330, 260, 46, theme.hudBg, theme.accent, 2.0f);
    drawText("PRESS SPACE FOR MENU", WINDOW_W / 2.0f, 345, 16, theme.accent, true);

    // DSA Summary
    drawText("DSA Concepts Mastered across 36 Levels:", WINDOW_W / 2.0f, 408, 14, theme.accent, true);
    drawText("T1 FOUNDATIONS: Arrays | Stacks | Queues | Binary Search | Two Pointers | Linked Lists | D&C | BFS | Backtracking | Big-O",
             WINDOW_W / 2.0f, 432, 10,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 180), true);
    drawText("T2 NIGHTMARE: Heap | Deadlocks | Recursion | Pointers | Hash Maps | Sliding Window | Heaps | Trie | Merge & Quick Sort | Dijkstra | Ring Buffer",
             WINDOW_W / 2.0f, 450, 10,
             sf::Color(255, 120, 100, 200), true);
    drawText("T3 HELLFIRE: Floyd Cycles | Bitwise XOR | Disjoint Sets | DP Memo | DAG Topo Sort | Segment Trees | A* Search | Red-Black | Race Conditions | Halting | Byzantine | NP-Hard O(N!)",
             WINDOW_W / 2.0f, 468, 10,
             sf::Color(230, 100, 255, 200), true);
}

void Game::drawWipe() {
    if (wipeProgress <= 0.001f) return;

    // Smooth horizontal curtain wipe
    float w = WINDOW_W * wipeProgress;
    sf::RectangleShape wipe({w, static_cast<float>(WINDOW_H)});
    wipe.setPosition({0, 0});
    wipe.setFillColor(sf::Color(14, 16, 22));
    window.draw(wipe);

    // Level Transition Card displayed when curtain is covering screen
    if (wipeProgress >= 0.85f && !transitionTitle.empty()) {
        float cardAlpha = Util::clamp((wipeProgress - 0.85f) / 0.15f, 0, 1);
        uint8_t a = static_cast<uint8_t>(255 * cardAlpha);

        drawText(transitionTitle, WINDOW_W / 2.0f, WINDOW_H / 2.0f - 30, 52,
                 sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, a), true);
        drawText(transitionSubtitle, WINDOW_W / 2.0f, WINDOW_H / 2.0f + 25, 20,
                 sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, a), true);
        drawText("[ DSA: " + transitionDsa + " ]", WINDOW_W / 2.0f, WINDOW_H / 2.0f + 65, 13,
                 sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, static_cast<uint8_t>(180 * cardAlpha)), true);
    }
}

void Game::drawText(const std::string& text, float x, float y,
                     int size, sf::Color color, bool centered) {
    sf::Text t(font, text, size);
    t.setFillColor(color);

    if (centered) {
        sf::FloatRect bounds = t.getLocalBounds();
        t.setOrigin({bounds.size.x / 2.0f, bounds.size.y / 2.0f});
    }

    t.setPosition({x, y});
    window.draw(t);
}
