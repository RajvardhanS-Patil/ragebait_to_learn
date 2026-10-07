#pragma once
#include <cmath>
#include <ostream>

// ============================================================
// Vec2 — 2D Vector with operator overloading (OOP: Operator Overloading)
// ============================================================

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    Vec2() = default;
    Vec2(float x, float y) : x(x), y(y) {}

    // Arithmetic operators
    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
    Vec2 operator/(float s) const { return {x / s, y / s}; }

    // Compound assignment
    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    Vec2& operator*=(float s) { x *= s; y *= s; return *this; }

    // Comparison
    bool operator==(const Vec2& o) const { return x == o.x && y == o.y; }
    bool operator!=(const Vec2& o) const { return !(*this == o); }

    // Utility
    float length() const { return std::sqrt(x * x + y * y); }
    float lengthSq() const { return x * x + y * y; }
    Vec2 normalized() const {
        float len = length();
        return len > 0.0001f ? Vec2{x / len, y / len} : Vec2{0, 0};
    }
    float dot(const Vec2& o) const { return x * o.x + y * o.y; }

    // Friend: scalar * vec
    friend Vec2 operator*(float s, const Vec2& v) { return {v.x * s, v.y * s}; }

    // Friend: stream output
    friend std::ostream& operator<<(std::ostream& os, const Vec2& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }
};

// ============================================================
// AABB — Axis-Aligned Bounding Box
// ============================================================

struct AABB {
    float x = 0, y = 0, w = 0, h = 0;

    AABB() = default;
    AABB(float x, float y, float w, float h) : x(x), y(y), w(w), h(h) {}

    float right()  const { return x + w; }
    float bottom() const { return y + h; }
    float centerX() const { return x + w * 0.5f; }
    float centerY() const { return y + h; }

    bool intersects(const AABB& o) const {
        return x < o.x + o.w && x + w > o.x &&
               y < o.y + o.h && y + h > o.y;
    }

    // Shrink inward for fairness (spike hitboxes are slightly smaller than visual)
    AABB inset(float px) const {
        return {x + px, y + px, w - 2 * px, h - 2 * px};
    }

    bool containsPoint(float px, float py) const {
        return px >= x && px <= x + w && py >= y && py <= y + h;
    }
};

// ============================================================
// Utility Functions
// ============================================================

namespace Util {

inline float clamp(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

inline float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline float easeInOut(float t) {
    return t < 0.5f ? 2.0f * t * t : 1.0f - std::pow(-2.0f * t + 2.0f, 2.0f) / 2.0f;
}

inline float randFloat(float lo, float hi) {
    return lo + static_cast<float>(rand()) / RAND_MAX * (hi - lo);
}

inline int randInt(int lo, int hi) {
    return lo + rand() % (hi - lo + 1);
}

} // namespace Util
