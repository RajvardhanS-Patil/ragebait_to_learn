#include "Level.hpp"
#include "Constants.hpp"
#include "Vec2.hpp"

using namespace Constants;

// ============================================================
// LevelManager — Builds handcrafted levels
// Each level teaches a DSA concept through its trap mechanics
// (OOP: Abstraction — hides complex level construction)
// ============================================================

// Helper shortcuts for building levels
static AABB floor_seg(float x0, float x1, float y = 480) {
    return {x0, y, x1 - x0, static_cast<float>(WINDOW_H) - y};
}
static AABB wall_left()  { return {-40, -200, 40, static_cast<float>(WINDOW_H) + 400}; }
static AABB wall_right() { return {static_cast<float>(WINDOW_W), -200, 40, static_cast<float>(WINDOW_H) + 400}; }

LevelManager::LevelManager() : levelCount(12) {}

Level LevelManager::buildLevel(int index) const {
    switch (index) {
        case 0:  return buildLevel0();
        case 1:  return buildLevel1();
        case 2:  return buildLevel2();
        case 3:  return buildLevel3();
        case 4:  return buildLevel4();
        case 5:  return buildLevel5();
        case 6:  return buildLevel6();
        case 7:  return buildLevel7();
        case 8:  return buildLevel8();
        case 9:  return buildLevel9();
        case 10: return buildLevel10();
        case 11: return buildLevel11();
        default: return buildLevel0();
    }
}

std::string LevelManager::getLevelName(int index) const {
    switch (index) {
        case 0:  return "JUST WALK";
        case 1:  return "TRUST ISSUES";
        case 2:  return "THE CHASE";
        case 3:  return "WATCH YOUR STEP";
        case 4:  return "CHOOSE WISELY";
        case 5:  return "REVERSE LOGIC";
        case 6:  return "LEAP OF FAITH";
        case 7:  return "DIVIDE & CONQUER";
        case 8:  return "THE MAZE";
        case 9:  return "RECURSION";
        case 10: return "THE GAUNTLET";
        case 11: return "FINAL EXAM: O(N^2)";
        default: return "UNKNOWN";
    }
}

std::string LevelManager::getDsaConcept(int index) const {
    switch (index) {
        case 0:  return "Arrays";
        case 1:  return "Stack (LIFO)";
        case 2:  return "Queue (FIFO)";
        case 3:  return "Linear Search";
        case 4:  return "Binary Search";
        case 5:  return "Two Pointers";
        case 6:  return "Linked List";
        case 7:  return "Divide & Conquer";
        case 8:  return "Breadth-First Search";
        case 9:  return "Backtracking";
        case 10: return "Graph Traversal";
        case 11: return "Big-O Complexity";
        default: return "Computer Science";
    }
}

// ============================================================
// Level 0: "JUST WALK" — DSA: Arrays
// ============================================================

Level LevelManager::buildLevel0() const {
    Level level;
    level.name = "JUST WALK";
    level.subtitle = "just walk to the door :)";
    level.dsaConcept = "Arrays";
    level.dsaHint = "The floor was stored as an array of contiguous segments.\nOne was deleted — just like an array shift.";
    level.spawnPos = {60, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 380));
    level.staticSolids.push_back(floor_seg(520, 960));

    // Collapsing floor in the middle
    level.hazards.push_back(std::make_unique<CollapseFloor>(
        AABB{380, 480, 140, 60},
        AABB{330, 300, 30, 180},
        0.18f, 0.0f
    ));

    // Pop spike right before the door
    level.hazards.push_back(std::make_unique<PopSpike>(
        760, 480, 80,
        AABB{708, 330, 26, 150},
        26.0f, 0.06f, true
    ));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{876, 416}},
        110.0f
    );

    return level;
}

// ============================================================
// Level 1: "TRUST ISSUES" — DSA: Stack (LIFO)
// ============================================================

Level LevelManager::buildLevel1() const {
    Level level;
    level.name = "TRUST ISSUES";
    level.subtitle = "these platforms look sturdy";
    level.dsaConcept = "Stack (LIFO)";
    level.dsaHint = "Platforms fell in LIFO order (Last In, First Out).\nThe last platform stepped on collapsed first!";
    level.spawnPos = {60, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 200));
    level.staticSolids.push_back(floor_seg(760, 960));

    level.platforms.push_back(std::make_unique<CrumblingPlatform>(270, 408, 92, 16, 0.32f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(430, 360, 92, 16, 0.32f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(590, 408, 92, 16, 0.18f));

    level.hazards.push_back(std::make_unique<FallingBlock>(
        AABB{440, 40, 70, 42},
        AABB{430, 200, 92, 170},
        540.0f
    ));

    level.hazards.push_back(std::make_unique<PopSpike>(
        764, 480, 70,
        AABB{700, 330, 20, 150},
        26.0f, 0.02f, true
    ));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{876, 416}},
        110.0f
    );

    return level;
}

// ============================================================
// Level 2: "THE CHASE" — DSA: Queue (FIFO)
// ============================================================

Level LevelManager::buildLevel2() const {
    Level level;
    level.name = "THE CHASE";
    level.subtitle = "catch the door if you can";
    level.dsaConcept = "Queue (FIFO)";
    level.dsaHint = "The door dequeued destinations in First In, First Out order.\nAnticipate its next enqueued position!";
    level.spawnPos = {60, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 960));

    level.staticSolids.push_back(AABB{400, 360, 160, 16});

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{
            {876, 416},     // starts here
            {60, 296},      // flees to top-left
            {480, 296},     // then center platform
            {876, 416},     // finally comes back (settled)
        },
        100.0f
    );

    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{380, 340}, {580, 340}},
        18.0f, 110.0f
    ));

    return level;
}

// ============================================================
// Level 3: "WATCH YOUR STEP" — DSA: Linear Search
// ============================================================

Level LevelManager::buildLevel3() const {
    Level level;
    level.name = "WATCH YOUR STEP";
    level.subtitle = "every step holds a surprise";
    level.dsaConcept = "Linear Search";
    level.dsaHint = "Traps were hidden at sequential intervals.\nYou traversed index by index to find safe ground!";
    level.spawnPos = {60, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 960));

    float spikeXs[] = {200, 340, 480, 620, 760};
    for (float sx : spikeXs) {
        level.hazards.push_back(std::make_unique<PopSpike>(
            sx, 480, 40,
            AABB{sx - 20, 300, 40, 180},
            30.0f, 0.0f, true
        ));
    }

    level.hazards.push_back(std::make_unique<Crusher>(
        830, 60, 0, 480, 46, 2.5f, 0.0f
    ));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{876, 416}},
        110.0f
    );

    return level;
}

// ============================================================
// Level 4: "CHOOSE WISELY" — DSA: Binary Search
// ============================================================

Level LevelManager::buildLevel4() const {
    Level level;
    level.name = "CHOOSE WISELY";
    level.subtitle = "three doors: one is real, two are deadly";
    level.dsaConcept = "Binary Search";
    level.dsaHint = "Multiple choices, but process of elimination\nnarrows down the search space like a decision tree.";
    level.spawnPos = {60, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 960));

    // Ceiling spikes for ambiance
    level.hazards.push_back(std::make_unique<StaticSpike>(
        0, 0, static_cast<float>(WINDOW_W), 20.0f, false
    ));

    level.staticSolids.push_back(AABB{360, 380, 128, 16});

    // The real door is in the middle on the raised platform
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{460, 316}},
        110.0f
    );

    level.fakeDoors.push_back(std::make_unique<FakeDoor>(380, 416, "this one"));
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(540, 416, "no, this one"));

    level.hazards.push_back(std::make_unique<FallingBlock>(
        AABB{455, 40, 50, 40},
        AABB{350, 200, 260, 200},
        380.0f
    ));

    return level;
}

// ============================================================
// Level 5: "REVERSE LOGIC" — DSA: Two Pointers
// ============================================================

Level LevelManager::buildLevel5() const {
    Level level;
    level.name = "REVERSE LOGIC";
    level.subtitle = "moving platforms converging from opposite ends";
    level.dsaConcept = "Two Pointers";
    level.dsaHint = "Two platforms moved inward like two pointers (left & right)\nconverging toward the middle!";
    level.spawnPos = {60, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 200));
    level.staticSolids.push_back(floor_seg(760, 960));

    // Two moving platforms traveling in opposite directions (two pointers)
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        220, 420, 90, 16, 420, 420, 130.0f, 0.0f, 0.2f
    ));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        650, 360, 90, 16, 450, 360, 130.0f, 0.5f, 0.2f
    ));

    // Saw between them
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{350, 470}, {600, 470}},
        18.0f, 120.0f
    ));

    // Pop spike on the landing
    level.hazards.push_back(std::make_unique<PopSpike>(
        760, 480, 60,
        AABB{710, 330, 20, 150},
        26.0f, 0.04f, true
    ));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{876, 416}},
        110.0f
    );

    return level;
}

// ============================================================
// Level 6: "LEAP OF FAITH" — DSA: Linked List
// ============================================================

Level LevelManager::buildLevel6() const {
    Level level;
    level.name = "LEAP OF FAITH";
    level.subtitle = "nodes phase in and out sequentially";
    level.dsaConcept = "Linked List";
    level.dsaHint = "Platforms cycled like traversing linked list node pointers.\nTiming is everything when nodes are dynamically phased!";
    level.spawnPos = {60, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 180));
    level.staticSolids.push_back(floor_seg(800, 960));

    // Four blinking platform nodes in sequence
    level.platforms.push_back(std::make_unique<BlinkPlatform>(
        230, 410, 80, 16, 2.6f, 0.65f, 0.0f
    ));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(
        380, 360, 80, 16, 2.6f, 0.65f, 0.25f
    ));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(
        530, 320, 80, 16, 2.6f, 0.65f, 0.50f
    ));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(
        670, 370, 80, 16, 2.6f, 0.65f, 0.75f
    ));

    // Spikes underneath
    level.hazards.push_back(std::make_unique<StaticSpike>(
        180, 520, 620, 24.0f, true
    ));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{876, 416}},
        100.0f
    );

    return level;
}

// ============================================================
// Level 7: "DIVIDE & CONQUER" — DSA: Divide and Conquer
// ============================================================

Level LevelManager::buildLevel7() const {
    Level level;
    level.name = "DIVIDE & CONQUER";
    level.subtitle = "split the problem into two subproblems";
    level.dsaConcept = "Divide & Conquer";
    level.dsaHint = "The chamber was bisected by a divider.\nSolving the upper subproblem opened the way!";
    level.spawnPos = {60, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());

    // Central dividing barrier
    level.staticSolids.push_back(AABB{460, 0, 40, 360});

    // Lower path
    level.staticSolids.push_back(floor_seg(0, 200));
    level.staticSolids.push_back(floor_seg(200, 460));
    level.staticSolids.push_back(floor_seg(500, 960));

    // Lower path fake door trap
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(380, 416, "trap"));

    // Lower path collapsing floor
    level.hazards.push_back(std::make_unique<CollapseFloor>(
        AABB{220, 480, 140, 60},
        AABB{180, 300, 30, 180},
        0.18f, 0.0f
    ));

    // Upper route platforms
    level.staticSolids.push_back(AABB{100, 340, 100, 16});
    level.staticSolids.push_back(AABB{260, 260, 100, 16});
    level.staticSolids.push_back(AABB{430, 180, 100, 16});
    level.staticSolids.push_back(AABB{600, 260, 100, 16});
    level.staticSolids.push_back(AABB{740, 340, 100, 16});

    // Falling block on upper path
    level.hazards.push_back(std::make_unique<FallingBlock>(
        AABB{450, 40, 60, 40},
        AABB{410, 100, 140, 100},
        180.0f
    ));

    // Real door on the right side
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{876, 416}},
        110.0f
    );

    return level;
}

// ============================================================
// Level 8: "THE MAZE" — DSA: Breadth-First Search (BFS)
// ============================================================

Level LevelManager::buildLevel8() const {
    Level level;
    level.name = "THE MAZE";
    level.subtitle = "find the shortest safe traversal";
    level.dsaConcept = "Breadth-First Search";
    level.dsaHint = "Multiple tiers formed a search graph.\nBFS finds the shortest unweighted path around crushers!";
    level.spawnPos = {60, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 960));

    // Multi-tier platforms
    level.staticSolids.push_back(AABB{180, 380, 160, 16});
    level.staticSolids.push_back(AABB{420, 300, 160, 16});
    level.staticSolids.push_back(AABB{660, 220, 160, 16});
    level.staticSolids.push_back(AABB{820, 150, 120, 16});

    // Crushers guarding the tiers
    level.hazards.push_back(std::make_unique<Crusher>(
        280, 50, 0, 380, 40, 2.2f, 0.0f
    ));
    level.hazards.push_back(std::make_unique<Crusher>(
        520, 50, 0, 300, 40, 2.2f, 0.5f
    ));

    // Fake door on tier 1
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(200, 316, "exit?"));

    // Real door on the top tier
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{850, 86}},
        110.0f
    );

    return level;
}

// ============================================================
// Level 9: "RECURSION" — DSA: Backtracking
// ============================================================

Level LevelManager::buildLevel9() const {
    Level level;
    level.name = "RECURSION";
    level.subtitle = "stack pushed to base case... now unwind!";
    level.dsaConcept = "Backtracking";
    level.dsaHint = "Touching the end reached the base case.\nYou had to backtrack all the way to the start to exit!";
    level.spawnPos = {60, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 960));

    // Door starts at right, but flees ALL THE WAY BACK TO SPAWN when reached!
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{
            {876, 416},     // initial bait
            {60, 416},      // unwinds all the way back to base case!
        },
        90.0f
    );

    // Saw patrolling the return route
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{750, 450}, {250, 450}},
        18.0f, 130.0f
    ));

    // Mid-air platforms for jumping over the returning saw
    level.staticSolids.push_back(AABB{360, 370, 100, 16});
    level.staticSolids.push_back(AABB{540, 370, 100, 16});

    // Pop spike triggered on the return trip
    level.hazards.push_back(std::make_unique<PopSpike>(
        200, 480, 50,
        AABB{220, 330, 20, 150},
        26.0f, 0.0f, true
    ));

    return level;
}

// ============================================================
// Level 10: "THE GAUNTLET" — DSA: Graph Traversal
// ============================================================

Level LevelManager::buildLevel10() const {
    Level level;
    level.name = "THE GAUNTLET";
    level.subtitle = "directed acyclic danger";
    level.dsaConcept = "Graph Traversal";
    level.dsaHint = "Multiple connected nodes with distinct hazard weights.\nGraph traversal requires evaluating each edge carefully!";
    level.spawnPos = {50, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());

    level.staticSolids.push_back(floor_seg(0, 230));
    level.staticSolids.push_back(floor_seg(360, 960));

    level.staticSolids.push_back(AABB{40, 264, 130, 16});
    level.staticSolids.push_back(AABB{205, 336, 90, 14});
    level.staticSolids.push_back(AABB{330, 410, 80, 14});

    level.hazards.push_back(std::make_unique<CollapseFloor>(
        AABB{230, 480, 130, 60},
        AABB{170, 280, 24, 200},
        0.18f, 0.0f
    ));

    level.hazards.push_back(std::make_unique<FallingBlock>(
        AABB{420, 40, 64, 42},
        AABB{400, 200, 104, 280},
        540.0f
    ));

    level.hazards.push_back(std::make_unique<PopSpike>(
        800, 480, 70,
        AABB{750, 330, 20, 150},
        26.0f, 0.05f, true
    ));

    level.hazards.push_back(std::make_unique<PopSpike>(
        218, 336, 64,
        AABB{205, 240, 90, 96},
        26.0f, 0.5f, true
    ));

    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{500, 200}, {500, 430}},
        20.0f, 150.0f
    ));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{
            {884, 416},
            {70, 200},
        },
        70.0f
    );

    return level;
}

// ============================================================
// Level 11: "FINAL EXAM: O(N^2)" — DSA: Big-O Complexity
// ============================================================

Level LevelManager::buildLevel11() const {
    Level level;
    level.name = "FINAL EXAM: O(N^2)";
    level.subtitle = "quadratic traps, exponential rage";
    level.dsaConcept = "Big-O Complexity";
    level.dsaHint = "Quadratic difficulty! Nested loops of crushers, saws, and crumblers\nrequire optimal algorithmic execution to conquer.";
    level.spawnPos = {50, 440};

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 180));
    level.staticSolids.push_back(floor_seg(820, 960));

    // Spike pit in between
    level.hazards.push_back(std::make_unique<StaticSpike>(
        180, 520, 640, 26.0f, true
    ));

    // Stepping stones over the pit
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(220, 420, 80, 16, 0.35f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(340, 370, 80, 16, 480, 370, 110.0f, 0.0f, 0.2f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(580, 370, 80, 16, 0.28f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(700, 410, 80, 16, 620, 410, 110.0f, 0.5f, 0.2f));

    // Dual alternating crushers
    level.hazards.push_back(std::make_unique<Crusher>(
        280, 50, 0, 420, 40, 2.0f, 0.0f
    ));
    level.hazards.push_back(std::make_unique<Crusher>(
        640, 50, 0, 410, 40, 2.0f, 0.5f
    ));

    // Pop spike at the final exit landing
    level.hazards.push_back(std::make_unique<PopSpike>(
        820, 480, 60,
        AABB{780, 320, 20, 160},
        28.0f, 0.02f, true
    ));

    // Fake door right before the real door
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(840, 416, "easy out"));

    // Real door perched above
    level.staticSolids.push_back(AABB{870, 340, 80, 16});
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{884, 276}},
        80.0f
    );

    return level;
}
