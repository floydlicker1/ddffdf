#include <impl/includes.h>

unsigned __stdcall entry_point( void* ) {
	auto game_base = pe::get_game_base();
	if ( !game_base ) return 0;

	sdk::init::init_libraries();
	if ( !sdk::kismet::g_math_library    ) return 0;
	if ( !sdk::kismet::g_string_library  ) return 0;
	if ( !sdk::kismet::g_system_library  ) return 0;
	if ( !sdk::kismet::g_fort_library    ) return 0;
	if ( !sdk::kismet::g_gameplay_statics) return 0;

	sdk::init::init_classes();
	if ( !sdk::classes::g_fort_player_pawn_athena ) return 0;

	sdk::init::init_keys();

	auto s = encrypt( L"/Engine/EngineFonts/Roboto.Roboto" );
	drawing::g_preloaded_font = sdk::u_object::find_object<sdk::u_font*>( s.decrypt() );
	s.clear();
	if ( !drawing::g_preloaded_font ) return 0;

	auto g_engine = sdk::u_engine::get_engine();
	if ( !g_engine ) return 0;

	auto game_viewport = g_engine->game_viewport();
	if ( !game_viewport ) return 0;

	static vmt::c_vmt vmt;
	if ( !vmt.setup( game_viewport, offsets::draw_transition ) ) return 0;

	if ( !vmt.create_hook( game::draw_transition, &game::draw_transition_original ) ) return 0;

	return 1;
}

volatile LONG g_initialized = 0;

extern "C" __declspec( dllexport ) BOOL APIENTRY DllMain( HMODULE module_base, DWORD ul_reason_for_call, LPVOID ) {
	if ( ul_reason_for_call == DLL_PROCESS_ATTACH ) {
		if ( InterlockedCompareExchange( &g_initialized, 1, 0 ) != 0 ) return TRUE;
		pe::g_module_base = reinterpret_cast<std::uintptr_t>( module_base );
		auto handle = _beginthreadex( 0, 0, entry_point, 0, 0, 0 );
		CloseHandle( reinterpret_cast<HANDLE>( handle ) );
	}
	return TRUE;
}
