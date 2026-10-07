#include "Game.hpp"
#include "Constants.hpp"
#include "Vec2.hpp"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <sstream>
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
                    // Play button
                    if (mx >= cx - 120 && mx <= cx + 120 && my >= 280 && my <= 334) {
                        startGame(highestUnlockedLevel);
                    }
                    // Level select button
                    else if (mx >= cx - 120 && mx <= cx + 120 && my >= 348 && my <= 396) {
                        selectedLevelIndex = highestUnlockedLevel;
                        state = GameState::LEVEL_SELECT;
                    }
                }
                // Level select mouse clicks
                else if (state == GameState::LEVEL_SELECT) {
                    float startX = 60.0f;
                    float startY = 120.0f;
                    float cardW = 195.0f;
                    float cardH = 88.0f;
                    float gapX = 20.0f;
                    float gapY = 18.0f;
                    int cols = 4;

                    for (int i = 0; i < levelManager.getLevelCount(); ++i) {
                        int col = i % cols;
                        int row = i / cols;
                        float cx = startX + col * (cardW + gapX);
                        float cy = startY + row * (cardH + gapY);

                        if (mx >= cx && mx <= cx + cardW && my >= cy && my <= cy + cardH) {
                            if (i <= highestUnlockedLevel) {
                                startGame(i);
                            }
                            break;
                        }
                    }

                    // Back button at bottom
                    if (mx >= WINDOW_W / 2.0f - 80 && mx <= WINDOW_W / 2.0f + 80 && my >= 468 && my <= 508) {
                        state = GameState::MENU;
                    }
                }
                // Dead state mouse click = instant retry
                else if (state == GameState::DEAD) {
                    restartLevelInstant();
                }
                // In-Game top HUD clicks
                else if (state == GameState::PLAYING) {
                    // Level select button in HUD
                    if (mx >= WINDOW_W - 190 && mx <= WINDOW_W - 16 && my >= 14 && my <= 48) {
                        selectedLevelIndex = currentLevelIndex;
                        state = GameState::LEVEL_SELECT;
                    }
                }
            }
        }
        else if (const auto* keyPress = event.getIf<sf::Event::KeyPressed>()) {
            input.handleKeyPress(keyPress->code);

            // ---- State-specific Key Actions ----

            if (state == GameState::MENU) {
                if (keyPress->code == sf::Keyboard::Key::Space ||
                    keyPress->code == sf::Keyboard::Key::Enter) {
                    startGame(highestUnlockedLevel);
                } else if (keyPress->code == sf::Keyboard::Key::L) {
                    selectedLevelIndex = highestUnlockedLevel;
                    state = GameState::LEVEL_SELECT;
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

void Game::updateLevelSelect(float dt) {
    (void)dt;
}

void Game::updatePlaying(float dt) {
    InputManager& input = InputManager::instance();

    // Player input
    int dir = 0;
    if (input.isLeftHeld()) dir -= 1;
    if (input.isRightHeld()) dir += 1;
    player.move(dir);

    if (input.isJumpBuffered()) {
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
// Game Actions
// ============================================================

void Game::startGame(int startLevel) {
    currentLevelIndex = std::clamp(startLevel, 0, levelManager.getLevelCount() - 1);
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
    // ==========================================
    // TOP BAR: Clean, Minimalist Level Devil UI
    // Completely elevated above the gameplay area!
    // ==========================================

    // Left Capsule: Level Index & Name
    float leftW = 220.0f;
    drawCapsule(16, 12, leftW, 32, theme.hudBg, theme.solidTop, 1.0f);

    std::string numStr = (currentLevelIndex < 9 ? "0" : "") + std::to_string(currentLevelIndex + 1);
    drawText("LVL " + numStr, 26, 20, 13, theme.accent, false);
    drawText(currentLevel.name, 90, 20, 13, theme.hudText, false);

    // Center Capsule: Level Subtitle / Clue (Never obscuring platforms!)
    if (!currentLevel.subtitle.empty()) {
        float centerW = 340.0f;
        float centerX = (WINDOW_W - centerW) / 2.0f;
        drawCapsule(centerX, 12, centerW, 32, sf::Color(theme.hudBg.r, theme.hudBg.g, theme.hudBg.b, 200), theme.solidTop, 1.0f);
        drawText(currentLevel.subtitle, WINDOW_W / 2.0f, 20, 13, theme.hudText, true);
    }

    // Right Capsule 1: Death Counter
    float deathX = WINDOW_W - 305.0f;
    drawCapsule(deathX, 12, 110, 32, theme.hudBg, theme.solidTop, 1.0f);
    drawText("DEATHS: " + std::to_string(totalDeaths), deathX + 55, 20, 12, theme.danger, true);

    // Right Capsule 2: Quick Controls / Menu button
    float menuX = WINDOW_W - 180.0f;
    drawCapsule(menuX, 12, 164, 32, theme.hudBg, theme.solidTop, 1.0f);
    drawText("[R] RETRY  [L] LEVELS", menuX + 82, 20, 12, theme.hudText, true);

    // ==========================================
    // BOTTOM BAR: DSA Concept Badge
    // Strictly beneath floor level (floor is at y = 480)
    // ==========================================
    float dsaW = 240.0f;
    float dsaX = WINDOW_W - dsaW - 16.0f;
    float dsaY = WINDOW_H - 28.0f;
    drawText("DSA: " + currentLevel.dsaConcept, dsaX + dsaW / 2.0f, dsaY, 12,
             sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, 170), true);
}

void Game::drawMenu() {
    drawBackground();

    // Title
    drawText("ALGOTRAP", WINDOW_W / 2.0f, 130, 68, theme.danger, true);
    drawText("the algorithm is out to get you", WINDOW_W / 2.0f, 185, 18,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 220), true);

    // Animated accent line
    float lineW = 220 + std::sin(gameTime * 2.5f) * 35;
    sf::RectangleShape line({lineW, 3});
    line.setPosition({WINDOW_W / 2.0f - lineW / 2, 208});
    line.setFillColor(theme.accent);
    window.draw(line);

    // Play button
    float btnX = WINDOW_W / 2.0f - 120;
    float btnY = 270;
    drawCapsule(btnX, btnY, 240, 48, theme.hudBg, theme.accent, 2.0f);
    drawText("PRESS SPACE TO PLAY", WINDOW_W / 2.0f, btnY + 16, 17, theme.accent, true);

    // Level Select button
    float lvlBtnY = 330;
    drawCapsule(btnX, lvlBtnY, 240, 44, theme.hudBg, theme.solidTop, 1.5f);
    drawText("LEVEL SELECT [L]", WINDOW_W / 2.0f, lvlBtnY + 14, 15, theme.hudText, true);

    // Progression summary
    int clearedCount = 0;
    for (bool c : levelCompleted) if (c) clearedCount++;
    std::string progStr = "Levels Cleared: " + std::to_string(clearedCount) + " / " +
                          std::to_string(levelManager.getLevelCount());
    drawText(progStr, WINDOW_W / 2.0f, 395, 14,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 180), true);

    // Controls hint
    drawText("Arrow Keys / WASD: Move   |   Space: Jump   |   T: Theme",
             WINDOW_W / 2.0f, 445, 13,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 140), true);
    drawText("A C++ OOP + DSA Platformer Project", WINDOW_W / 2.0f, 475, 12,
             sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, 130), true);
}

void Game::drawLevelSelect() {
    drawBackground();

    // Title & Header
    drawText("LEVEL SELECT", WINDOW_W / 2.0f, 40, 38, theme.accent, true);

    int clearedCount = 0;
    for (bool c : levelCompleted) if (c) clearedCount++;
    std::string statusText = "Cleared: " + std::to_string(clearedCount) + " / " +
                             std::to_string(levelManager.getLevelCount()) +
                             "   •   Total Deaths: " + std::to_string(totalDeaths);
    drawText(statusText, WINDOW_W / 2.0f, 75, 14,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 190), true);

    // Level grid (4 columns x 3 rows)
    float startX = 60.0f;
    float startY = 110.0f;
    float cardW = 195.0f;
    float cardH = 88.0f;
    float gapX = 20.0f;
    float gapY = 18.0f;
    int cols = 4;

    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    float mx = static_cast<float>(mousePos.x);
    float my = static_cast<float>(mousePos.y);

    for (int i = 0; i < levelManager.getLevelCount(); ++i) {
        int col = i % cols;
        int row = i / cols;
        float cx = startX + col * (cardW + gapX);
        float cy = startY + row * (cardH + gapY);

        bool isUnlocked = (i <= highestUnlockedLevel);
        bool isCompleted = (i < static_cast<int>(levelCompleted.size()) && levelCompleted[i]);
        bool isSelected = (i == selectedLevelIndex);
        bool isHovered = (mx >= cx && mx <= cx + cardW && my >= cy && my <= cy + cardH);

        // Determine border and fill
        sf::Color borderColor = theme.solidTop;
        float borderThickness = 1.0f;
        sf::Color cardFill = theme.hudBg;

        if (isSelected || isHovered) {
            borderColor = theme.accent;
            borderThickness = 2.5f;
            cardFill = sf::Color(theme.hudBg.r + 15, theme.hudBg.g + 15, theme.hudBg.b + 15);
        } else if (isCompleted) {
            borderColor = sf::Color(80, 190, 100);
            borderThickness = 1.5f;
        } else if (!isUnlocked) {
            borderColor = sf::Color(theme.solidTop.r, theme.solidTop.g, theme.solidTop.b, 80);
            cardFill = sf::Color(theme.hudBg.r, theme.hudBg.g, theme.hudBg.b, 160);
        }

        drawCapsule(cx, cy, cardW, cardH, cardFill, borderColor, borderThickness);

        // Card Text
        std::string numStr = (i < 9 ? "0" : "") + std::to_string(i + 1);
        sf::Color numColor = isUnlocked ? theme.accent : sf::Color(120, 120, 130);
        drawText("LVL " + numStr, cx + 12, cy + 10, 13, numColor, false);

        std::string lvlName = levelManager.getLevelName(i);
        sf::Color nameColor = isUnlocked ? theme.hudText : sf::Color(100, 100, 110);
        drawText(lvlName, cx + 12, cy + 28, 14, nameColor, false);

        // Status line
        if (isCompleted) {
            int d = (i < static_cast<int>(levelDeaths.size())) ? levelDeaths[i] : 0;
            drawText("CLEARED ✓ (💀 " + std::to_string(d) + ")", cx + 12, cy + 54, 11,
                     sf::Color(80, 200, 100), false);
        } else if (isUnlocked) {
            drawText("PLAYABLE ▶", cx + 12, cy + 54, 11, theme.accent, false);
        } else {
            drawText("LOCKED 🔒", cx + 12, cy + 54, 11, sf::Color(120, 120, 130), false);
        }

        // DSA tag
        std::string dsa = levelManager.getDsaConcept(i);
        drawText(dsa, cx + cardW - 12, cy + 10, 10,
                 sf::Color(theme.accent.r, theme.accent.g, theme.accent.b, isUnlocked ? 140 : 60), false);
    }

    // Back button & Instructions
    drawCapsule(WINDOW_W / 2.0f - 80, 468, 160, 36, theme.hudBg, theme.solidTop, 1.0f);
    drawText("[ESC] BACK", WINDOW_W / 2.0f, 478, 13, theme.hudText, true);

    drawText("Arrow Keys / Mouse to Select  •  Space / Enter to Play",
             WINDOW_W / 2.0f, 514, 12,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 150), true);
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

        // Concept Header & Level name
        drawText("💡 DSA CONCEPT: " + currentLevel.dsaConcept, cardX + 24.0f, cardY + 20.0f, 16,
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
    drawText("DSA Concepts Mastered:", WINDOW_W / 2.0f, 415, 14, theme.accent, true);
    drawText("Arrays | Stacks | Queues | Linear & Binary Search | Two Pointers | Linked Lists | Trees | BFS | Backtracking | Complexity",
             WINDOW_W / 2.0f, 442, 11,
             sf::Color(theme.hudText.r, theme.hudText.g, theme.hudText.b, 160), true);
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
