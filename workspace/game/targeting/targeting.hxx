#pragma once

namespace targeting {

	struct target_info {
		sdk::a_fort_player_pawn_athena* pawn = nullptr;
		double crosshair_score = 0.0;
		double distance_score  = 0.0;
		double total_score     = 0.0;
	};

	class c_targeting {
	public:
		void reset( ) {
			m_best_score = DBL_MAX;
			m_target     = {};
		}

		void setup(
			sdk::a_fort_player_pawn_athena* local_pawn,
			sdk::a_player_controller*       pc,
			sdk::fvector2d                  screen_center
		) {
			m_local_pawn    = local_pawn;
			m_local_weapon  = local_pawn ? local_pawn->current_weapon() : nullptr;
			m_pc            = pc;
			m_screen_center = screen_center;
			double fov_rad = sdk::g_field_of_view * sdk::math::pi / 360.0;
			double fov_tan = tan( fov_rad );
			double fov_px  = fov_tan > 0.0 ? screen_center.m_x / fov_tan : screen_center.m_x;
			m_aimbot_fov   = settings::aimbot::fov_radius * fov_px / screen_center.m_x;
		}

		void process_actor( sdk::a_fort_player_pawn_athena* pawn, sdk::fvector2d screen_pos ) {
			if ( !pawn || !m_local_pawn || !sdk::kismet::g_fort_library ) return;
			if ( !settings::aimbot::ignore_teammates )
				if ( sdk::kismet::g_fort_library->on_same_team( reinterpret_cast<sdk::a_actor*>( pawn ), reinterpret_cast<sdk::a_actor*>( m_local_pawn ) ) ) return;
			if ( pawn->is_dead() ) return;
			if ( settings::aimbot::ignore_dbno && pawn->is_dbno() ) return;
			if ( settings::aimbot::only_visible )
				if ( !sdk::kismet::g_fort_library->check_line_of_sight_to_actor_with_channel( sdk::g_camera_location, reinterpret_cast<sdk::a_actor*>( pawn ), sdk::e_collision_channel::visibility, reinterpret_cast<sdk::a_actor*>( m_local_pawn ) ) ) return;
			double dx = screen_pos.m_x - m_screen_center.m_x;
			double dy = screen_pos.m_y - m_screen_center.m_y;
			double cross_dist = sqrt( dx * dx + dy * dy );
			if ( cross_dist > m_aimbot_fov ) return;
			double world_dist = pawn->k2_get_actor_location().distance_to( sdk::g_camera_location );
			double total      = cross_dist + world_dist * 0.05;
			if ( total < m_best_score ) { m_best_score = total; m_target = { pawn, cross_dist, world_dist, total }; }
		}

		void handle_aimbot( drawing::c_framework& fw ) {
			if ( !settings::aimbot::enabled ) return;
			if ( !m_local_pawn || !m_local_weapon || !m_target.pawn ) return;
			auto mesh = m_target.pawn->mesh();
			if ( !mesh ) return;
			static const wchar_t* bones[] = { L"head", L"neck_01", L"spine_05", L"pelvis" };
			int bidx = settings::aimbot::aim_bone;
			if ( bidx < 0 || bidx > 3 ) bidx = 0;
			sdk::fvector aim_loc = mesh->get_bone_location( bones[bidx] );
			auto src = sdk::g_camera_location;
			double dist = aim_loc.distance_to( src );
			apply_prediction( dist, src, aim_loc );
			sdk::fvector2d aim_pos{};
			fw.project( aim_loc, &aim_pos );
			if ( settings::aimbot::target_line ) {
				sdk::fvector2d muzzle_screen{};
				sdk::fvector muzzle = m_local_weapon->get_muzzle_location( 0 );
				bool ok = muzzle && fw.project( muzzle, &muzzle_screen );
				fw.line( ok ? muzzle_screen : m_screen_center, aim_pos, settings::aimbot::line_color, 1.f, true );
			}
			if ( !is_holding_aim_key() ) return;
			auto smoothed = apply_smoothing( aim_loc, aim_pos );
			sdk::frotator aim_rot{};
			if ( !get_aim_rotation( smoothed, &aim_rot ) ) return;
			move_mouse( aim_rot );
		}

		void draw_visuals( drawing::c_framework& fw ) {
			if ( !settings::aimbot::draw_fov ) return;
			fw.circle( m_screen_center, settings::aimbot::fov_color, m_aimbot_fov, 128, 1.5f, false, true );
		}

		void move_mouse( sdk::frotator rot ) {
			m_local_pawn->server_set_aimbot_detection( false );
			m_pc->weapon_recoil_offset( rot );
		}

		sdk::fvector apply_smoothing( sdk::fvector aim_loc, sdk::fvector2d aim_pos ) {
			if ( settings::aimbot::smoothing <= 0.f ) return aim_loc;
			float dx = static_cast<float>( aim_pos.m_x - m_screen_center.m_x );
			float dy = static_cast<float>( aim_pos.m_y - m_screen_center.m_y );
			if ( settings::aimbot::sticky ) {
				float step = 100.f / ( settings::aimbot::smoothing + 1.f );
				float d = sqrt( dx * dx + dy * dy );
				if ( d > step ) { dx = ( dx / d ) * step; dy = ( dy / d ) * step; }
				if ( dx >  step ) dx =  step; if ( dx < -step ) dx = -step;
				if ( dy >  step ) dy =  step; if ( dy < -step ) dy = -step;
			} else {
				float s = settings::aimbot::smoothing * 2.f + 3.f;
				dx /= s; dy /= s;
				if ( dx > 0.24f && dx < 1.f ) dx = 1.f; else if ( dx < -0.24f && dx > -1.f ) dx = -1.f;
				if ( dy > 0.24f && dy < 1.f ) dy = 1.f; else if ( dy < -0.24f && dy > -1.f ) dy = -1.f;
				float c = s <= 2.f ? 256.f : 68.f;
				if ( dx >  c ) dx =  c; if ( dx < -c ) dx = -c;
				if ( dy >  c ) dy =  c; if ( dy < -c ) dy = -c;
			}
			if ( settings::aimbot::curve ) {
				if ( rand() % 1550 == 0 ) m_positive_curve = !m_positive_curve;
				auto rnd = [&]( float& v ) {
					int a = v < 0 ? (int)-v : (int)v;
					int r = a >= 32 ? rand()%21 : a > 16 ? rand()%8 : a > 8 ? rand()%4 : a > 3 ? rand()%2 : 0;
					if ( m_positive_curve ) v += r; else v -= r;
				};
				rnd( dx ); rnd( dy );
			}
			sdk::fvector2d np{ m_screen_center.m_x + dx, m_screen_center.m_y + dy };
			sdk::fvector wl{}, wd{};
			if ( m_pc->deproject_screen_position_to_world( np, &wl, &wd ) ) {
				double d = aim_loc.distance_to( sdk::g_camera_location );
				return { wl.m_x + wd.m_x * d, wl.m_y + wd.m_y * d, wl.m_z + wd.m_z * d };
			}
			return aim_loc;
		}

		bool get_aim_rotation( sdk::fvector target, sdk::frotator* out ) {
			auto rot = sdk::kismet::g_math_library->find_look_at_rotation( sdk::g_camera_location, target );
			rot = rot - sdk::g_camera_rotation;
			*out = rot;
			return ( rot.m_pitch != 0.0 || rot.m_yaw != 0.0 );
		}

		bool is_holding_aim_key( ) const {
			int vk = settings::aimbot::keybind == 0 ? VK_RBUTTON  :
			         settings::aimbot::keybind == 1 ? VK_LSHIFT    :
			         settings::aimbot::keybind == 2 ? VK_LMENU     :
			         settings::aimbot::keybind == 3 ? VK_XBUTTON1  : VK_XBUTTON2;
			return ( GetAsyncKeyState( vk ) & 0x8000 ) != 0;
		}

	private:
		void apply_prediction( double, sdk::fvector src, sdk::fvector& loc ) {
			if ( !settings::aimbot::prediction || !m_local_weapon ) return;
			float speed = m_local_weapon->projectile_speed();
			if ( speed <= 0.f ) return;
			auto vel  = m_target.pawn->get_velocity();
			float grav = m_local_weapon->projectile_gravity() * -980.f;
			float dx = static_cast<float>( loc.m_x - src.m_x );
			float dy = static_cast<float>( loc.m_y - src.m_y );
			float gd  = sqrt( dx * dx + dy * dy );
			float t   = gd / speed;
			float px  = loc.m_x + vel.m_x * t, py = loc.m_y + vel.m_y * t, pz = loc.m_z + vel.m_z * t + 0.5f * grav * t * t;
			float ndx = px - static_cast<float>( src.m_x ), ndy = py - static_cast<float>( src.m_y ), ndz = pz - static_cast<float>( src.m_z );
			float nd  = sqrt( ndx * ndx + ndy * ndy + ndz * ndz );
			t = nd / speed;
			loc.m_x += vel.m_x * t; loc.m_y += vel.m_y * t;
			loc.m_z += vel.m_z * t - ( 0.5f * grav * t * t );
		}

	public:
		sdk::a_fort_player_pawn_athena* m_local_pawn     = nullptr;
		sdk::a_fort_weapon*             m_local_weapon   = nullptr;
		sdk::a_player_controller*       m_pc             = nullptr;
		sdk::fvector2d                  m_screen_center{};
		double                          m_aimbot_fov     = 80.0;
		target_info                     m_target{};
		double                          m_best_score     = DBL_MAX;
		bool                            m_positive_curve = true;
	};
}
