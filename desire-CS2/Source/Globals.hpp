#pragma once
#include "../keybinds.hpp"
#include "ImGui/imgui.h"

namespace Globals {
	namespace Interface {
		inline bool Open = true;
	}

	namespace ESP {
		inline bool Enabled = false;

		inline bool Box = false;
		inline bool FilledBox = false;
		inline bool Skeleton = false;

		inline bool Name = false;
		inline bool Distance = false;
		inline bool Health = false;
		inline bool HealthText = false;
		inline bool Lines = false;

		

		extern ImColor BoxColor;
		extern ImColor LinesColor;
		extern ImColor FilledBoxColor;
		extern ImColor NameColor;
		extern ImColor HealthTextColor;

	}

	namespace Aimbot {
		inline bool Enabled = false;
	}

	namespace Misc {
		inline bool TeamCheck = false;
		inline bool Bhop = false;
	}

	namespace Camera {
		inline bool ThirdPerson = false;
		inline float Distance = 150.0f;
	}
}