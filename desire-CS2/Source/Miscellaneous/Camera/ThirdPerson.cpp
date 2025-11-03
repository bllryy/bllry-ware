/*

ThirdPerson.cpp (Third person camera implementation)
Authors: 0Zayn (Zayn), Lily

*/

#include "ThirdPerson.hpp"
#include <Entities/Entities.hpp>

namespace ThirdPerson {

    Vector3 CalculateCameraPosition(const Vector3& eyePosition, float distance, const QAngle& viewAngles) {
        Vector3 forward = AngleVectors(viewAngles);
        return eyePosition - (forward * distance);
    }

    void Update() {
        if (!Globals::Camera::ThirdPerson) {
            return; // Third person is disabled
        }

        if (!CEntities::Client) {
            return; // Client not initialized
        }

        // Safety check for offsets
        if (Offsets::ViewAngles == 0 || Offsets::LocalPlayer == 0 || Offsets::ViewOffset == 0 || Offsets::OldOrigin == 0) {
            return;
        }

        // Get local player pawn
        const auto LocalPawnPtr = reinterpret_cast<uintptr_t*>(CEntities::Client + Offsets::LocalPlayer);
        if (!LocalPawnPtr) return;
        
        const auto LocalPawn = *LocalPawnPtr;
        if (!LocalPawn) return;

        // Get view angles pointer
        auto ViewAnglesPtr = reinterpret_cast<QAngle*>(CEntities::Client + Offsets::ViewAngles);
        if (!ViewAnglesPtr) return;

        // Read current view angles
        QAngle viewAngles = *ViewAnglesPtr;

        // Get player eye position
        Vector3* OriginPtr = reinterpret_cast<Vector3*>(LocalPawn + Offsets::OldOrigin);
        if (!OriginPtr) return;
        Vector3 origin = *OriginPtr;

        Vector3* ViewOffsetPtr = reinterpret_cast<Vector3*>(LocalPawn + Offsets::ViewOffset);
        if (!ViewOffsetPtr) return;
        Vector3 viewOffset = *ViewOffsetPtr;

        Vector3 eyePosition = origin + viewOffset;

        // Calculate camera position based on distance and angles
        QAngle adjustedAngles = viewAngles;
        adjustedAngles.X = -adjustedAngles.X; // Invert pitch

        Vector3 cameraPosition = CalculateCameraPosition(eyePosition, Globals::Camera::Distance, adjustedAngles);

        // For CS2, we can't directly modify the camera position without hooking game functions
        // This is a placeholder implementation that shows the structure
        // You would need to hook the camera/view setup function to actually apply this

        // Note: The actual implementation requires hooking into the game's view system
        // which is beyond basic memory manipulation. You'll need to:
        // 1. Find and hook the CViewRender::OnRenderStart or similar function
        // 2. Modify pSetup->vecOrigin with the calculated camera position
        // 3. Adjust pSetup->angView to point at the player

        // For now, this demonstrates the calculation logic
    }

}
