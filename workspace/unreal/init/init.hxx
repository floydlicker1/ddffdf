namespace sdk {
	namespace init {
		fkey create_key_binding( const wchar_t* key_name ) {
			return fkey{
				fname{
					kismet::g_string_library->conv_string_to_name( key_name )
				},
				0
			};
		}

		void init_libraries( ) {
			auto game_base = pe::get_game_base();
			if (!game_base) return;

			functions::static_find_object = game_base + offsets::static_find_object_rva;
			functions::process_event = game_base + offsets::process_event_rva;

			if ( !functions::static_find_object || !functions::process_event ) return;

			auto math_lib_name = encrypt( L"Engine.Default__KismetMathLibrary" );
			kismet::g_math_library = u_object::find_object<u_kismet_math_library*>( math_lib_name.decrypt() );
			math_lib_name.clear();
			if ( !kismet::g_math_library ) return;

			auto string_lib_name = encrypt( L"Engine.Default__KismetStringLibrary" );
			kismet::g_string_library = u_object::find_object<u_kismet_string_library*>( string_lib_name.decrypt() );
			string_lib_name.clear();
			if ( !kismet::g_string_library ) return;

			auto system_lib_name = encrypt( L"Engine.Default__KismetSystemLibrary" );
			kismet::g_system_library = u_object::find_object<u_kismet_system_library*>( system_lib_name.decrypt() );
			system_lib_name.clear();
			if ( !kismet::g_system_library ) return;

			auto fort_lib_name = encrypt( L"FortniteGame.Default__FortKismetLibrary" );
			kismet::g_fort_library = u_object::find_object<u_fort_kismet_library*>( fort_lib_name.decrypt() );
			fort_lib_name.clear();
			if ( !kismet::g_fort_library ) return;

			auto gameplay_statics_name = encrypt( L"Engine.Default__GameplayStatics" );
			kismet::g_gameplay_statics = u_object::find_object<u_gameplay_statics*>( gameplay_statics_name.decrypt() );
			gameplay_statics_name.clear();
		}

		void init_classes( ) {
			auto fort_pawn = encrypt( L"FortniteGame.FortPlayerPawnAthena" );
			classes::g_fort_player_pawn_athena = u_object::find_object<u_class*>( fort_pawn.decrypt() );
			fort_pawn.clear();

			auto pickup_str = encrypt( L"FortniteGame.FortPickupAthena" );
			classes::g_fort_pickup = u_object::find_object<u_class*>( pickup_str.decrypt() );
			pickup_str.clear();
			if ( !classes::g_fort_pickup ) {
				auto s2 = encrypt( L"FortniteGame.FortPickup" );
				classes::g_fort_pickup = u_object::find_object<u_class*>( s2.decrypt() );
				s2.clear();
			}

			auto container_str = encrypt( L"FortniteGame.BuildingContainer" );
			classes::g_container = u_object::find_object<u_class*>( container_str.decrypt() );
			container_str.clear();

			auto weakspot_str = encrypt( L"FortniteGame.BuildingWeakspot" );
			classes::g_weakspot = u_object::find_object<u_class*>( weakspot_str.decrypt() );
			weakspot_str.clear();

			auto vehicle_str = encrypt( L"FortniteGame.FortAthenaVehicle" );
			classes::g_vehicle = u_object::find_object<u_class*>( vehicle_str.decrypt() );
			vehicle_str.clear();
		}

		void init_keys( ) {
			keys::g_insert           = create_key_binding( L"Insert" );
			keys::g_left_mouse       = create_key_binding( L"LeftMouseButton" );
			keys::g_right_mouse      = create_key_binding( L"RightMouseButton" );
			keys::g_mouse_wheel_axis = create_key_binding( L"MouseWheelAxis" );
			keys::g_right_shift      = create_key_binding( L"RightShift" );
			keys::g_left_shift       = create_key_binding( L"LeftShift" );
			keys::g_left_alt         = create_key_binding( L"LeftAlt" );
			keys::g_thumb_mouse      = create_key_binding( L"ThumbMouseButton" );
			keys::g_thumb_mouse2     = create_key_binding( L"ThumbMouseButton2" );
		}
	}
}
