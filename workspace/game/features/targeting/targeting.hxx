#pragma once
namespace game {
	struct target_info {
		sdk::a_fort_player_pawn_athena* pawn = nullptr;
		sdk::fvector bone_location;
		sdk::fvector2d screen_position;
		float distance = 0;
		float fov_distance = 0;
		bool is_visible = false;
	};

	target_info find_target( sdk::a_fort_player_pawn_athena* local_pawn, sdk::u_canvas* canvas ) {
		target_info best_target;
		if ( !settings::aimbot::enabled ) return best_target;

		auto g_engine = sdk::u_engine::get_engine();
		if ( !g_engine ) return best_target;

		auto game_viewport = g_engine->game_viewport();
		if ( !game_viewport ) return best_target;

		auto world = game_viewport->world();
		if ( !world ) return best_target;

		auto game_state = world->game_state();
		if ( !game_state ) return best_target;

		auto player_array = game_state->player_array();
		
		float center_x = canvas->clip_x() / 2.0f;
		float center_y = canvas->clip_y() / 2.0f;
		float fov_radius = (settings::aimbot::fov * center_x / sdk::g_field_of_view) / 2.0f;
		float best_fov_dist = FLT_MAX;

		for ( int i = 0; i < player_array.size(); i++ ) {
			auto player_state = player_array[i];
			if ( !player_state ) continue;

			auto pawn = player_state->pawn_private();
			if ( !pawn || pawn == local_pawn ) continue;
			if ( pawn->is_dead() ) continue;
			if ( !settings::aimbot::target_downed && pawn->is_dbno() ) continue;

			bool is_teammate = sdk::kismet::g_fort_library->on_same_team( pawn, local_pawn );
			if ( !settings::aimbot::target_teammates && is_teammate ) continue;

			auto mesh = pawn->mesh();
			if ( !mesh ) continue;

			const wchar_t* bone_name = L"head";
			if ( settings::aimbot::target_bone == 1 ) bone_name = L"neck_01";
			else if ( settings::aimbot::target_bone == 2 ) bone_name = L"spine_05";

			auto bone_pos = mesh->get_bone_location( bone_name );
			sdk::fvector2d screen_pos;
			if ( !sdk::math::world_to_screen( bone_pos, &screen_pos, canvas ) ) continue;

			float dx = screen_pos.m_x - center_x;
			float dy = screen_pos.m_y - center_y;
			float fov_dist = sqrt( dx * dx + dy * dy );

			if ( fov_dist > fov_radius ) continue;
			if ( fov_dist > best_fov_dist ) continue;

			bool is_visible = true;
			if ( settings::aimbot::visibility_check ) {
				is_visible = sdk::kismet::g_fort_library->check_line_of_sight_to_actor_with_channel(
					sdk::g_camera_location,
					pawn,
					sdk::e_collision_channel::visibility,
					local_pawn
				);
				if ( !is_visible ) continue;
			}

			float distance = bone_pos.distance_to( sdk::g_camera_location );

			best_fov_dist = fov_dist;
			best_target.pawn = pawn;
			best_target.bone_location = bone_pos;
			best_target.screen_position = screen_pos;
			best_target.distance = distance;
			best_target.fov_distance = fov_dist;
			best_target.is_visible = is_visible;
		}

		return best_target;
	}

	void apply_memory_aim( const target_info& target, sdk::a_player_controller* controller ) {
		if ( !target.pawn || !settings::aimbot::enabled ) return;
		if ( !controller ) return;

		auto target_rotation = sdk::kismet::g_math_library->find_look_at_rotation( sdk::g_camera_location, target.bone_location );
		target_rotation = target_rotation.normalize();

		if ( settings::aimbot::smoothing > 0 ) {
			float delta_time = 0.016f;
			target_rotation = sdk::kismet::g_math_library->r_interp_to( 
				sdk::g_camera_rotation, 
				target_rotation, 
				delta_time, 
				settings::aimbot::smoothing 
			);
		}

		// Memory aim: write to player_aim_offset at 0x2BC8
		// Calculate delta from current camera rotation
		target_rotation.m_pitch = target_rotation.m_pitch - sdk::g_camera_rotation.m_pitch;
		target_rotation.m_yaw = target_rotation.m_yaw - sdk::g_camera_rotation.m_yaw;

		// Normalize yaw to [-180, 180]
		while ( target_rotation.m_yaw > 180.0 ) target_rotation.m_yaw -= 360.0;
		while ( target_rotation.m_yaw < -180.0 ) target_rotation.m_yaw += 360.0;

		// Clamp to prevent detection (max 0.68 per frame like Cold)
		if ( sdk::kismet::g_math_library->abs( target_rotation.m_pitch ) > 0.68 ) {
			float scale = 0.68 / sdk::kismet::g_math_library->abs( target_rotation.m_pitch );
			target_rotation.m_pitch *= scale;
		}

		if ( sdk::kismet::g_math_library->abs( target_rotation.m_yaw ) > 0.68 ) {
			float scale = 0.68 / sdk::kismet::g_math_library->abs( target_rotation.m_yaw );
			target_rotation.m_yaw *= scale;
		}

		// Write to player_aim_offset (memory aim)
		controller->player_aim_offset( target_rotation );
	}

	void render_aimbot_visuals( const target_info& target, sdk::u_canvas* canvas, drawing::backend::c_backend& backend ) {
		if ( settings::aimbot::draw_fov ) {
			float center_x = canvas->clip_x() / 2.0f;
			float center_y = canvas->clip_y() / 2.0f;
			float fov_radius = (settings::aimbot::fov * center_x / sdk::g_field_of_view) / 2.0f;
			
			backend.add_circle(
				sdk::fvector2d( center_x, center_y ),
				fov_radius,
				sdk::flinear_color{ 1.0f, 1.0f, 1.0f, 0.5f },
				1.0f,
				64.0
			);
		}

		if ( target.pawn ) {
			backend.add_circle(
				target.screen_position,
				8.0,
				sdk::flinear_color{ 1.0f, 0.0f, 0.0f, 1.0f },
				2.0f,
				32.0
			);
		}
	}
}
