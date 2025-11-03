#pragma once

#include <Windows.h>
#include <complex>

struct Vector2 {
    constexpr Vector2(
        const float X = 0.f,
        const float Y = 0.f
    ) noexcept : X(X), Y(Y) {}

    float X, Y;
};

struct Vector3 {
    constexpr Vector3(
        const float X = 0.f,
        const float Y = 0.f,
        const float Z = 0.f
    ) noexcept : X(X), Y(Y), Z(Z) {}

    // Overload current operators to work with our aimbot
    Vector3 operator+(const Vector3& Other) const {
        return Vector3(X + Other.X, Y + Other.Y, Z + Other.Z);
    }

    Vector3 operator-(const Vector3& Other) const {
        return Vector3(X - Other.X, Y - Other.Y, Z - Other.Z);
    }

    Vector3 operator*(float Scalar) const {
        return Vector3(X * Scalar, Y * Scalar, Z * Scalar);
    }

    float Length() const {
        return std::sqrt(X * X + Y * Y + Z * Z);
    }

    bool WorldToScreen(Vector2& Out, float(*ViewMatrix)[4][4]) const;

    float X, Y, Z;
};

struct QAngle {
    constexpr QAngle(
        const float X = 0.f,
        const float Y = 0.f,
        const float Z = 0.f
    ) noexcept : X(X), Y(Y), Z(Z) {}

    float X, Y, Z; // Pitch, Yaw, Roll
};

extern const float ScreenWidth;
extern const float ScreenHeight;

// Helper functions for third person camera
Vector3 AngleVectors(const QAngle& angles);
QAngle CalcAngle(const Vector3& src, const Vector3& dst);
void NormalizeAngles(QAngle& angle);