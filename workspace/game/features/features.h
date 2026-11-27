#pragma once
#include <workspace/game/features/exploits/chams.hxx>
#include <workspace/game/features/players/players.hxx>
#include <workspace/game/features/world/world.hxx>

namespace features {
	void run( sdk::u_canvas* canvas, drawing::c_framework& fw, targeting::c_targeting& targeting, exploits::c_chams& chams ) {
		auto engine = sdk::u_engine::get_engine();
		if ( !engine ) return;

		auto viewport = engine->game_viewport();
		if ( !viewport ) return;

		auto world = viewport->world();
		if ( !world ) return;

		auto game_state = world->game_state();
		if ( !game_state ) return;

		auto game_instance = world->game_instance();
		if ( !game_instance ) return;

		auto local_player = game_instance->get_local_player();
		if ( !local_player ) return;

		auto pc = local_player->player_controller();
		if ( !pc ) return;

		auto cached = *reinterpret_cast<sdk::tarray<sdk::world_cached_view_info>*>(
			reinterpret_cast<uintptr_t>( world ) + offsets::cached_view_info
		);
		if ( !cached.m_data || cached.m_num_elements <= 0 ) return;

		auto& vi  = cached[0];
		auto& mat = vi.view_to_world;
		sdk::g_camera_location = { mat.m[3][0], mat.m[3][1], mat.m[3][2] };
		sdk::g_camera_rotation = {
			asin(  mat.m[2][2] )              * ( 180.0 / 3.14159265359 ),
			atan2( mat.m[2][1], mat.m[2][0] ) * ( 180.0 / 3.14159265359 ),
			0.0
		};
		sdk::g_field_of_view = 2.f * atan( 1.0 / vi.projection_matrix.m[0][0] )
		                           * ( 180.f / 3.14159265359f );

		auto pawn = pc->acknowledged_pawn();
		if ( !pawn ) return;

		{
			auto local_weapon = pawn->current_weapon();
			if ( local_weapon )
				chams.apply_local_weapon( local_weapon );
			chams.apply_self( pawn );
		}

		game::world::reset_frame();
		game::world::run( world, sdk::g_camera_location, fw, chams );

		auto player_array = game_state->player_array();
		for ( int i = 0; i < player_array.size(); i++ ) {
			auto ps = player_array[i];
			if ( !ps || !validate::ptr( ps ) ) continue;

			auto player = ps->pawn_private();
			if ( !player || !validate::ptr( player ) ) continue;
			if ( player == pawn ) continue;
			if ( player->is_dead() ) continue;

			chams.apply( player, pawn );

			auto current_weapon = player->current_weapon();
			if ( current_weapon )
				chams.apply_enemy_weapon( current_weapon );

			sdk::fvector2d head_scr{};
			auto mesh = player->mesh();
			if ( mesh && validate::ptr( mesh ) ) {
				auto head_loc = mesh->get_bone_location( L"head" );
				fw.project( head_loc, &head_scr );
			}

			if ( settings::aimbot::enabled )
				targeting.process_actor( player, head_scr );

			if ( settings::visuals::enabled )
				game::render_player_esp( player, pawn, canvas, fw, head_scr );
		}

		game::world::finish_frame( fw, targeting );
	}
}
