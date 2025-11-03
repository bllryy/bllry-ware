/*

Math.cpp (Simple mathematics utilized by the cheat)
Authors: 0Zayn (Zayn)

*/

#include "Math.hpp"
#include <cmath>

const float ScreenWidth = static_cast<float>(GetSystemMetrics(SM_CXSCREEN));
const float ScreenHeight = static_cast<float>(GetSystemMetrics(SM_CYSCREEN));

bool Vector3::WorldToScreen(Vector2& Out, float(*ViewMatrix)[4][4]) const {
    const float W = (*ViewMatrix)[3][0] * X + (*ViewMatrix)[3][1] * Y + (*ViewMatrix)[3][2] * Z + (*ViewMatrix)[3][3];

    if (W <= 0.01f)
        return false;

    const float InvW = 1.0f / W;

    Out.X = (ScreenWidth / 2.0f) + (((*ViewMatrix)[0][0] * X + (*ViewMatrix)[0][1] * Y + (*ViewMatrix)[0][2] * Z + (*ViewMatrix)[0][3]) * InvW * (ScreenWidth / 2.0f));
    Out.Y = (ScreenHeight / 2.0f) - (((*ViewMatrix)[1][0] * X + (*ViewMatrix)[1][1] * Y + (*ViewMatrix)[1][2] * Z + (*ViewMatrix)[1][3]) * InvW * (ScreenHeight / 2.0f));

    return true;
}

constexpr float PI = 3.14159265358979323846f;
constexpr float DEG2RAD = PI / 180.0f;
constexpr float RAD2DEG = 180.0f / PI;

Vector3 AngleVectors(const QAngle& angles) {
    float sp, sy, cp, cy;

    sy = std::sin(angles.Y * DEG2RAD);
    cy = std::cos(angles.Y * DEG2RAD);

    sp = std::sin(angles.X * DEG2RAD);
    cp = std::cos(angles.X * DEG2RAD);

    return Vector3(cp * cy, cp * sy, -sp);
}

QAngle CalcAngle(const Vector3& src, const Vector3& dst) {
    QAngle angles;
    Vector3 delta = dst - src;

    float hyp = std::sqrt(delta.X * delta.X + delta.Y * delta.Y);

    angles.X = std::atan2(-delta.Z, hyp) * RAD2DEG;
    angles.Y = std::atan2(delta.Y, delta.X) * RAD2DEG;
    angles.Z = 0.0f;

    return angles;
}

void NormalizeAngles(QAngle& angle) {
    while (angle.X > 89.0f)
        angle.X -= 180.0f;
    while (angle.X < -89.0f)
        angle.X += 180.0f;

    while (angle.Y > 180.0f)
        angle.Y -= 360.0f;
    while (angle.Y < -180.0f)
        angle.Y += 360.0f;

    angle.Z = 0.0f;
}