#pragma once

namespace game {
	namespace world {

		static sdk::a_actor*  g_best_ws_actor = nullptr;
		static sdk::fvector2d g_best_ws_screen{};
		static double         g_best_ws_dist  = DBL_MAX;

		void reset_frame( ) {
			g_best_ws_actor  = nullptr;
			g_best_ws_screen = {};
			g_best_ws_dist   = DBL_MAX;
		}

		void run_loot( sdk::u_world* world, sdk::fvector camera_loc, drawing::c_framework& fw ) {
			if ( !settings::world::loot_esp || !sdk::classes::g_fort_pickup ) return;

			auto pickups = world->get_actors_of_class<sdk::a_fort_pickup*>( sdk::classes::g_fort_pickup );
			for ( int i = 0; i < pickups.size(); i++ ) {
				auto pickup = pickups[i];
				if ( !pickup || !validate::ptr( pickup ) ) continue;

				auto loc = pickup->k2_get_actor_location();
				sdk::fvector2d scr{};
				if ( !fw.project( loc, &scr ) ) continue;

				float dist = static_cast<float>( loc.distance_to( camera_loc ) ) / 100.f;
				if ( dist > settings::world::loot_distance ) continue;

				auto def = pickup->get_primary_item_definition();
				if ( !def ) continue;

				auto fort_def = reinterpret_cast<sdk::u_fort_item_definition*>( def );
				auto rarity   = fort_def->get_rarity();

				if ( settings::world::loot_tier > 0 && static_cast<int>( rarity ) < settings::world::loot_tier ) continue;

				auto col        = sdk::math::get_rarity_color( rarity );
				auto name_ftext = def->item_name();
				if ( !name_ftext.m_data ) continue;

				auto name_ft = name_ftext.get();
				if ( !name_ft.c_str() ) continue;

				wchar_t buf[64];
				swprintf_s( buf, L"%.0fm", dist );
				auto label = sdk::kismet::g_string_library->concat_str_str(
					sdk::kismet::g_string_library->concat_str_str(
						sdk::kismet::g_string_library->concat_str_str( name_ft.c_str(), L" [" ),
						sdk::fstring( buf ) ), L"]" );
				fw.text( label, scr, col, 8.0, true, true, true );
			}
		}

		void run_chests( sdk::u_world* world, sdk::fvector camera_loc, drawing::c_framework& fw, exploits::c_chams& chams ) {
			if ( ( !settings::world::chest_esp && !settings::world::chest_chams ) || !sdk::classes::g_container ) return;

			auto containers = world->get_actors_of_class<sdk::a_building_container*>( sdk::classes::g_container );
			for ( int i = 0; i < containers.size(); i++ ) {
				auto container = containers[i];
				if ( !container || !validate::ptr( container ) ) continue;
				if ( container->b_already_searched() ) continue;

				auto loc = container->k2_get_actor_location();
				sdk::fvector2d scr{};
				if ( !fw.project( loc, &scr ) ) continue;

				float dist = static_cast<float>( loc.distance_to( camera_loc ) ) / 100.f;
				if ( dist > settings::world::chest_distance ) continue;

				auto obj = container->get_object_name();
				if ( !obj.c_str() || !validate::ptr( obj.c_str() ) ) continue;

				sdk::flinear_color col{ 0.922f, 0.396f, 0.161f, 1.f };
				sdk::fstring lbl;

				if ( sdk::kismet::g_string_library->contains( obj, L"Tiered_Chest", true, false ) ) {
					lbl = L"Chest [";
				}
				else if ( settings::world::chest_safe && sdk::kismet::g_string_library->contains( obj, L"Tiered_Safe", true, false ) ) {
					lbl = L"Safe ["; col = { 0.38f, 0.38f, 0.52f, 1.f };
				}
				else if ( settings::world::chest_ammo && sdk::kismet::g_string_library->contains( obj, L"Tiered_Ammo", true, false ) ) {
					lbl = L"Ammo Box ["; col = { 0.15f, 0.47f, 0.16f, 1.f };
				}
				else continue;

				if ( settings::world::chest_chams ) {
					auto mesh = container->static_mesh_component();
					if ( mesh ) chams.apply_container( mesh );
				}

				if ( settings::world::chest_esp ) {
					wchar_t buf[16];
					swprintf_s( buf, L"%.0f", dist );
					lbl = sdk::kismet::g_string_library->concat_str_str(
						sdk::kismet::g_string_library->concat_str_str( lbl, sdk::fstring( buf ) ), L"m]" );
					fw.text( lbl, scr, col, 8.0, true, true, true );
				}
			}
		}

		void run_weakspots( sdk::u_world* world, sdk::fvector camera_loc, drawing::c_framework& fw ) {
			if ( !settings::world::weakspot_esp || !sdk::classes::g_weakspot ) return;

			auto weakspots = world->get_actors_of_class<sdk::a_building_weakspot*>( sdk::classes::g_weakspot );
			for ( int i = 0; i < weakspots.size(); i++ ) {
				auto ws = weakspots[i];
				if ( !ws || !validate::ptr( ws ) ) continue;
				if ( ws->b_hit() || !ws->b_active() ) continue;

				auto loc = ws->k2_get_actor_location();
				sdk::fvector2d scr{};
				if ( !fw.project( loc, &scr ) ) continue;

				float dist = static_cast<float>( loc.distance_to( camera_loc ) ) / 100.f;
				if ( dist > settings::world::weakspot_distance ) continue;

				fw.text( sdk::fstring( L"WS" ), scr, settings::world::weakspot_color, 8.0, true, true, true );

				double cd = scr.distance_to( fw.get_screen_center() );
				if ( cd < g_best_ws_dist ) {
					g_best_ws_dist   = cd;
					g_best_ws_screen = scr;
					g_best_ws_actor  = reinterpret_cast<sdk::a_actor*>( ws );
				}
			}
		}

		void run_vehicles( sdk::u_world* world, sdk::fvector camera_loc, drawing::c_framework& fw, exploits::c_chams& chams ) {
			if ( ( !settings::world::vehicle_esp && !settings::world::vehicle_chams ) || !sdk::classes::g_vehicle ) return;

			auto vehicles = world->get_actors_of_class<sdk::a_fort_athena_vehicle*>( sdk::classes::g_vehicle );
			for ( int i = 0; i < vehicles.size(); i++ ) {
				auto veh = vehicles[i];
				if ( !veh || !validate::ptr( veh ) ) continue;
				if ( !veh->can_contain_players() || veh->has_driver() ) continue;

				auto loc = veh->k2_get_actor_location();
				sdk::fvector2d scr{};
				if ( !fw.project( loc, &scr ) ) continue;

				float dist = static_cast<float>( loc.distance_to( camera_loc ) ) / 100.f;
				if ( dist > settings::world::vehicle_distance ) continue;

				chams.apply_vehicle( veh );

				wchar_t buf[64];
				swprintf_s( buf, L"Vehicle [%.0fm]", dist );
				fw.text( sdk::fstring( buf ), scr, settings::world::vehicle_color, 8.0, true, true, true );
			}
		}

		void run( sdk::u_world* world, sdk::fvector camera_loc, drawing::c_framework& fw, exploits::c_chams& chams ) {
			if ( !settings::world::enabled ) return;

			run_loot(      world, camera_loc, fw );
			run_chests(    world, camera_loc, fw, chams );
			run_weakspots( world, camera_loc, fw );
			run_vehicles(  world, camera_loc, fw, chams );
		}

		void finish_frame( drawing::c_framework& fw, targeting::c_targeting& targeting ) {
			if ( !settings::world::weakspot_esp || !settings::world::weakspot_aim || !g_best_ws_actor ) return;

			if ( settings::aimbot::target_line )
				fw.line( g_best_ws_screen, fw.get_screen_center(), settings::world::weakspot_color, 1.f, true );

			if ( ( GetAsyncKeyState( VK_LBUTTON ) & 0x8000 ) != 0 ) {
				auto aim_loc = g_best_ws_actor->k2_get_actor_location();
				sdk::fvector2d aim_pos{};
				fw.project( aim_loc, &aim_pos );

				float dx = static_cast<float>( aim_pos.m_x - fw.get_screen_center().m_x );
				float dy = static_cast<float>( aim_pos.m_y - fw.get_screen_center().m_y );
				float s  = settings::world::weakspot_smoothing * 2.f + 3.f;
				dx /= s; dy /= s;
				if ( dx > 0.24f && dx < 1.f ) dx = 1.f; else if ( dx < -0.24f && dx > -1.f ) dx = -1.f;
				if ( dy > 0.24f && dy < 1.f ) dy = 1.f; else if ( dy < -0.24f && dy > -1.f ) dy = -1.f;

				sdk::fvector2d np{ fw.get_screen_center().m_x + dx, fw.get_screen_center().m_y + dy };
				sdk::fvector wl{}, wd{};
				sdk::frotator rot{};
				auto smoothed = aim_loc;
				if ( targeting.m_pc->deproject_screen_position_to_world( np, &wl, &wd ) ) {
					double d = aim_loc.distance_to( sdk::g_camera_location );
					smoothed = { wl.m_x + wd.m_x * d, wl.m_y + wd.m_y * d, wl.m_z + wd.m_z * d };
				}
				if ( targeting.get_aim_rotation( smoothed, &rot ) )
					targeting.move_mouse( rot );
			}
		}
	}
}
