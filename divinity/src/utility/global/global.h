#pragma once

#include <dependencies/includes.h>

namespace global
{
	//inline ImDrawList* draw_fg = ImGui::GetForegroundDrawList( );
	//inline ImDrawList * draw_bg = ImGui::GetBackgroundDrawList( );

	namespace aimbot
	{
		inline bool enabled = { false };
		inline float fov = { 100.0f };
		inline float smoothness = { 5.0f };
	}

	namespace esp
	{
		inline bool draw = { false };

		inline bool box = { false };
		inline int box_type = { 0 };

		inline bool health_bar = { false };
		inline bool glow = { false };
		inline int glow_id = { 64 };

		inline bool shield = { false };
		inline bool name = { false };
		inline bool skeleton = { false };
	}

	namespace misc
	{
		inline bool fov_changer = { false };
		inline float fov = { 90.0f };

		inline bool third_person = { false };
		inline float third_person_distance = { 150.0f };
	}
}