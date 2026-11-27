#pragma once
namespace game {
	void render_world_esp( sdk::a_actor* actor, sdk::u_canvas* canvas, drawing::backend::c_backend& backend ) {
		if ( !actor || !canvas ) return;

		if ( settings::world_esp::show_loot ) {
			auto pickup = reinterpret_cast<sdk::a_fort_pickup*>( actor );
			if ( !pickup ) return;
			
			// Check if it's a valid pickup before accessing members
			if ( !pickup->object_is_a( sdk::classes::g_fort_pickup ) ) return;

			auto item_entry = pickup->primary_pickup_item_entry();
			auto item_def = item_entry.item_definition;
			if ( !item_def ) return;

			// Validate root component exists
			auto root_component = pickup->root_component();
			if ( !root_component ) return;

			auto location = pickup->k2_get_actor_location();
			
			// Validate location is reasonable (not zero vector)
			if ( location.m_x == 0.0 && location.m_y == 0.0 && location.m_z == 0.0 ) return;
			
			float distance = location.distance_to( sdk::g_camera_location ) / 100.0f;
			if ( distance > settings::world_esp::loot_max_distance || distance < 1.0f ) return;

			sdk::fvector2d screen_pos;
			if ( !sdk::math::world_to_screen( location, &screen_pos, canvas ) ) return;
			if ( !sdk::math::in_screen( screen_pos, canvas ) ) return;

			// Use white color for now (rarity color crashes)
			// auto rarity = item_def->rarity();
			// auto color = sdk::math::get_rarity_color( rarity );
			sdk::flinear_color color = sdk::flinear_color{ 1.0f, 1.0f, 1.0f, 1.0f }; // White
			
			auto name = item_def->item_name().get();
			
			if ( name.c_str() ) {
				backend.add_text( 
					sdk::fvector2d( screen_pos.m_x, screen_pos.m_y - settings::world_esp::item_text_size ), 
					name, 
					color, 
					settings::world_esp::item_text_size, 
					true, false, true
				);

				wchar_t dist_text[32];
				swprintf_s( dist_text, L"[%.0fm]", distance );
				backend.add_text( 
					screen_pos, 
					sdk::fstring( dist_text ), 
					color, 
					settings::world_esp::item_text_size, 
					true, false, true
				);
			}
		}

		if ( settings::world_esp::show_chests || settings::world_esp::show_ammo ) {
			auto container = reinterpret_cast<sdk::a_building_container*>( actor );
			if ( !container ) return;
			
			// Check if it's a valid container before accessing members
			if ( !container->object_is_a( sdk::classes::g_container ) ) return;

			if ( container->b_already_searched() ) return;

			// Validate root component exists
			auto root_component = container->root_component();
			if ( !root_component ) return;

			auto location = container->k2_get_actor_location();
			
			// Validate location is reasonable (not zero vector)
			if ( location.m_x == 0.0 && location.m_y == 0.0 && location.m_z == 0.0 ) return;

			sdk::fvector2d screen_pos;
			if ( !sdk::math::world_to_screen( location, &screen_pos, canvas ) ) return;
			if ( !sdk::math::in_screen( screen_pos, canvas ) ) return;

			auto object_name = container->get_object_name();
			
			const wchar_t* display_name = nullptr;
			sdk::flinear_color color;
			float max_distance = 0;

			if ( settings::world_esp::show_chests && 
				 sdk::kismet::g_string_library->contains( object_name, encrypt( L"Tiered_Chest" ), true, false ) ) {
				display_name = L"Chest";
				color = sdk::flinear_color{ 1.0f, 0.64f, 0.0f, 1.0f }; // Orange
				max_distance = settings::world_esp::chest_max_distance;
			}
			else if ( settings::world_esp::show_ammo && 
					  sdk::kismet::g_string_library->contains( object_name, encrypt( L"Tiered_Ammo" ), true, false ) ) {
				display_name = L"Ammo";
				color = sdk::flinear_color{ 0.75f, 0.75f, 0.75f, 1.0f }; // Light gray
				max_distance = settings::world_esp::ammo_max_distance;
			}

			if ( display_name ) {
				float distance = location.distance_to( sdk::g_camera_location ) / 100.0f;
				if ( distance > max_distance || distance < 1.0f ) return;

				backend.add_text( 
					sdk::fvector2d( screen_pos.m_x, screen_pos.m_y - settings::world_esp::item_text_size ), 
					sdk::fstring( display_name ), 
					color, 
					settings::world_esp::item_text_size, 
					true, false, true
				);

				wchar_t dist_text[32];
				swprintf_s( dist_text, L"[%.0fm]", distance );
				backend.add_text( 
					screen_pos, 
					sdk::fstring( dist_text ), 
					color, 
					settings::world_esp::item_text_size, 
					true, false, true
				);
			}
		}
	}
}
