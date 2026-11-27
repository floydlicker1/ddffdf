#pragma once

namespace game {
	void( *draw_transition_original )( sdk::u_game_viewport_client*, sdk::u_canvas* ) = nullptr;

	static sdk::u_canvas* g_debug_canvas = nullptr;
	static targeting::c_targeting g_targeting{};

	void draw_transition( sdk::u_game_viewport_client* viewport_client, sdk::u_canvas* canvas ) {
		if ( !canvas ) {
			if ( !g_debug_canvas ) {
				auto s = encrypt( L"/Engine/Transient.DebugCanvasObject" );
				g_debug_canvas = sdk::u_object::find_object<sdk::u_canvas*>( s.decrypt() );
				s.clear();
			}
			canvas = g_debug_canvas;
		}

		if ( !canvas ) {
			draw_transition_original( viewport_client, canvas );
			return;
		}

		static drawing::c_framework fw;
		static bool fw_ready = false;
		static exploits::c_chams chams;

		if ( !fw_ready ) {
			if ( !fw.setup( canvas ) ) {
				draw_transition_original( viewport_client, canvas );
				return;
			}
			fw_ready = true;
		} else {
			fw.m_canvas        = canvas;
			fw.m_screen_size   = sdk::fvector2d( canvas->clip_x(), canvas->clip_y() );
			fw.m_screen_center = sdk::fvector2d( fw.m_screen_size.m_x * 0.5, fw.m_screen_size.m_y * 0.5 );
		}

		auto world = viewport_client ? viewport_client->world() : nullptr;
		if ( !world ) { draw_transition_original( viewport_client, canvas ); return; }

		auto game_instance = world->game_instance();
		if ( !game_instance ) { draw_transition_original( viewport_client, canvas ); return; }

		auto local_player = game_instance->get_local_player();
		if ( !local_player ) { draw_transition_original( viewport_client, canvas ); return; }

		auto pc = local_player->player_controller();
		if ( !pc ) { draw_transition_original( viewport_client, canvas ); return; }

		auto pawn = pc->acknowledged_pawn();

		if ( pawn ) {
			g_targeting.setup( pawn, pc, fw.m_screen_center );
			g_targeting.reset();
		}

		features::run( canvas, fw, g_targeting, chams );

		if ( pawn && settings::aimbot::enabled ) {
			g_targeting.handle_aimbot( fw );
			g_targeting.draw_visuals( fw );
		}

		static const wchar_t k_title[]     = L"Mynx Internal";
		static const wchar_t k_watermark[] = L"Mynx Internal";

		if ( settings::misc::show_watermark )
			fw.text( sdk::fstring( k_watermark ), sdk::fvector2d( 10.0, 10.0 ),
			         sdk::math::from_rgb( 170, 85, 235 ), 11.0, false, false, true );

		fw.draw_background();
		fw.draw_foreground();
		fw.clear_draw_list();

		fw.get_mouse_state( nullptr );

		if ( fw.is_gui_enabled( nullptr ) ) {
			static int menu_tab = 0;
			fw.render_menu( k_title, &menu_tab );
			fw.handle_scroll_input( nullptr );
			fw.draw_columns( menu_tab );

			fw.draw_background();
			fw.draw_foreground();
			fw.clear_draw_list();
		}

		draw_transition_original( viewport_client, canvas );
	}
}
