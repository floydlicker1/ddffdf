#pragma once

namespace game {

	static const wchar_t* k_bone_a[] = {
		L"neck_01",    L"neck_01",    L"upperarm_l", L"lowerarm_l",
		L"upperarm_r", L"lowerarm_r", L"neck_01",    L"pelvis",
		L"pelvis",     L"thigh_r",    L"calf_r",     L"thigh_l",
		L"calf_l"
	};
	static const wchar_t* k_bone_b[] = {
		L"upperarm_r", L"upperarm_l", L"lowerarm_l", L"hand_l",
		L"lowerarm_r", L"hand_r",    L"pelvis",     L"thigh_r",
		L"thigh_l",    L"calf_r",    L"ik_foot_r",  L"calf_l",
		L"ik_foot_l"
	};
	static constexpr int k_bone_count = 13;

	void render_player_esp(
		sdk::a_fort_player_pawn_athena* player,
		sdk::a_fort_player_pawn_athena* local_pawn,
		sdk::u_canvas*,
		drawing::c_framework& fw,
		sdk::fvector2d head_scr
	) {
		if ( !player || player == local_pawn ) return;

		auto ps = reinterpret_cast<sdk::a_player_state*>( player->player_state() );
		if ( !ps ) return;

		bool teammate = sdk::kismet::g_fort_library->on_same_team( player, local_pawn );
		if ( !settings::visuals::show_teammates && teammate ) return;

		auto mesh = player->mesh();
		if ( !mesh ) return;

		sdk::fvector2d root_scr{};
		auto root_loc = mesh->get_bone_location( L"root" );
		fw.project( root_loc, &root_scr );
		if ( !fw.in_screen( root_scr ) && !fw.in_screen( head_scr ) ) return;

		float dist = static_cast<float>( root_loc.distance_to( sdk::g_camera_location ) ) / 100.f;
		if ( dist > settings::visuals::max_distance ) return;

		sdk::fvector origin{}, extent{};
		float sr = 0.f;
		sdk::kismet::g_system_library->get_component_bounds( mesh, &origin, &extent, &sr );

		sdk::fvector2d min_p{ 1e9, 1e9 }, max_p{ -1e9, -1e9 };
		for ( int i = 0; i < 8; i++ ) {
			sdk::fvector c{
				( i & 1 ) ? extent.m_x : -extent.m_x,
				( i & 2 ) ? extent.m_y : -extent.m_y,
				( i & 4 ) ? extent.m_z : -extent.m_z
			};
			auto world_pos = origin + c;
			auto r = fw.m_canvas->k2_project( world_pos );
			if ( r.m_z <= 0.0 ) {
				r.m_x = -r.m_x + fw.m_screen_size.m_x;
				r.m_y = -r.m_y + fw.m_screen_size.m_y;
			}
			sdk::fvector2d s{ r.m_x, r.m_y };
			if ( s.m_x < min_p.m_x ) min_p.m_x = s.m_x;
			if ( s.m_y < min_p.m_y ) min_p.m_y = s.m_y;
			if ( s.m_x > max_p.m_x ) max_p.m_x = s.m_x;
			if ( s.m_y > max_p.m_y ) max_p.m_y = s.m_y;
		}
		if ( min_p.m_x > 1e8 ) return;

		sdk::fvector2d sz{ max_p.m_x - min_p.m_x, max_p.m_y - min_p.m_y };
		float ts = fw.get_text_scale( dist );

		bool knocked = player->is_dbno();

		bool visible = sdk::kismet::g_fort_library->check_line_of_sight_to_actor_with_channel(
			sdk::g_camera_location,
			reinterpret_cast<sdk::a_actor*>( player ),
			sdk::e_collision_channel::visibility,
			reinterpret_cast<sdk::a_actor*>( local_pawn )
		);

		auto colors = fw.determine_colors( visible, teammate, knocked );

		if ( settings::visuals::filled_box )
			fw.filled_rect( min_p, sz, colors.filled.with_alpha( 0.20f ), false );

		if ( settings::visuals::box_esp ) {
			switch ( settings::visuals::box_type ) {
			case 0:
				fw.outlined_rect( min_p, sz, colors.box, colors.outline );
				break;
			case 1:
				fw.outlined_corner_box( min_p, sz, colors.box, colors.outline, 0.25f, 0.35f );
				break;
			}
		}

		if ( settings::visuals::skeleton ) {
			for ( int i = 0; i < k_bone_count; i++ ) {
				sdk::fvector2d pa{}, pb{};
				if ( fw.project( mesh->get_bone_location( k_bone_a[i] ), &pa ) &&
				     fw.project( mesh->get_bone_location( k_bone_b[i] ), &pb ) ) {
					fw.line( pa, pb, sdk::flinear_color{ 0.f, 0.f, 0.f, 1.f }, 3.0f, false );
					fw.line( pa, pb, colors.skeleton, 1.5f, true );
				}
			}
		}

		float top_off = 14.f, bot_off = 11.f;
		const float spacing = 14.5f;

		if ( settings::visuals::name ) {
			auto nm = sdk::kismet::g_fort_library->get_human_readable_name( player );
			sdk::fvector2d tp{};
			fw.get_top_position( tp, min_p, sz, top_off, spacing, ts );
			fw.text( nm, tp, colors.text, ts, true, true, true );
		}

		if ( settings::visuals::platform ) {
			auto plat = ps->get_platform();
			if ( plat.c_str() ) {
				sdk::fvector2d tp{};
				fw.get_top_position( tp, min_p, sz, top_off, spacing, ts );
				fw.text( plat, tp, sdk::flinear_color{ 0.7f, 0.7f, 0.7f, 0.85f }, ts, true, true, true );
			}
		}

		if ( settings::visuals::distance ) {
			wchar_t buf[32];
			swprintf_s( buf, L"%.0fm", dist );
			sdk::fvector2d tp{};
			fw.get_bottom_position( tp, min_p, max_p, sz, bot_off, spacing, ts );
			fw.text( sdk::fstring( buf ), tp, colors.text, ts, true, true, true );
		}
	}
}
