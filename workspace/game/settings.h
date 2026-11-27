#pragma once

namespace settings {
	namespace visuals {
		bool  enabled        = true;
		bool  box_esp        = true;
		int   box_type       = 0;
		bool  filled_box     = false;
		bool  skeleton       = true;
		bool  name           = true;
		bool  distance       = true;
		bool  platform       = true;
		bool  show_teammates = false;
		float max_distance   = 300.f;

		sdk::flinear_color box_color           { 0.820f, 0.431f, 0.957f, 1.f };
		sdk::flinear_color invis_box_color      { 0.298f, 0.431f, 0.957f, 1.f };
		sdk::flinear_color filled_color         { 0.533f, 0.267f, 0.737f, 0.18f };
		sdk::flinear_color skeleton_color       { 0.882f, 0.220f, 0.929f, 1.f };
		sdk::flinear_color invis_skeleton_color { 0.298f, 0.431f, 0.957f, 1.f };
		sdk::flinear_color text_color           { 1.f,    0.863f, 0.961f, 1.f };
		sdk::flinear_color invis_text_color     { 0.459f, 0.561f, 0.965f, 1.f };
		sdk::flinear_color outline_color        { 0.549f, 0.286f, 0.639f, 1.f };
		sdk::flinear_color team_color           { 0.820f, 0.529f, 0.224f, 1.f };
		sdk::flinear_color knocked_color        { 0.208f, 0.769f, 0.431f, 1.f };
	}
	namespace aimbot {
		bool  enabled           = true;
		int   keybind           = 0;
		int   aim_bone          = 0;
		float fov_radius        = 150.f;
		float smoothing         = 12.5f;
		bool  prediction        = true;
		bool  sticky            = false;
		bool  curve             = false;
		bool  only_visible      = true;
		bool  ignore_dbno       = true;
		bool  ignore_teammates  = true;
		bool  draw_fov          = true;
		bool  target_line       = true;

		sdk::flinear_color fov_color  { 1.f, 1.f, 1.f, 0.6f };
		sdk::flinear_color line_color { 1.f, 1.f, 1.f, 0.6f };
	}
	namespace misc {
		bool show_watermark = true;
	}
	namespace world {
		bool  enabled          = true;
		bool  loot_esp         = false;
		int   loot_tier        = 0;
		int   loot_distance    = 150;
		bool  chest_esp        = false;
		bool  chest_safe       = false;
		bool  chest_ammo       = false;
		bool  chest_chams      = false;
		bool  chest_wireframe  = false;
		int   chest_distance   = 200;
		bool  weakspot_esp       = false;
		bool  weakspot_aim       = false;
		float weakspot_smoothing = 8.f;
		int   weakspot_distance  = 50;
		bool  vehicle_esp      = false;
		bool  vehicle_chams    = false;
		bool  vehicle_wireframe = false;
		int   vehicle_distance = 300;

		sdk::flinear_color weakspot_color { 0.667f, 0.f,   0.004f, 1.f };
		sdk::flinear_color vehicle_color  { 0.133f, 0.604f, 0.937f, 1.f };
	}
	namespace exploits {
		bool  enabled            = false;
		bool  chams              = false;
		bool  xray               = false;
		bool  wireframe          = false;
		bool  local_chams        = false;
		bool  local_xray         = false;
		bool  local_wireframe    = false;
		bool  weapon_chams       = false;
		bool  weapon_xray        = false;
		bool  weapon_wireframe   = false;
		bool  local_weapon_chams = false;
		int   chams_material     = 0;

		sdk::flinear_color chams_color       { 1.f, 0.4f, 1.f, 1.f };
		sdk::flinear_color local_chams_color { 0.f, 1.f, 0.4f, 1.f };
		sdk::flinear_color weapon_color      { 0.190463f, 0.737205f, 1.f, 2.f };

		float chams_emissive = 500.f;
	}
}
