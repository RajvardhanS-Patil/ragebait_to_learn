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

LevelManager::LevelManager() : levelCount(36) {}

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
        case 12: return buildLevel12();
        case 13: return buildLevel13();
        case 14: return buildLevel14();
        case 15: return buildLevel15();
        case 16: return buildLevel16();
        case 17: return buildLevel17();
        case 18: return buildLevel18();
        case 19: return buildLevel19();
        case 20: return buildLevel20();
        case 21: return buildLevel21();
        case 22: return buildLevel22();
        case 23: return buildLevel23();
        case 24: return buildLevel24();
        case 25: return buildLevel25();
        case 26: return buildLevel26();
        case 27: return buildLevel27();
        case 28: return buildLevel28();
        case 29: return buildLevel29();
        case 30: return buildLevel30();
        case 31: return buildLevel31();
        case 32: return buildLevel32();
        case 33: return buildLevel33();
        case 34: return buildLevel34();
        case 35: return buildLevel35();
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
        case 12: return "MEMORY LEAK";
        case 13: return "DEADLOCK";
        case 14: return "STACK OVERFLOW";
        case 15: return "SEGFAULT";
        case 16: return "HASH COLLISION";
        case 17: return "SLIDING WINDOW";
        case 18: return "PRIORITY QUEUE";
        case 19: return "TRIE SEARCH";
        case 20: return "MERGE SORT";
        case 21: return "QUICK SORT";
        case 22: return "DIJKSTRA'S PATH";
        case 23: return "CIRCULAR BUFFER";
        case 24: return "CYCLE DETECTION";
        case 25: return "BIT MANIPULATION";
        case 26: return "UNION-FIND";
        case 27: return "MEMOIZATION";
        case 28: return "TOPOLOGICAL SORT";
        case 29: return "SEGMENT TREE";
        case 30: return "A* SEARCH";
        case 31: return "RED-BLACK TREE";
        case 32: return "RACE CONDITION";
        case 33: return "HALTING PROBLEM";
        case 34: return "BYZANTINE FAULT";
        case 35: return "SINGULARITY: O(N!)";
        default: return "UNKNOWN";
    }
}

std::string LevelManager::getDsaConcept(int index) const {
    switch (index) {
        case 0:  return "Arrays & Memory";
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
        case 11: return "Big-O Quadratic";
        case 12: return "Heap Allocation";
        case 13: return "Deadlock & Mutex";
        case 14: return "Call Stack Depth";
        case 15: return "Pointer Arithmetic";
        case 16: return "Hash Maps & Collision";
        case 17: return "Sliding Window";
        case 18: return "Priority Queue (Heap)";
        case 19: return "Prefix Tree (Trie)";
        case 20: return "Merge Sort";
        case 21: return "Quicksort Partition";
        case 22: return "Dijkstra Shortest Path";
        case 23: return "Circular Buffer (Ring)";
        case 24: return "Floyd Cycle Detection";
        case 25: return "Bitwise XOR & Masks";
        case 26: return "Disjoint Set (DSU)";
        case 27: return "Dynamic Programming";
        case 28: return "DAG Topological Sort";
        case 29: return "Segment Tree Queries";
        case 30: return "A* Heuristic Search";
        case 31: return "Red-Black Tree";
        case 32: return "Race Condition & Sync";
        case 33: return "Turing Undecidability";
        case 34: return "Byzantine Fault";
        case 35: return "NP-Hard Factorial O(N!)";
        default: return "Computer Science";
    }
}

std::string LevelManager::getDsaComplexity(int index) const {
    switch (index) {
        case 0:  return "O(1) Access • O(N) Shift";
        case 1:  return "O(1) Push/Pop • LIFO";
        case 2:  return "O(1) Enqueue/Dequeue • FIFO";
        case 3:  return "Time: O(N) • Space: O(1)";
        case 4:  return "Time: O(log N) • Space: O(1)";
        case 5:  return "Time: O(N) • Space: O(1)";
        case 6:  return "O(1) Insert • O(N) Traversal";
        case 7:  return "T(N) = 2T(N/2) + O(N)";
        case 8:  return "Time: O(V + E) • Space: O(V)";
        case 9:  return "Time: O(2^N) • State Pruning";
        case 10: return "Time: O(V + E) • Cycle Detection";
        case 11: return "Time: O(N^2) Nested Loops";
        case 12: return "Dynamic Heap • RAII Dealloc";
        case 13: return "Circular Wait • Lock Ordering";
        case 14: return "Depth Limit • Frame Unwinding";
        case 15: return "Address Bounds • SigSegv";
        case 16: return "Avg O(1) • Linear Probing O(N)";
        case 17: return "Time: O(N) • Subarray [L, R]";
        case 18: return "O(log N) Push/Pop • Binary Heap";
        case 19: return "Time: O(L) Search • Subtree Pruning";
        case 20: return "Time: O(N log N) • Space: O(N)";
        case 21: return "Avg O(N log N) • Worst O(N^2)";
        case 22: return "Time: O((V + E) log V) Min-Cost";
        case 23: return "Time: O(1) • Modulo Wrap (i % N)";
        case 24: return "Time: O(N) • Space: O(1) Pointers";
        case 25: return "Time: O(1) Bitwise Masks";
        case 26: return "Time: O(alpha(N)) Inverse Ackermann";
        case 27: return "Time: O(N) Memoized • Table Lookup";
        case 28: return "Time: O(V + E) • In-Degree Zero";
        case 29: return "Query: O(log N) • Range Update";
        case 30: return "Space/Time: O(b^d) Heuristic f(n)";
        case 31: return "Height <= 2 log(N+1) • Rotations";
        case 32: return "Non-Deterministic • Mutex Lock";
        case 33: return "Undecidable • Turing Halting";
        case 34: return "Quorum N >= 3f + 1 Nodes";
        case 35: return "Factorial Time: O(N!) Combinatorial";
        default: return "Computational Complexity";
    }
}

// ============================================================
// Level 0: "JUST WALK" — DSA: Arrays
// ============================================================

Level LevelManager::buildLevel0() const {
    Level level;
    level.name = "JUST WALK";
    level.subtitle = "just walk to the door :)";
    level.dsaConcept = "Arrays & Memory";
    level.dsaComplexity = "O(1) Access • O(N) Shift";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "An Array stores elements in contiguous memory. Deleting or resizing an element requires\n"
                    "shifting adjacent elements in O(N) time, creating unexpected memory voids!\n\n"
                    "THE TRAP MECHANIC:\n"
                    "The floor was allocated as contiguous array blocks. Mid-stride, an index was deallocated,\n"
                    "opening an empty pit beneath you. A surprise pop spike tested your index bounds check!\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Time: O(1) random access by index, but O(N) insertion/deletion. Always validate array bounds.";
    level.spawnPos = {60, 440};

    level.notes.push_back({190, 460, "arr[0..1]", 11});
    level.notes.push_back({450, 460, "DELETE arr[2] (VOID)", 11});
    level.notes.push_back({740, 460, "arr[3] (BOUNDS CHECK)", 11});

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
    level.dsaComplexity = "O(1) Push/Pop • LIFO";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "A Stack is a Last-In, First-Out (LIFO) container. Push and Pop occur exclusively at the top of the stack.\n\n"
                    "THE TRAP MECHANIC:\n"
                    "The stepping stones simulated active stack frames. Pausing on the most recently pushed platform popped\n"
                    "it immediately from memory, crumbling under your feet while a falling block was pushed from above!\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Time: O(1) Push and Pop operations. Stack frames pop in reverse chronological order.";
    level.spawnPos = {60, 440};

    level.notes.push_back({316, 388, "FRAME #1 [PUSH]", 11});
    level.notes.push_back({476, 340, "FRAME #2 [PUSH]", 11});
    level.notes.push_back({636, 388, "FRAME #3 [POP!]", 11});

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
    level.dsaComplexity = "O(1) Enqueue/Dequeue • FIFO";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "A Queue enforces strict First-In, First-Out (FIFO) ordering. Items enqueue at the rear and dequeue from front.\n\n"
                    "THE TRAP MECHANIC:\n"
                    "The exit door maintained an internal waypoint queue. Every approach dequeued the current coordinate\n"
                    "and dispatched it to the next enqueued location! You must anticipate queue order to intercept it.\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Time: O(1) Enqueue/Dequeue. Used in Breadth-First Search, event scheduling, and buffer pipelines.";
    level.spawnPos = {60, 440};

    level.notes.push_back({100, 460, "ENQUEUE (REAR)", 11});
    level.notes.push_back({480, 340, "BUFFER NODE", 11});
    level.notes.push_back({860, 460, "DEQUEUE (FRONT)", 11});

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
    level.dsaComplexity = "Time: O(N) • Space: O(1)";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "Linear Search inspects items sequentially from index 0 to N-1. In the worst case, checking\n"
                    "unsorted memory requires O(N) linear time.\n\n"
                    "THE TRAP MECHANIC:\n"
                    "Pop spikes were embedded sequentially across the corridor. Rushing blindly triggered worst-case\n"
                    "consecutive trap hits! Deliberate step-by-step verification was necessary to reach the target key.\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Time: Best O(1), Worst O(N). Linear scanning is optimal only for unsorted, small data sets.";
    level.spawnPos = {60, 440};

    level.notes.push_back({200, 460, "arr[0] != KEY", 11});
    level.notes.push_back({480, 460, "arr[2] != KEY", 11});
    level.notes.push_back({760, 460, "arr[4] == KEY!", 11});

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
    level.dsaComplexity = "Time: O(log N) • Space: O(1)";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "Binary Search divides a sorted search space in half each step: evaluate arr[mid], then prune\n"
                    "either the left or right half, achieving logarithmic O(log N) performance.\n\n"
                    "THE TRAP MECHANIC:\n"
                    "Three doors represented [Low, Mid, High]. Ground-floor doors were deadly fake traps. Selecting\n"
                    "the central midpoint ledge pruned the invalid halves and unlocked the true exit!\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Time: O(log N) on sorted data. Halving the problem space reduces 1,000,000 items to just 20 checks.";
    level.spawnPos = {60, 440};

    level.notes.push_back({180, 460, "[ LOW: INVALID ]", 11});
    level.notes.push_back({424, 360, "[ MID: VALID ]", 11});
    level.notes.push_back({760, 460, "[ HIGH: INVALID ]", 11});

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
    level.dsaComplexity = "Time: O(N) • Space: O(1)";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "The Two Pointers technique maintains two index pointers (Left = 0, Right = N-1) converging toward\n"
                    "each other to solve palindrome checks, sorted pair sums, and partitioning in optimal O(N) time.\n\n"
                    "THE TRAP MECHANIC:\n"
                    "Two moving platforms traveled in opposite directions toward a central saw. Hesitating as the pointers\n"
                    "crossed left you stranded over the blade! Synchronized transfer at the midpoint was required.\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Time: O(N) linear scan, Space: O(1) auxiliary. Replaces brute-force O(N^2) nested loops.";
    level.spawnPos = {60, 440};

    level.notes.push_back({120, 460, "PTR_L ->", 11});
    level.notes.push_back({480, 340, "MIDPOINT CONVERGENCE", 11});
    level.notes.push_back({800, 460, "<- PTR_R", 11});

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
    level.dsaComplexity = "O(1) Insert • O(N) Traversal";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "A Linked List stores elements in dynamically allocated nodes linked via memory pointers.\n"
                    "Nodes do not reside in contiguous space and must be traversed sequentially via 'next' pointers.\n\n"
                    "THE TRAP MECHANIC:\n"
                    "Platforms phased in and out sequentially like sequential pointer node traversals. Jumping too early\n"
                    "or late meant dereferencing a null/expired pointer and falling into the spike pit!\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Time: O(N) sequential traversal, O(1) insertion/deletion with reference. Pointer hygiene is paramount.";
    level.spawnPos = {60, 440};

    level.notes.push_back({230, 390, "HEAD ->", 11});
    level.notes.push_back({380, 340, "NODE->NEXT", 11});
    level.notes.push_back({530, 300, "NODE->NEXT", 11});
    level.notes.push_back({670, 350, "TAIL -> NULL", 11});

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
    level.dsaComplexity = "T(N) = 2T(N/2) + O(N)";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "Divide and Conquer splits a problem of size N into subproblems of size N/2, solves them recursively,\n"
                    "and combines the results in O(N) linear time (e.g., Merge Sort, Fast Fourier Transform).\n\n"
                    "THE TRAP MECHANIC:\n"
                    "A massive central barrier bisected the room. The direct lower path was blocked by collapsing floor\n"
                    "traps. You had to conquer the upper subproblem first to cross the divide and merge with the exit!\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Recurrence: T(N) = 2T(N/2) + O(N) yields O(N log N) by the Master Theorem. Divide large hurdles into parts.";
    level.spawnPos = {60, 440};

    level.notes.push_back({200, 310, "SUBPROBLEM 1: DIVIDE", 11});
    level.notes.push_back({480, 30, "BISECTION LINE", 11});
    level.notes.push_back({680, 230, "SUBPROBLEM 2: CONQUER", 11});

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
    level.dsaComplexity = "Time: O(V + E) • Space: O(V)";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "Breadth-First Search (BFS) explores a graph level-by-level using a FIFO Queue, discovering all nodes\n"
                    "at distance K before distance K+1, provably finding the shortest unweighted path.\n\n"
                    "THE TRAP MECHANIC:\n"
                    "The multi-tiered arena represents a layered graph guarded by timed crushers. Advancing level by\n"
                    "level to the top tier uncovers the only safe, unweighted path to the exit!\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Time: O(V + E), Space: O(V). Queue-based breadth expansion finds the shortest path without backtracking.";
    level.spawnPos = {60, 440};

    level.notes.push_back({240, 360, "TIER 1 (QUEUE)", 11});
    level.notes.push_back({480, 280, "TIER 2 (FRONTIER)", 11});
    level.notes.push_back({720, 200, "TIER 3 (SHORTEST PATH)", 11});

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
    level.dsaComplexity = "Time: O(2^N) • State Pruning";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "Backtracking systematically searches state spaces by exploring candidate branches recursively,\n"
                    "pruning invalid branches, and unwinding the stack back to prior decisions upon reaching dead-ends.\n\n"
                    "THE TRAP MECHANIC:\n"
                    "Reaching the right side triggered the recursive base case! The door fled all the way back to your\n"
                    "spawn origin, forcing you to unwind and backtrack across active saws to complete the execution!\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Worst-case O(2^N) or O(N!), but aggressive pruning makes it feasible for N-Queens and Sudoku solvers.";
    level.spawnPos = {60, 440};

    level.notes.push_back({850, 460, "BASE CASE REACHED", 11});
    level.notes.push_back({450, 340, "RECURSIVE UNWIND", 11});
    level.notes.push_back({90, 460, "RETURN TO CALLER", 11});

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
    level.dsaComplexity = "Time: O(V + E) • Cycle Detection";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "A Graph consists of vertices (states) connected by directed or undirected edges.\n"
                    "Traversing graphs requires detecting cycles (visited sets) and evaluating edge weights.\n\n"
                    "THE TRAP MECHANIC:\n"
                    "Floating ledges act as vertices with high edge costs (crushers and saws). Choosing a dead-end\n"
                    "edge or getting trapped in a cycle forces you to restart traversal from vertex 0!\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Time: O(V + E) using DFS/BFS. Track visited states to prevent infinite cyclic looping.";
    level.spawnPos = {50, 440};

    level.notes.push_back({100, 240, "VERTEX A", 11});
    level.notes.push_back({250, 310, "VERTEX B (EDGE WEIGHT 5)", 11});
    level.notes.push_back({700, 460, "VERTEX C (CYCLE RISK)", 11});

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
    level.dsaConcept = "Big-O Quadratic";
    level.dsaComplexity = "Time: O(N^2) Nested Loops";
    level.dsaHint = "WHAT HAPPENED:\n"
                    "Big-O notation quantifies asymptotic scaling. While O(N) grows linearly, nested loops produce\n"
                    "O(N^2) quadratic operations, causing catastrophic slowdowns on large inputs.\n\n"
                    "THE TRAP MECHANIC:\n"
                    "Nested hazard loops: alternating crushers nested directly above moving platforms, over bottomless\n"
                    "spikes. Every outer platform motion requires timing an inner crusher cycle!\n\n"
                    "KEY TAKEAWAY & COMPLEXITY:\n"
                    "Quadratic algorithms (Bubble Sort, Selection Sort) fail scale testing. Aim for O(N log N) or O(N).";
    level.spawnPos = {50, 440};

    level.notes.push_back({280, 460, "OUTER LOOP: for(i = 0; i < N)", 11});
    level.notes.push_back({640, 460, "INNER LOOP: for(j = 0; j < N)", 11});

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

// ============================================================
// Level 12: "MEMORY LEAK" — DSA: Heap Allocation  [NIGHTMARE]
// Concept: Every blink platform you stand on "leaks" (crumbles
// fast), 2 saws patrol the narrow corridor, collapsing floor
// at the midpoint, and a fleeing door.
// ============================================================

Level LevelManager::buildLevel12() const {
    Level level;
    level.name    = "MEMORY LEAK";
    level.subtitle = "every allocation costs you dearly";
    level.dsaConcept = "Heap Allocation";
    level.dsaComplexity = "Dynamic Heap • RAII Dealloc";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Heap memory allocated with 'new' must be explicitly freed. Every allocation you\n"
        "forget to delete accumulates as a memory leak until system capacity is exhausted.\n\n"
        "THE TRAP MECHANIC:\n"
        "Each platform you land on 'allocates' your weight, then rapidly crumbles away (memory leak).\n"
        "Two saws represent the garbage collector hunting dangling pointers. The door escapes\n"
        "to a leaked region — you must reclaim it before the heap runs out of memory!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Every heap allocation needs a matching deallocation. Use RAII, smart pointers, and memory sanitizers.";
    level.spawnPos = {50, 440};

    level.notes.push_back({340, 370, "LEAK: 0x7FFF...", 11});
    level.notes.push_back({580, 370, "UNCLAIMED HEAP", 11});
    level.notes.push_back({780, 340, "GARBAGE COLLECTOR", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 160));
    level.staticSolids.push_back(floor_seg(820, 960));

    // Spikes over the pit
    level.hazards.push_back(std::make_unique<StaticSpike>(160, 520, 660, 26.0f, true));

    // Very fast crumbling platforms — the "leaks"
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(210, 430, 72, 14, 0.65f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(340, 390, 72, 14, 0.60f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(460, 350, 72, 14, 0.55f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(580, 390, 72, 14, 0.50f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(700, 430, 72, 14, 0.45f));

    // Two saws patrolling at different heights
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{200, 360}, {780, 360}}, 20.0f, 160.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{780, 430}, {200, 430}}, 18.0f, 140.0f));

    // Collapsing floor at landing zone
    level.hazards.push_back(std::make_unique<CollapseFloor>(
        AABB{820, 480, 100, 60}, AABB{760, 300, 24, 180}, 0.12f, 0.0f));

    // Door sits at right exit
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{884, 416}}, 0.0f);

    return level;
}

// ============================================================
// Level 13: "DEADLOCK" — DSA: Synchronization  [NIGHTMARE]
// ============================================================

Level LevelManager::buildLevel13() const {
    Level level;
    level.name    = "DEADLOCK";
    level.subtitle = "two processes waiting forever";
    level.dsaConcept = "Deadlock & Mutex";
    level.dsaComplexity = "Circular Wait • Lock Ordering";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A deadlock occurs when two processes each hold a resource the other needs (circular wait),\n"
        "causing both to block indefinitely without making progress.\n\n"
        "THE TRAP MECHANIC:\n"
        "Two crushers hold the corridor in a permanent lock. The only escape is the tiny window\n"
        "when BOTH crushers happen to be raised simultaneously — like a lock briefly released!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Avoid nested locks. Enforce global lock ordering and use std::try_lock / timeout acquisition.";
    level.spawnPos = {50, 440};

    level.notes.push_back({300, 30, "MUTEX_A HELD", 11});
    level.notes.push_back({580, 30, "MUTEX_B HELD", 11});
    level.notes.push_back({440, 220, "CRITICAL SECTION", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 960));

    // Ceiling of death
    level.hazards.push_back(std::make_unique<StaticSpike>(
        0, 0, static_cast<float>(WINDOW_W), 18.0f, false));

    // Two crushers at prime positions — timed to leave almost NO gap together
    level.hazards.push_back(std::make_unique<Crusher>(300, 50, 0, 440, 44, 2.6f, 0.0f));
    level.hazards.push_back(std::make_unique<Crusher>(580, 50, 0, 440, 44, 2.6f, 0.52f));

    // A third faster crusher near the end
    level.hazards.push_back(std::make_unique<Crusher>(760, 50, 0, 440, 40, 3.2f, 0.25f));

    // Moving platforms — opposite directions — mutual interference
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        160, 380, 80, 14, 240, 380, 90.0f, 0.0f, 0.2f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        480, 340, 80, 14, 380, 340, 90.0f, 0.5f, 0.2f));

    // Fake door bait
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(140, 416, "safe!"));
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(820, 416, "this way"));

    // Real door elevated on a tiny ledge
    level.staticSolids.push_back(AABB{440, 240, 80, 14});
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{456, 176}}, 90.0f);

    return level;
}

// ============================================================
// Level 14: "STACK OVERFLOW" — DSA: Call Stack  [NIGHTMARE]
// ============================================================

Level LevelManager::buildLevel14() const {
    Level level;
    level.name    = "STACK OVERFLOW";
    level.subtitle = "the call stack grew too deep";
    level.dsaConcept = "Call Stack Depth";
    level.dsaComplexity = "Depth Limit • Frame Unwinding";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A stack overflow occurs when recursive call frames exceed the thread's maximum call stack memory.\n"
        "Each call pushes return addresses and locals; too many frames exhaust the stack region.\n\n"
        "THE TRAP MECHANIC:\n"
        "You had to climb UP through a tower of blinking stack frames until reaching maximum depth.\n"
        "Then the stack violently unwound — platforms vanished in reverse, forcing an evasive return trip!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Deep recursion causes stack overflow. Use tail-call optimization, memoization, or convert to iteration.";
    level.spawnPos = {60, 440};

    level.notes.push_back({280, 140, "MAX RECURSION DEPTH", 11});
    level.notes.push_back({700, 420, "STACK UNWIND ->", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 200));
    level.staticSolids.push_back(floor_seg(800, 960));

    // Spike pit below the blinking platforms
    level.hazards.push_back(std::make_unique<StaticSpike>(200, 520, 600, 24.0f, true));

    // Tower of blinking platforms (going up) — tight timing
    level.platforms.push_back(std::make_unique<BlinkPlatform>(260, 430, 78, 14, 1.8f, 0.55f, 0.00f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(400, 370, 78, 14, 1.8f, 0.55f, 0.20f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(270, 300, 78, 14, 1.8f, 0.55f, 0.40f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(430, 230, 78, 14, 1.8f, 0.55f, 0.60f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(280, 160, 78, 14, 1.8f, 0.55f, 0.80f));

    // A static ledge at the top
    level.staticSolids.push_back(AABB{440, 130, 100, 14});

    // Crusher at the top to punish hesitation
    level.hazards.push_back(std::make_unique<Crusher>(520, 20, 0, 130, 38, 3.0f, 0.0f));

    // Moving saw sweeping the return path
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{700, 440}, {210, 440}}, 20.0f, 150.0f));

    // Pop spikes that activate on the right side
    level.hazards.push_back(std::make_unique<PopSpike>(
        830, 480, 60, AABB{800, 320, 26, 160}, 28.0f, 0.04f, true));
    level.hazards.push_back(std::make_unique<PopSpike>(
        680, 480, 60, AABB{650, 320, 26, 160}, 28.0f, 0.12f, true));

    // Real door at top of stack
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{470, 66}}, 0.0f);
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(876, 416, "exit"));

    return level;
}

// ============================================================
// Level 15: "SEGFAULT" — DSA: Pointer Arithmetic  [NIGHTMARE]
// ============================================================

Level LevelManager::buildLevel15() const {
    Level level;
    level.name    = "SEGFAULT";
    level.subtitle = "invalid memory access. game over.";
    level.dsaConcept = "Pointer Arithmetic";
    level.dsaComplexity = "Address Bounds • SigSegv";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A segmentation fault occurs when a program attempts to read or write memory outside its\n"
        "allocated address space — null pointer dereferences, buffer overflows, or use-after-free.\n\n"
        "THE TRAP MECHANIC:\n"
        "Every platform was an invalid memory address that immediately collapsed under you.\n"
        "Crushers represent kernel signals terminating invalid access. The only valid address\n"
        "is the exit door, perched high above a gauntlet of dangling pointer saws!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Always initialize pointers, verify nullability, and obey buffer bounds. Use AddressSanitizer.";
    level.spawnPos = {50, 440};

    level.notes.push_back({295, 360, "NULL_PTR", 11});
    level.notes.push_back({535, 360, "WILD_PTR", 11});
    level.notes.push_back({870, 150, "VALID_ADDR", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 130));
    level.staticSolids.push_back(floor_seg(850, 960));

    // Massive spike pit
    level.hazards.push_back(std::make_unique<StaticSpike>(130, 520, 720, 26.0f, true));
    // Ceiling spikes — almost full width
    level.hazards.push_back(std::make_unique<StaticSpike>(
        80, 0, static_cast<float>(WINDOW_W) - 80, 18.0f, false));

    // Flash-crumble stepping stones — 0.60s = playable reaction window
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(175, 430, 60, 12, 0.60f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(295, 380, 60, 12, 0.60f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(415, 330, 60, 12, 0.60f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(535, 380, 60, 12, 0.60f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(660, 430, 60, 12, 0.60f));

    // A moving platform for the final climb
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        820, 350, 56, 12, 820, 200, 120.0f, 0.0f, 0.2f));

    // Three crushers — staggered
    level.hazards.push_back(std::make_unique<Crusher>(240, 40, 0, 430, 42, 2.8f, 0.00f));
    level.hazards.push_back(std::make_unique<Crusher>(460, 40, 0, 430, 42, 2.8f, 0.35f));
    level.hazards.push_back(std::make_unique<Crusher>(680, 40, 0, 430, 42, 2.8f, 0.68f));

    // Roaming saws — repositioned safely away from the elevator moving platform
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{200, 400}, {650, 400}}, 20.0f, 170.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{650, 330}, {200, 330}}, 18.0f, 150.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{760, 80}, {760, 420}}, 16.0f, 130.0f));

    // Fake door grid
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(100, 416, "exit"));
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(870, 416, "safe"));

    // Real door — up high, reachable by riding the moving platform
    level.staticSolids.push_back(AABB{870, 170, 80, 14});
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{884, 106}}, 0.0f);

    return level;
}

// ============================================================
// Level 16: "HASH COLLISION" — DSA: Hash Maps & Collision
// ============================================================

Level LevelManager::buildLevel16() const {
    Level level;
    level.name = "HASH COLLISION";
    level.subtitle = "keys mapping to the same bucket";
    level.dsaConcept = "Hash Maps & Collision";
    level.dsaComplexity = "Avg O(1) • Linear Probing O(N)";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A Hash collision occurs when two distinct keys produce identical hash codes.\n"
        "Open addressing (linear/quadratic probing) or separate chaining must resolve it.\n\n"
        "THE TRAP MECHANIC:\n"
        "Stepping toward a bucket slot triggered collision probing: the floor shifted, and\n"
        "the door was rehashed to another address! Two fake doors represented collided buckets.\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Hash lookups are average O(1) but degrade to O(N) under heavy clustering. Keep load factor < 0.7.";
    level.spawnPos = {60, 440};

    level.notes.push_back({100, 460, "BUCKET[0]", 11});
    level.notes.push_back({310, 460, "COLLISION[1]", 11});
    level.notes.push_back({530, 460, "PROBE -> [2]", 11});
    level.notes.push_back({750, 460, "OVERFLOW[3]", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 160));
    level.staticSolids.push_back(floor_seg(240, 380));
    level.staticSolids.push_back(floor_seg(460, 600));
    level.staticSolids.push_back(floor_seg(680, 820));
    level.staticSolids.push_back(floor_seg(880, 960));

    // Spike pit in the bucket gaps
    level.hazards.push_back(std::make_unique<StaticSpike>(160, 520, 80, 24.0f, true));
    level.hazards.push_back(std::make_unique<StaticSpike>(380, 520, 80, 24.0f, true));
    level.hazards.push_back(std::make_unique<StaticSpike>(600, 520, 80, 24.0f, true));
    level.hazards.push_back(std::make_unique<StaticSpike>(820, 520, 60, 24.0f, true));

    // Collapsing floor in the middle of bucket 3
    level.hazards.push_back(std::make_unique<CollapseFloor>(
        AABB{460, 480, 140, 60}, AABB{420, 320, 30, 160}, 0.16f, 0.0f));

    // Pop spike on bucket 4
    level.hazards.push_back(std::make_unique<PopSpike>(
        740, 480, 60, AABB{710, 320, 30, 160}, 26.0f, 0.08f, true));

    // Roaming saw sweeping between buckets
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{200, 390}, {840, 390}}, 18.0f, 150.0f));

    // Fake doors in collided buckets
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(310, 416, "HASH: 404"));
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(750, 416, "HASH: 500"));

    // Real door probes when approached: start at 900 -> flees to 70 -> resolves to 510
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{900, 416}, {70, 416}, {510, 416}}, 85.0f);

    return level;
}

// ============================================================
// Level 17: "SLIDING WINDOW" — DSA: Sliding Window
// ============================================================

Level LevelManager::buildLevel17() const {
    Level level;
    level.name = "SLIDING WINDOW";
    level.subtitle = "stay inside the dynamic sub-array";
    level.dsaConcept = "Sliding Window";
    level.dsaComplexity = "Time: O(N) • Subarray [L, R]";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "The Sliding Window converts O(N^2) subarray problems into O(N) by expanding and\n"
        "contracting window boundaries [L, R] rather than recomputing from scratch.\n\n"
        "THE TRAP MECHANIC:\n"
        "Two lethal saws framed the left and right window borders [L, R] cruising across the room.\n"
        "Straying outside the moving interval into the red zones meant instant termination!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Window bounds guarantee linear O(N) time with O(1) space. Maintain invariant [L, R] inside bounds.";
    level.spawnPos = {50, 440};

    level.notes.push_back({160, 410, "WINDOW [L]", 11});
    level.notes.push_back({480, 410, "SUBARRAY [L..R]", 11});
    level.notes.push_back({800, 410, "WINDOW [R]", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 960));

    // Ceiling spikes across the whole room
    level.hazards.push_back(std::make_unique<StaticSpike>(0, 0, static_cast<float>(WINDOW_W), 18.0f, false));

    // Two saws moving in sync defining the window boundaries [L, R]
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{60, 430}, {760, 430}}, 20.0f, 130.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{260, 430}, {940, 430}}, 20.0f, 130.0f));

    // Falling blocks punishing rushing ahead of the window
    level.hazards.push_back(std::make_unique<FallingBlock>(
        AABB{440, 30, 60, 30}, AABB{400, 180, 120, 300}));
    level.hazards.push_back(std::make_unique<FallingBlock>(
        AABB{700, 30, 60, 30}, AABB{660, 180, 120, 300}));

    // Real door at the far right
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{900, 416}}, 60.0f);

    return level;
}

// ============================================================
// Level 18: "PRIORITY QUEUE" — DSA: Priority Queue (Heap)
// ============================================================

Level LevelManager::buildLevel18() const {
    Level level;
    level.name = "PRIORITY QUEUE";
    level.subtitle = "highest priority triggers first";
    level.dsaConcept = "Priority Queue (Heap)";
    level.dsaComplexity = "O(log N) Push/Pop • Binary Heap";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A Priority Queue pops elements with highest priority first (Max-Heap).\n\n"
        "THE TRAP MECHANIC:\n"
        "The fastest high-priority saw swept the attractive low corridor, while a rapid crusher\n"
        "pounded the greedily chosen middle platform! Taking the patient path avoided the heap.\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Heap operations run in O(log N) time with O(1) peek. Greedy priority can trap without global evaluation.";
    level.spawnPos = {50, 440};

    level.notes.push_back({220, 370, "PRIORITY: 3 (LOW)", 11});
    level.notes.push_back({420, 320, "PRIORITY: 2 (MID)", 11});
    level.notes.push_back({620, 280, "PRIORITY: 1 (MAX)", 11});
    level.notes.push_back({750, 156, "EXTRACT_MAX()", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 150));
    level.staticSolids.push_back(floor_seg(830, 960));

    // Spike pit
    level.hazards.push_back(std::make_unique<StaticSpike>(150, 520, 680, 26.0f, true));

    // Stepping stones
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(220, 390, 72, 14, 0.22f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        360, 340, 72, 14, 480, 340, 100.0f, 0.0f, 0.15f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(580, 300, 72, 14, 1.8f, 0.55f, 0.0f));
    level.staticSolids.push_back(AABB{720, 240, 80, 14});

    // High priority saw (speed 210) sweeping the lower level
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{180, 440}, {820, 440}}, 20.0f, 210.0f));

    // Mid priority saw (speed 130) sweeping the middle level
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{780, 260}, {260, 260}}, 18.0f, 130.0f));

    // Crusher at middle
    level.hazards.push_back(std::make_unique<Crusher>(420, 40, 0, 340, 40, 2.2f, 0.2f));

    // Door high up
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{750, 176}}, 70.0f);

    return level;
}

// ============================================================
// Level 19: "TRIE SEARCH" — DSA: Prefix Tree (Trie)
// ============================================================

Level LevelManager::buildLevel19() const {
    Level level;
    level.name = "TRIE SEARCH";
    level.subtitle = "prefix mismatch prunes the subtree";
    level.dsaConcept = "Prefix Tree (Trie)";
    level.dsaComplexity = "Time: O(L) Search • Subtree Pruning";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A Trie stores strings character by character. If a prefix search fails at any node,\n"
        "the entire subtree is pruned and discarded!\n\n"
        "THE TRAP MECHANIC:\n"
        "The level branched like characters in a word: upper branch (valid prefix) stayed solid,\n"
        "while lower branch (invalid prefix) pruned all following platforms into the void!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Trie lookups scale with key length O(L), independent of dictionary size N. Avoid dead subtrees.";
    level.spawnPos = {50, 440};

    level.notes.push_back({190, 320, "PREFIX: 'P'", 11});
    level.notes.push_back({310, 230, "PREFIX: 'PA'", 11});
    level.notes.push_back({450, 210, "PREFIX: 'PAT'", 11});
    level.notes.push_back({590, 170, "PREFIX: 'PATH'", 11});
    level.notes.push_back({350, 400, "PRUNED SUBTREE", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 140));
    level.staticSolids.push_back(floor_seg(820, 960));

    // Massive spike pit
    level.hazards.push_back(std::make_unique<StaticSpike>(140, 520, 680, 26.0f, true));

    // Lower branch (Pruned subtree - instant crumble)
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(220, 420, 68, 14, 0.15f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(350, 420, 68, 14, 0.12f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(480, 420, 68, 14, 0.10f));
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(590, 356, "NULL"));

    // Upper branch (Valid Trie Prefix)
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        190, 340, 70, 14, 190, 270, 80.0f, 0.0f, 0.2f));
    level.staticSolids.push_back(AABB{310, 250, 70, 14});
    level.platforms.push_back(std::make_unique<BlinkPlatform>(450, 230, 70, 14, 1.8f, 0.6f, 0.0f));
    level.staticSolids.push_back(AABB{590, 190, 70, 14});
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        710, 220, 70, 14, 790, 220, 90.0f, 0.4f, 0.15f));

    // Patrolling saw along upper branch
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{280, 170}, {680, 170}}, 18.0f, 140.0f));

    // Pop spike on the landing zone
    level.hazards.push_back(std::make_unique<PopSpike>(
        850, 480, 60, AABB{820, 320, 30, 160}, 24.0f, 0.08f, true));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{894, 416}}, 75.0f);

    return level;
}

// ============================================================
// Level 20: "MERGE SORT" — DSA: Merge Sort
// ============================================================

Level LevelManager::buildLevel20() const {
    Level level;
    level.name = "MERGE SORT";
    level.subtitle = "split, sort, and merge in lockstep";
    level.dsaConcept = "Merge Sort";
    level.dsaComplexity = "Time: O(N log N) • Space: O(N)";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Merge Sort splits arrays into halves and merges sorted sub-arrays in O(N log N) time.\n\n"
        "THE TRAP MECHANIC:\n"
        "Two platform subarrays moved in opposite directions. Only during the brief midpoint\n"
        "merge alignment could you jump across, guarded by staggered crushers!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Merge Sort guarantees stable O(N log N) performance in all cases at the expense of O(N) auxiliary space.";
    level.spawnPos = {50, 380};

    level.notes.push_back({270, 360, "LEFT_HALF [0..N/2]", 11});
    level.notes.push_back({470, 300, "MERGE JUNCTION", 11});
    level.notes.push_back({610, 360, "RIGHT_HALF [N/2..N]", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 120, 420));
    level.staticSolids.push_back(floor_seg(840, 960, 420));

    // Spike pit floor
    level.hazards.push_back(std::make_unique<StaticSpike>(0, 520, static_cast<float>(WINDOW_W), 26.0f, true));

    // Left subarray moving platform
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        160, 380, 90, 14, 380, 380, 110.0f, 0.0f, 0.15f));

    // Right subarray moving platform
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        720, 380, 90, 14, 500, 380, 110.0f, 0.0f, 0.15f));

    // Midpoint merge junction
    level.platforms.push_back(std::make_unique<BlinkPlatform>(430, 320, 80, 14, 1.6f, 0.55f, 0.0f));

    // Alternating crushers
    level.hazards.push_back(std::make_unique<Crusher>(270, 44, 0, 380, 42, 2.2f, 0.0f));
    level.hazards.push_back(std::make_unique<Crusher>(630, 44, 0, 380, 42, 2.2f, 0.5f));

    // Saw overhead
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{180, 260}, {760, 260}}, 20.0f, 150.0f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 356}}, 80.0f);

    return level;
}

// ============================================================
// Level 21: "QUICK SORT" — DSA: Quicksort Partition
// ============================================================

Level LevelManager::buildLevel21() const {
    Level level;
    level.name = "QUICK SORT";
    level.subtitle = "partitioning around the pivot";
    level.dsaConcept = "Quicksort Partition";
    level.dsaComplexity = "Avg O(N log N) • Worst O(N^2)";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Quicksort picks a pivot and partitions elements into < pivot and > pivot sub-arrays.\n\n"
        "THE TRAP MECHANIC:\n"
        "Stepping onto the central pivot platform partitioned the room, sending the exit door\n"
        "flying across partition boundaries while a saw swept both sides!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Average time is O(N log N) with O(log N) stack, but bad pivot choices degrade to O(N^2). Use median-of-three.";
    level.spawnPos = {50, 440};

    level.notes.push_back({270, 380, "[ < PIVOT ]", 11});
    level.notes.push_back({480, 340, "[ PIVOT ]", 11});
    level.notes.push_back({610, 380, "[ > PIVOT ]", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 200));
    level.staticSolids.push_back(floor_seg(760, 960));

    // Spike pit
    level.hazards.push_back(std::make_unique<StaticSpike>(200, 520, 560, 26.0f, true));

    // Center pivot platform
    level.staticSolids.push_back(AABB{440, 360, 80, 16});

    // Left stepping stone (< pivot)
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(270, 400, 70, 14, 0.20f));

    // Right stepping stone (> pivot)
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(610, 400, 70, 14, 0.20f));

    // Saw sweeping across partition line
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{120, 320}, {840, 320}}, 20.0f, 180.0f));

    // Crusher on right side
    level.hazards.push_back(std::make_unique<Crusher>(660, 40, 0, 480, 40, 2.4f, 0.0f));

    // Fake door bait
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(850, 416, "PIVOT"));

    // Real door partitions: pivot -> right -> left
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{465, 296}, {880, 416}, {60, 416}}, 80.0f);

    return level;
}

// ============================================================
// Level 22: "DIJKSTRA'S PATH" — DSA: Dijkstra Shortest Path
// ============================================================

Level LevelManager::buildLevel22() const {
    Level level;
    level.name = "DIJKSTRA'S PATH";
    level.subtitle = "the apparent shortcut has weight 999";
    level.dsaConcept = "Dijkstra Shortest Path";
    level.dsaComplexity = "Time: O((V + E) log V) Min-Cost";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Dijkstra's Algorithm finds the shortest path using edge weights, not Euclidean distance!\n\n"
        "THE TRAP MECHANIC:\n"
        "The ground hallway seemed like an effortless sprint (greedy visual bias), but carried\n"
        "deadly weight 999 traps. The roundabout elevated route was the true min-cost path!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Runs in O((V + E) log V) with a min-heap. Visual shortcuts with high costs are greedy traps.";
    level.spawnPos = {50, 440};

    level.notes.push_back({450, 460, "WEIGHT: 999 (LETHAL)", 11});
    level.notes.push_back({490, 210, "WEIGHT: 1 (MIN-COST)", 11});
    level.notes.push_back({880, 76, "OPTIMAL DEST", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 960));

    // Trap-heavy ground hallway (Cost: 999)
    level.hazards.push_back(std::make_unique<Crusher>(300, 46, 0, 480, 44, 1.8f, 0.0f));
    level.hazards.push_back(std::make_unique<Crusher>(540, 46, 0, 480, 44, 1.8f, 0.4f));
    level.hazards.push_back(std::make_unique<PopSpike>(
        380, 480, 80, AABB{350, 320, 40, 160}, 28.0f, 0.05f, true));
    level.hazards.push_back(std::make_unique<PopSpike>(
        700, 480, 80, AABB{670, 320, 40, 160}, 28.0f, 0.05f, true));

    // Elevated min-cost path
    level.staticSolids.push_back(AABB{130, 360, 70, 14});
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        250, 290, 70, 14, 400, 290, 90.0f, 0.0f, 0.2f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(490, 230, 70, 14, 1.8f, 0.6f, 0.0f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        620, 190, 70, 14, 760, 190, 90.0f, 0.3f, 0.2f));
    level.staticSolids.push_back(AABB{840, 160, 100, 14});

    // Fake door at end of death hallway
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(880, 416, "COST: 1"));

    // Real door at top of high path
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{880, 96}}, 70.0f);

    return level;
}

// ============================================================
// Level 23: "CIRCULAR BUFFER" — DSA: Circular Buffer (Ring)
// ============================================================

Level LevelManager::buildLevel23() const {
    Level level;
    level.name = "CIRCULAR BUFFER";
    level.subtitle = "head wraps around to overwrite tail";
    level.dsaConcept = "Circular Buffer (Ring)";
    level.dsaComplexity = "Time: O(1) • Modulo Wrap (i % N)";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A Circular Buffer uses fixed storage where head and tail pointers wrap modulo size.\n\n"
        "THE TRAP MECHANIC:\n"
        "Platforms formed a revolving carousel orbiting a hazard hub. Hesitating caused the cyclic\n"
        "saw and wrap-around pop spikes to overwrite your current landing spot!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Ring buffers provide strict O(1) push/pop with zero dynamic allocations. Check full/empty conditions.";
    level.spawnPos = {50, 440};

    level.notes.push_back({260, 380, "HEAD -> [i % N]", 11});
    level.notes.push_back({620, 360, "<- TAIL [j % N]", 11});
    level.notes.push_back({440, 230, "MODULO WRAP", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 120));
    level.staticSolids.push_back(floor_seg(840, 960));

    // Spike pit floor and ceiling
    level.hazards.push_back(std::make_unique<StaticSpike>(120, 520, 720, 26.0f, true));
    level.hazards.push_back(std::make_unique<StaticSpike>(120, 0, 720, 18.0f, false));

    // Ring carousel of moving platforms
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        180, 400, 68, 14, 340, 400, 100.0f, 0.0f, 0.1f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        360, 300, 68, 14, 520, 300, 100.0f, 0.25f, 0.1f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        540, 380, 68, 14, 700, 380, 100.0f, 0.5f, 0.1f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        420, 200, 68, 14, 600, 200, 100.0f, 0.75f, 0.1f));

    // Central circular saw
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{260, 350}, {620, 350}, {620, 250}, {260, 250}}, 20.0f, 150.0f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 416}}, 80.0f);

    return level;
}

// ============================================================
// Level 24: "CYCLE DETECTION" — DSA: Floyd Cycle Detection [HELLFIRE]
// ============================================================

Level LevelManager::buildLevel24() const {
    Level level;
    level.name = "CYCLE DETECTION";
    level.subtitle = "the hare laps the tortoise";
    level.dsaConcept = "Floyd Cycle Detection";
    level.dsaComplexity = "Time: O(N) • Space: O(1) Pointers";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Floyd's Tortoise & Hare algorithm detects cycles using two pointers moving at speeds 1 & 2.\n"
        "They are guaranteed to meet inside any loop of length C.\n\n"
        "THE TRAP MECHANIC:\n"
        "Two saws orbited a loop: Tortoise (speed 110) and Hare (speed 220). Running in circles\n"
        "led straight to their intersection point! Breaking out of the cycle was mandatory.\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Floyd's algorithm runs in O(N) time with O(1) auxiliary space. Break cycles before infinite recursion.";
    level.spawnPos = {50, 440};

    level.notes.push_back({270, 400, "TORTOISE (1x SPEED)", 11});
    level.notes.push_back({600, 400, "HARE (2x SPEED)", 11});
    level.notes.push_back({760, 180, "CYCLE EXIT ->", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 130));
    level.staticSolids.push_back(floor_seg(850, 960));

    level.hazards.push_back(std::make_unique<StaticSpike>(130, 520, 720, 26.0f, true));

    // Stepping stones forming the cycle track
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(200, 420, 65, 14, 0.20f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(350, 420, 65, 14, 0.20f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(500, 420, 65, 14, 0.20f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(650, 420, 65, 14, 0.20f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(650, 280, 65, 14, 0.20f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(500, 280, 65, 14, 0.20f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(350, 280, 65, 14, 0.20f));

    // Tortoise (speed 110) & Hare (speed 220)
    std::vector<Vec2> loop = {{180, 420}, {720, 420}, {720, 260}, {180, 260}};
    level.hazards.push_back(std::make_unique<Saw>(loop, 18.0f, 110.0f));
    level.hazards.push_back(std::make_unique<Saw>(loop, 20.0f, 220.0f));

    // Escape branch above cycle
    level.platforms.push_back(std::make_unique<BlinkPlatform>(760, 200, 70, 14, 1.8f, 0.55f, 0.0f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 416}}, 75.0f);

    return level;
}

// ============================================================
// Level 25: "BIT MANIPULATION" — DSA: Bitwise XOR & Masks [HELLFIRE]
// ============================================================

Level LevelManager::buildLevel25() const {
    Level level;
    level.name = "BIT MANIPULATION";
    level.subtitle = "even bits on, odd bits off";
    level.dsaConcept = "Bitwise XOR & Masks";
    level.dsaComplexity = "Time: O(1) Bitwise Masks";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Bitwise operations (AND, OR, XOR) manipulate binary digits at clock speed.\n"
        "XOR with 1 toggles bit states between 0 and 1.\n\n"
        "THE TRAP MECHANIC:\n"
        "Platforms acted as binary bit registers: Even bits were ON during Phase 0, Odd bits during\n"
        "Phase 1. One mistimed jump stepped directly into an active bit flip!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Bit operations are pure O(1) hardware primitives. Masking enables ultra-compact state compression.";
    level.spawnPos = {50, 440};

    level.notes.push_back({200, 370, "BIT 0 (1)", 11});
    level.notes.push_back({340, 330, "BIT 1 (XOR 1)", 11});
    level.notes.push_back({480, 290, "BIT 2 (1)", 11});
    level.notes.push_back({620, 250, "BIT 3 (XOR 1)", 11});
    level.notes.push_back({740, 210, "MASK (0x0F)", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 140));
    level.staticSolids.push_back(floor_seg(820, 960));

    level.hazards.push_back(std::make_unique<StaticSpike>(140, 520, 680, 26.0f, true));
    level.hazards.push_back(std::make_unique<StaticSpike>(0, 0, static_cast<float>(WINDOW_W), 18.0f, false));

    // Bit 0, Bit 2 (Phase 0.0) vs Bit 1, Bit 3 (Phase 0.5)
    level.platforms.push_back(std::make_unique<BlinkPlatform>(200, 390, 68, 14, 1.5f, 0.5f, 0.0f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(340, 350, 68, 14, 1.5f, 0.5f, 0.5f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(480, 310, 68, 14, 1.5f, 0.5f, 0.0f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(620, 270, 68, 14, 1.5f, 0.5f, 0.5f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(740, 230, 68, 14, 1.5f, 0.5f, 0.0f));

    // Crusher aligned with bit transitions
    level.hazards.push_back(std::make_unique<Crusher>(410, 40, 0, 310, 40, 2.0f, 0.25f));

    // Saw patrolling above
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{180, 220}, {760, 220}}, 18.0f, 160.0f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{884, 416}, {884, 240}}, 80.0f);

    return level;
}

// ============================================================
// Level 26: "UNION-FIND" — DSA: Disjoint Set (DSU) [HELLFIRE]
// ============================================================

Level LevelManager::buildLevel26() const {
    Level level;
    level.name = "UNION-FIND";
    level.subtitle = "uniting connected components";
    level.dsaConcept = "Disjoint Set (DSU)";
    level.dsaComplexity = "Time: O(alpha(N)) Inverse Ackermann";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Disjoint Set Union (DSU) maintains partitions of elements into disjoint subsets,\n"
        "supporting near-constant time Find (with path compression) and Union operations.\n\n"
        "THE TRAP MECHANIC:\n"
        "Platforms belonged to disconnected components. Touching representative nodes collapsed\n"
        "dependent ledges (path compression), requiring swift leaps across united components!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Path compression and union by rank achieve amortized O(alpha(N)) practically O(1) time.";
    level.spawnPos = {50, 440};

    level.notes.push_back({245, 390, "ROOT(A)", 11});
    level.notes.push_back({510, 310, "UNION(A, B)", 11});
    level.notes.push_back({715, 240, "PATH COMPRESSION", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 140));
    level.staticSolids.push_back(floor_seg(820, 960));

    level.hazards.push_back(std::make_unique<StaticSpike>(140, 520, 680, 26.0f, true));

    // Component A
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(200, 410, 64, 14, 0.16f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        290, 360, 64, 14, 380, 360, 90.0f, 0.0f, 0.2f));

    // Component B
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(460, 330, 64, 14, 0.14f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(560, 300, 64, 14, 1.8f, 0.55f, 0.2f));

    // Component C
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        670, 260, 64, 14, 760, 260, 90.0f, 0.5f, 0.2f));

    // Two falling blocks connecting the components
    level.hazards.push_back(std::make_unique<FallingBlock>(
        AABB{380, 40, 50, 30}, AABB{350, 200, 100, 260}));
    level.hazards.push_back(std::make_unique<FallingBlock>(
        AABB{620, 40, 50, 30}, AABB{590, 200, 100, 260}));

    // Crusher
    level.hazards.push_back(std::make_unique<Crusher>(510, 40, 0, 330, 40, 2.4f, 0.3f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 416}}, 75.0f);

    return level;
}

// ============================================================
// Level 27: "MEMOIZATION" — DSA: Dynamic Programming [HELLFIRE]
// ============================================================

Level LevelManager::buildLevel27() const {
    Level level;
    level.name = "MEMOIZATION";
    level.subtitle = "don't recompute solved subproblems";
    level.dsaConcept = "Dynamic Programming";
    level.dsaComplexity = "Time: O(N) Memoized • Table Lookup";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Dynamic Programming solves complex problems by breaking them into overlapping\n"
        "subproblems and memoizing results in a cache table to avoid redundant exponential work.\n\n"
        "THE TRAP MECHANIC:\n"
        "The ground route recomputed everything through a punishing gauntlet of 3 crushers.\n"
        "The memoized elevated route stored a steady table of platforms to bypass the recursion!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Memoization trades O(N) space to reduce exponential O(2^N) calls down to linear O(N) execution.";
    level.spawnPos = {50, 440};

    level.notes.push_back({460, 460, "RECOMPUTATION O(2^N)", 11});
    level.notes.push_back({305, 250, "memo[i - 2]", 11});
    level.notes.push_back({505, 200, "memo[i - 1]", 11});
    level.notes.push_back({705, 170, "memo[i] = OPTIMAL", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 960));

    // Exponential ground gauntlet (3 crushers, fast pop spikes)
    level.hazards.push_back(std::make_unique<Crusher>(260, 44, 0, 480, 42, 1.8f, 0.0f));
    level.hazards.push_back(std::make_unique<Crusher>(460, 44, 0, 480, 42, 1.8f, 0.33f));
    level.hazards.push_back(std::make_unique<Crusher>(660, 44, 0, 480, 42, 1.8f, 0.66f));

    level.hazards.push_back(std::make_unique<PopSpike>(
        360, 480, 60, AABB{330, 320, 30, 160}, 26.0f, 0.05f, true));
    level.hazards.push_back(std::make_unique<PopSpike>(
        560, 480, 60, AABB{530, 320, 30, 160}, 26.0f, 0.05f, true));

    // Memoized cache table (high route)
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(140, 360, 68, 14, 0.20f));
    level.staticSolids.push_back(AABB{270, 270, 70, 14});
    level.staticSolids.push_back(AABB{470, 220, 70, 14});
    level.staticSolids.push_back(AABB{670, 190, 70, 14});
    level.staticSolids.push_back(AABB{840, 160, 100, 14});

    // Guard saw across memo table
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{240, 140}, {750, 140}}, 18.0f, 150.0f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 96}}, 70.0f);

    return level;
}

// ============================================================
// Level 28: "TOPOLOGICAL SORT" — DSA: DAG Topological Sort [HELLFIRE]
// ============================================================

Level LevelManager::buildLevel28() const {
    Level level;
    level.name = "TOPOLOGICAL SORT";
    level.subtitle = "resolve dependencies in valid order";
    level.dsaConcept = "DAG Topological Sort";
    level.dsaComplexity = "Time: O(V + E) • In-Degree Zero";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A Topological Sort produces a linear ordering of vertices in a Directed Acyclic Graph (DAG)\n"
        "such that for every directed edge u -> v, u appears before v (in-degree = 0 first).\n\n"
        "THE TRAP MECHANIC:\n"
        "Platforms required visiting prerequisites in topological dependency order.\n"
        "Jumping ahead out of order triggered ceiling falling blocks that severed the path!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Kahn's algorithm runs in O(V + E). Any directed cycle makes topological sorting impossible.";
    level.spawnPos = {50, 440};

    level.notes.push_back({215, 360, "TASK A (IN-DEG 0)", 11});
    level.notes.push_back({335, 300, "RESOLVE DEP A->B", 11});
    level.notes.push_back({505, 240, "TASK B (IN-DEG 0)", 11});
    level.notes.push_back({625, 200, "RESOLVE DEP B->C", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 130));
    level.staticSolids.push_back(floor_seg(820, 960));

    level.hazards.push_back(std::make_unique<StaticSpike>(130, 520, 690, 26.0f, true));

    // Node 0 -> Node 1 -> Node 2 -> Node 3
    level.staticSolids.push_back(AABB{180, 380, 70, 14});
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        290, 320, 70, 14, 380, 320, 90.0f, 0.0f, 0.2f));
    level.staticSolids.push_back(AABB{470, 260, 70, 14});
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        580, 220, 70, 14, 690, 220, 90.0f, 0.4f, 0.2f));

    // Punitive falling blocks for jumping out of dependency order
    level.hazards.push_back(std::make_unique<FallingBlock>(
        AABB{330, 30, 50, 30}, AABB{300, 180, 90, 260}));
    level.hazards.push_back(std::make_unique<FallingBlock>(
        AABB{620, 30, 50, 30}, AABB{590, 180, 90, 260}));

    // Saw
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{160, 180}, {750, 180}}, 18.0f, 150.0f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{880, 416}}, 75.0f);

    return level;
}

// ============================================================
// Level 29: "SEGMENT TREE" — DSA: Segment Tree Queries [HELLFIRE]
// ============================================================

Level LevelManager::buildLevel29() const {
    Level level;
    level.name = "SEGMENT TREE";
    level.subtitle = "range queries and interval updates";
    level.dsaConcept = "Segment Tree Queries";
    level.dsaComplexity = "Query: O(log N) • Range Update";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A Segment Tree performs range queries and range updates in logarithmic O(log N) time\n"
        "by storing interval values hierarchically.\n\n"
        "THE TRAP MECHANIC:\n"
        "Stepping into interval [300, 600] triggered a range update that activated pop spikes and\n"
        "crushers across the entire span! You had to query quiet intervals to leap through.\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Range queries & lazy updates execute in O(log N) time over 4N tree space.";
    level.spawnPos = {50, 440};

    level.notes.push_back({260, 380, "INTERVAL [0..300]", 11});
    level.notes.push_back({500, 290, "INTERVAL [300..600] (LAZY)", 11});
    level.notes.push_back({715, 230, "INTERVAL [600..900]", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 150));
    level.staticSolids.push_back(floor_seg(820, 960));

    level.hazards.push_back(std::make_unique<StaticSpike>(150, 520, 670, 26.0f, true));

    // Intervals [0..300], [300..600], [600..900]
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(200, 400, 64, 14, 0.16f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(320, 350, 64, 14, 1.8f, 0.55f, 0.0f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(440, 310, 64, 14, 0.14f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(560, 270, 64, 14, 1.8f, 0.55f, 0.3f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        670, 250, 64, 14, 760, 250, 90.0f, 0.5f, 0.2f));

    // Range update crushers
    level.hazards.push_back(std::make_unique<Crusher>(380, 44, 0, 350, 40, 2.2f, 0.0f));
    level.hazards.push_back(std::make_unique<Crusher>(500, 44, 0, 310, 40, 2.2f, 0.4f));

    // Saw traversing the tree nodes
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{180, 210}, {780, 210}}, 18.0f, 160.0f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 416}}, 75.0f);

    return level;
}

// ============================================================
// Level 30: "A* SEARCH" — DSA: A* Heuristic Search [EXTREME]
// ============================================================

Level LevelManager::buildLevel30() const {
    Level level;
    level.name = "A* SEARCH";
    level.subtitle = "optimal heuristic pathfinding";
    level.dsaConcept = "A* Heuristic Search";
    level.dsaComplexity = "Space/Time: O(b^d) Heuristic f(n)";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A* Search evaluates paths using f(n) = g(n) + h(n), combining exact cost g(n) with\n"
        "an admissible heuristic estimate h(n) to find the provably shortest trajectory.\n\n"
        "THE TRAP MECHANIC:\n"
        "Dual diagonal saws calculated intersecting vectors across your jump parabola.\n"
        "Every footstep required mathematically optimal heuristic precision to survive!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "When h(n) is admissible and consistent, A* is optimally efficient and guarantees the shortest route.";
    level.spawnPos = {50, 440};

    level.notes.push_back({250, 400, "g(n): EXACT STEP", 11});
    level.notes.push_back({490, 300, "f(n) = g(n) + h(n)", 11});
    level.notes.push_back({730, 400, "h(n): ADMISSIBLE", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 130));
    level.staticSolids.push_back(floor_seg(840, 960));

    level.hazards.push_back(std::make_unique<StaticSpike>(130, 520, 710, 26.0f, true));
    level.hazards.push_back(std::make_unique<StaticSpike>(0, 0, static_cast<float>(WINDOW_W), 18.0f, false));

    // Tight crumbling platforms (0.13s delay)
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(190, 420, 56, 12, 0.13f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(310, 370, 56, 12, 0.13f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(430, 320, 56, 12, 0.13f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(550, 370, 56, 12, 0.13f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(680, 420, 56, 12, 0.13f));

    // Diagonal intersecting saws (X-cross pattern)
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{150, 440}, {750, 200}}, 18.0f, 170.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{150, 200}, {750, 440}}, 18.0f, 170.0f));

    // Crusher at midpoint
    level.hazards.push_back(std::make_unique<Crusher>(430, 40, 0, 320, 40, 2.5f, 0.0f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 360}}, 70.0f);

    return level;
}

// ============================================================
// Level 31: "RED-BLACK TREE" — DSA: Red-Black Tree [EXTREME]
// ============================================================

Level LevelManager::buildLevel31() const {
    Level level;
    level.name = "RED-BLACK TREE";
    level.subtitle = "rotations and invariant preservation";
    level.dsaConcept = "Red-Black Tree";
    level.dsaComplexity = "Height <= 2 log(N+1) • Rotations";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Red-Black Trees maintain balance through node recoloring and left/right rotations,\n"
        "guaranteeing maximum tree height <= 2 log(N + 1).\n\n"
        "THE TRAP MECHANIC:\n"
        "Red hazard zones could never be adjacent! Alternating red pop-spikes and black moving\n"
        "platforms rotated positions as two saws circled tree branches.\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Preserving invariants through tree rotations ensures worst-case O(log N) search, insertion, and deletion.";
    level.spawnPos = {50, 440};

    level.notes.push_back({230, 370, "BLACK NODE", 11});
    level.notes.push_back({370, 310, "RED NODE (RECOLOR)", 11});
    level.notes.push_back({480, 260, "TREE ROTATION", 11});
    level.notes.push_back({630, 220, "BLACK ROOT", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 140));
    level.staticSolids.push_back(floor_seg(820, 960));

    level.hazards.push_back(std::make_unique<StaticSpike>(140, 520, 680, 26.0f, true));

    // Alternating Red (PopSpikes/Crushers) and Black (Moving Platforms)
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        190, 390, 60, 12, 270, 390, 90.0f, 0.0f, 0.2f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(340, 330, 60, 12, 0.12f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        430, 280, 60, 12, 530, 280, 90.0f, 0.5f, 0.2f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(600, 240, 60, 12, 0.12f));
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        700, 200, 60, 12, 780, 200, 90.0f, 0.2f, 0.2f));

    // Crushers representing red node recoloring
    level.hazards.push_back(std::make_unique<Crusher>(340, 40, 0, 330, 40, 2.2f, 0.0f));
    level.hazards.push_back(std::make_unique<Crusher>(600, 40, 0, 240, 40, 2.2f, 0.5f));

    // Rotating saws simulating tree rotations
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{200, 180}, {760, 180}}, 18.0f, 170.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{760, 440}, {200, 440}}, 18.0f, 170.0f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 416}}, 70.0f);

    return level;
}

// ============================================================
// Level 32: "RACE CONDITION" — DSA: Race Condition & Sync [BRUTAL]
// ============================================================

Level LevelManager::buildLevel32() const {
    Level level;
    level.name = "RACE CONDITION";
    level.subtitle = "unsynchronized threads racing to mutate";
    level.dsaConcept = "Race Condition & Sync";
    level.dsaComplexity = "Non-Deterministic • Mutex Lock";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "A Race Condition occurs when multiple threads concurrently read and write shared data\n"
        "without synchronization, resulting in unpredictable and catastrophic bugs.\n\n"
        "THE TRAP MECHANIC:\n"
        "Two ultra-fast saws raced towards each other at 230 px/s while two unsynchronized\n"
        "crushers slammed down at irregular phases. The door then fled back to spawn!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Race conditions cause non-deterministic behavior. Synchronize critical sections with mutexes or atomics.";
    level.spawnPos = {50, 440};

    level.notes.push_back({260, 460, "THREAD_0 (MUTATING)", 11});
    level.notes.push_back({660, 460, "THREAD_1 (MUTATING)", 11});
    level.notes.push_back({460, 300, "CRITICAL SECTION (MUTEX)", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 960));

    level.hazards.push_back(std::make_unique<StaticSpike>(0, 0, static_cast<float>(WINDOW_W), 18.0f, false));

    // Two high-speed unsynchronized saws racing towards each other
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{80, 430}, {880, 430}}, 20.0f, 230.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{880, 430}, {80, 430}}, 20.0f, 230.0f));

    // Two unsynchronized crushers
    level.hazards.push_back(std::make_unique<Crusher>(300, 44, 0, 480, 42, 1.7f, 0.0f));
    level.hazards.push_back(std::make_unique<Crusher>(620, 44, 0, 480, 42, 2.1f, 0.35f));

    // Stepping stones above the floor race
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(200, 360, 60, 12, 0.14f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(460, 320, 60, 12, 0.12f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(720, 360, 60, 12, 0.14f));

    // Real door forces a two-way round trip sprint
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 416}, {70, 416}}, 75.0f);

    return level;
}

// ============================================================
// Level 33: "HALTING PROBLEM" — DSA: Turing Undecidability [BRUTAL]
// ============================================================

Level LevelManager::buildLevel33() const {
    Level level;
    level.name = "HALTING PROBLEM";
    level.subtitle = "no algorithm can determine termination";
    level.dsaConcept = "Turing Undecidability";
    level.dsaComplexity = "Undecidable • Turing Halting";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Alan Turing proved in 1936 that no general algorithm can decide whether an arbitrary\n"
        "computer program will eventually halt or run forever.\n\n"
        "THE TRAP MECHANIC:\n"
        "The obvious forward path led to an infinite loop barrier and a lethal fake door.\n"
        "You had to execute an unconventional leap of faith into what seemed like the void,\n"
        "where a blink platform materialized mid-fall to interrupt execution!\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "The Halting Problem is provably undecidable. Guard against non-terminating loops with watchdog timeouts.";
    level.spawnPos = {50, 440};

    level.notes.push_back({500, 396, "INFINITE LOOP: while(1)", 11});
    level.notes.push_back({450, 180, "HALT INTERRUPT", 11});
    level.notes.push_back({750, 260, "DECIDABLE PATH", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 150));
    level.staticSolids.push_back(floor_seg(450, 550));
    level.staticSolids.push_back(floor_seg(830, 960));

    level.hazards.push_back(std::make_unique<StaticSpike>(150, 520, 300, 26.0f, true));
    level.hazards.push_back(std::make_unique<StaticSpike>(550, 520, 280, 26.0f, true));

    // Fake door trapping player in "infinite loop"
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(500, 416, "HALT"));

    // Wall barrier
    level.staticSolids.push_back(AABB{540, 240, 20, 240});

    // The undecidable path: high platforms and mid-fall blink save
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(220, 380, 60, 12, 0.12f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(340, 320, 60, 12, 0.10f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(450, 200, 60, 12, 1.8f, 0.55f, 0.0f));
    level.platforms.push_back(std::make_unique<BlinkPlatform>(640, 220, 60, 12, 1.8f, 0.55f, 0.4f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(750, 280, 60, 12, 0.12f));

    // Saws patrolling top and bottom
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{180, 150}, {820, 150}}, 18.0f, 160.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{820, 440}, {180, 440}}, 18.0f, 140.0f));

    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 416}}, 70.0f);

    return level;
}

// ============================================================
// Level 34: "BYZANTINE FAULT" — DSA: Byzantine Fault [BRUTAL]
// ============================================================

Level LevelManager::buildLevel34() const {
    Level level;
    level.name = "BYZANTINE FAULT";
    level.subtitle = "traitor nodes in distributed consensus";
    level.dsaConcept = "Byzantine Fault";
    level.dsaComplexity = "Quorum N >= 3f + 1 Nodes";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "In the Byzantine Generals Problem, distributed nodes must agree on a strategy even when\n"
        "up to (N - 1)/3 nodes are traitors sending conflicting or malicious messages.\n\n"
        "THE TRAP MECHANIC:\n"
        "Three deceptive fake doors masqueraded as valid consensus nodes ('NODE A', 'NODE B', 'NODE C')\n"
        "with deadly pop spikes! The loyal node (real door) was perched high on an elevator ledge.\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "Consensus requires fault-tolerant quorum voting (N >= 3f + 1 nodes) to survive arbitrary traitor behavior.";
    level.spawnPos = {50, 440};

    level.notes.push_back({250, 396, "TRAITOR [A]", 11});
    level.notes.push_back({500, 396, "TRAITOR [B]", 11});
    level.notes.push_back({750, 396, "TRAITOR [C]", 11});
    level.notes.push_back({880, 46, "LOYAL QUORUM (2f+1)", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 130));
    level.staticSolids.push_back(floor_seg(820, 960));

    level.hazards.push_back(std::make_unique<StaticSpike>(130, 520, 690, 26.0f, true));
    level.hazards.push_back(std::make_unique<StaticSpike>(0, 0, static_cast<float>(WINDOW_W), 18.0f, false));

    // Three traitor fake doors
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(250, 416, "NODE A"));
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(500, 416, "NODE B"));
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(750, 416, "NODE C"));

    // Multi-tier platforms
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(180, 410, 58, 12, 0.11f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(310, 360, 58, 12, 0.11f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(440, 310, 58, 12, 0.11f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(570, 260, 58, 12, 0.11f));

    // Elevator platform to the true loyal node
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        720, 360, 60, 12, 720, 170, 110.0f, 0.0f, 0.2f));

    // Crushers and saws guarding the network
    level.hazards.push_back(std::make_unique<Crusher>(370, 40, 0, 360, 40, 2.2f, 0.0f));
    level.hazards.push_back(std::make_unique<Crusher>(630, 40, 0, 260, 40, 2.2f, 0.45f));

    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{180, 220}, {680, 220}}, 18.0f, 160.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{780, 120}, {780, 420}}, 16.0f, 140.0f));

    // True consensus door high on safe ledge
    level.staticSolids.push_back(AABB{840, 130, 90, 14});
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{880, 66}}, 60.0f);

    return level;
}

// ============================================================
// Level 35: "SINGULARITY: O(N!)" — DSA: NP-Hard Gauntlet [THE GRAND FINALE]
// ============================================================

Level LevelManager::buildLevel35() const {
    Level level;
    level.name = "SINGULARITY: O(N!)";
    level.subtitle = "the traveling salesperson cannot escape";
    level.dsaConcept = "NP-Hard Factorial O(N!)";
    level.dsaComplexity = "Factorial Time: O(N!) Combinatorial";
    level.dsaHint =
        "WHAT HAPPENED:\n"
        "Factorial time O(N!) grows so rapidly that evaluating permutations exceeds the atoms in\n"
        "the universe for even modest N. Traveling Salesperson and exact NP-hard problems test\n"
        "the boundaries of computational tractability.\n\n"
        "THE TRAP MECHANIC:\n"
        "The ultimate grand finale: 4 phased crushers, 3 weaving high-speed saws, razor-thin\n"
        "0.09s crumbling stepping stones, ceiling spikes, and a real door that flees through FOUR\n"
        "permutational waypoints! Master every algorithmic skill to conquer the game.\n\n"
        "KEY TAKEAWAY & COMPLEXITY:\n"
        "P vs NP is computing's premier mystery. Exact O(N!) demands approximation heuristics. Mastery achieved!";
    level.spawnPos = {50, 440};

    level.notes.push_back({215, 400, "NODE v1 (N!)", 11});
    level.notes.push_back({435, 300, "TSP HAMILTONIAN", 11});
    level.notes.push_back({655, 350, "NP-COMPLETE REDUCTION", 11});
    level.notes.push_back({490, 100, "GLOBAL OPTIMUM", 11});

    level.staticSolids.push_back(wall_left());
    level.staticSolids.push_back(wall_right());
    level.staticSolids.push_back(floor_seg(0, 110));
    level.staticSolids.push_back(floor_seg(870, 960));

    // Complete floor and ceiling spike field
    level.hazards.push_back(std::make_unique<StaticSpike>(110, 520, 760, 26.0f, true));
    level.hazards.push_back(std::make_unique<StaticSpike>(40, 0, 880, 18.0f, false));

    // Flash crumbling platforms (0.09s delay)
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(160, 420, 52, 10, 0.09f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(270, 370, 52, 10, 0.09f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(380, 320, 52, 10, 0.09f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(490, 270, 52, 10, 0.09f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(600, 320, 52, 10, 0.09f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(710, 370, 52, 10, 0.09f));
    level.platforms.push_back(std::make_unique<CrumblingPlatform>(820, 420, 52, 10, 0.09f));

    // Moving elevator platform
    level.platforms.push_back(std::make_unique<MovingPlatform>(
        490, 210, 54, 10, 490, 120, 120.0f, 0.0f, 0.15f));

    // 4 Phased crushers spanning the room
    level.hazards.push_back(std::make_unique<Crusher>(220, 38, 0, 420, 38, 2.4f, 0.00f));
    level.hazards.push_back(std::make_unique<Crusher>(380, 38, 0, 370, 38, 2.4f, 0.25f));
    level.hazards.push_back(std::make_unique<Crusher>(580, 38, 0, 370, 38, 2.4f, 0.50f));
    level.hazards.push_back(std::make_unique<Crusher>(740, 38, 0, 420, 38, 2.4f, 0.75f));

    // 3 Weaving saws
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{140, 440}, {840, 440}}, 18.0f, 180.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{840, 300}, {140, 300}}, 18.0f, 160.0f));
    level.hazards.push_back(std::make_unique<Saw>(
        std::vector<Vec2>{{160, 160}, {820, 160}}, 18.0f, 170.0f));

    // Fake doors at intermediate traps
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(80, 416, "P != NP"));
    level.fakeDoors.push_back(std::make_unique<FakeDoor>(880, 416, "GREEDY"));

    // Real door traverses 4 factorial waypoints
    level.door = std::make_unique<RealDoor>(
        std::vector<Vec2>{{890, 416}, {490, 220}, {60, 416}, {500, 70}}, 85.0f);

    return level;
}

