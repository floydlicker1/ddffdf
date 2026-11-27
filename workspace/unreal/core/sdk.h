#pragma once
#include <impl/std/std.hxx>

namespace sdk {
	class u_object;
	class u_world;
	class u_class;
	class u_canvas;
	class u_kismet_math_library;
	class u_kismet_string_library;
	class u_kismet_system_library;
	class u_fort_kismet_library;
	class u_gameplay_statics;
	class a_fort_player_pawn_athena;
	class a_player_controller;
	class u_game_viewport_client;
	class u_skeletal_mesh_component;

	struct matrix4x4 {
		double m[4][4];
	};

	struct world_cached_view_info {
		matrix4x4 view_matrix;
		matrix4x4 projection_matrix;
		matrix4x4 view_projection_matrix;
		matrix4x4 view_to_world;
	};

	fvector g_camera_location;
	frotator g_camera_rotation;
	float g_field_of_view;

	namespace kismet {
		u_kismet_math_library* g_math_library;
		u_kismet_string_library* g_string_library;
		u_kismet_system_library* g_system_library;
		u_fort_kismet_library* g_fort_library;
		u_gameplay_statics* g_gameplay_statics;
	}

	namespace classes {
		u_class* g_fort_player_pawn_athena;
		u_class* g_fort_pickup;
		u_class* g_container;
		u_class* g_weakspot;
		u_class* g_vehicle;
	}

	namespace keys {
		fkey g_insert;
		fkey g_left_mouse;
		fkey g_right_mouse;
		fkey g_mouse_wheel_axis;
		fkey g_right_shift;
		fkey g_left_shift;
		fkey g_left_alt;
		fkey g_thumb_mouse;
		fkey g_thumb_mouse2;
	}
}

namespace functions {
	std::uint64_t static_find_object = 0;
	std::uint64_t process_event = 0;
}

namespace offsets {
	constexpr std::uint32_t g_engine = 0x1B245388;
	constexpr std::uint32_t static_find_object_rva = 0x93B73E;
	constexpr std::uint32_t process_event_rva = 0x83814;
	constexpr std::uint32_t draw_transition = 103;
	
	constexpr std::uint32_t vtable = 0x0;
	constexpr std::uint32_t object_flags = 0x14;
	constexpr std::uint32_t internal_index = 0x14;
	constexpr std::uint32_t class_private = 0x8;
	constexpr std::uint32_t name_private = 0x18;
	constexpr std::uint32_t outer_private = 0x20;
	
	constexpr std::uint32_t root_component = 0x1B0;
	constexpr std::uint32_t player_state = 0x290;
	constexpr std::uint32_t controller = 0x2A0;
	constexpr std::uint32_t mesh = 0x2F0;
	constexpr std::uint32_t current_weapon = 0x998;
	constexpr std::uint32_t pawn_unique_id = 0x994;
	constexpr std::uint32_t current_vehicle = 0x2AE8;
	constexpr std::uint32_t skeletal_meshes = 0x5C30;
	constexpr std::uint32_t acknowledged_pawn = 0x318;
	constexpr std::uint32_t player_camera_manager = 0x328;
	constexpr std::uint32_t player_controller = 0x30;
	constexpr std::uint32_t viewport_client = 0x78;
	constexpr std::uint32_t view_state = 0xD0;
	constexpr std::uint32_t local_players = 0x38;
	constexpr std::uint32_t server_world_time = 0x2A8;
	constexpr std::uint32_t player_array = 0x288;
	constexpr std::uint32_t world = 0x78;
	constexpr std::uint32_t game_viewport = 0xB70;
	constexpr std::uint32_t actors = 0x40;
	constexpr std::uint32_t game_state = 0x1D8;
	constexpr std::uint32_t game_instance = 0x250;
	constexpr std::uint32_t levels = 0x1F0;
	constexpr std::uint32_t cached_view_info = 0x188;
	constexpr std::uint32_t pawn_private = 0x2E8;
	constexpr std::uint32_t player_id = 0x274;
	constexpr std::uint32_t kill_score = 0xF28;
	constexpr std::uint32_t team_score_placement = 0xF14;
	constexpr std::uint32_t primary_pickup_item_entry = 0x368;
	constexpr std::uint32_t weapon_data = 0x618;
	constexpr std::uint32_t item_name = 0x38;
	constexpr std::uint32_t item_type = 0x28;
	constexpr std::uint32_t rarity_struct = 0x188357C8;
	constexpr std::uint32_t weapon_recoil_offset = 0x2238;
	constexpr std::uint32_t parent = 0x170;
	constexpr std::uint32_t b_hit = 0x2A0;
	constexpr std::uint32_t b_active = 0x2A0;
	constexpr std::uint32_t update_damage_start_location = 443;
}
