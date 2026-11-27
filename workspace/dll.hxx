#pragma once
#include <workspace/unreal/unreal.h>
#include <workspace/drawing/drawing.h>
#include <workspace/game/hooks/draw_transation.hxx>

namespace dll {
	bool g_initialized = false;

	bool initialize() {
		MessageBoxA(0, encrypt("Orelia initializing...").decrypt(), encrypt("Orelia").decrypt(), MB_ICONINFORMATION);
		
		MessageBoxA(0, encrypt("Finding VMT...").decrypt(), encrypt("Orelia").decrypt(), 0);
		
		auto g_engine = sdk::u_engine::get_engine();
		if (!g_engine) {
			MessageBoxA(0, encrypt("Failed to get engine").decrypt(), encrypt("Orelia Error").decrypt(), MB_ICONERROR);
			return false;
		}
		MessageBoxA(0, encrypt("Engine found!").decrypt(), encrypt("Orelia").decrypt(), 0);

		auto game_viewport = g_engine->game_viewport();
		if (!game_viewport) {
			MessageBoxA(0, encrypt("Failed to get viewport").decrypt(), encrypt("Orelia Error").decrypt(), MB_ICONERROR);
			return false;
		}
		MessageBoxA(0, encrypt("Viewport found!").decrypt(), encrypt("Orelia").decrypt(), 0);

		auto vtable = *(void***)game_viewport;
		if (!vtable) {
			MessageBoxA(0, encrypt("Failed to get vtable").decrypt(), encrypt("Orelia Error").decrypt(), MB_ICONERROR);
			return false;
		}
		MessageBoxA(0, encrypt("VTable found!").decrypt(), encrypt("Orelia").decrypt(), 0);

		if (!vmt::c_vmt::create_hook(game_viewport, &game::draw_transition, offsets::draw_transition, (void**)&game::draw_transition_original)) {
			MessageBoxA(0, encrypt("Failed to hook draw_transition").decrypt(), encrypt("Orelia Error").decrypt(), MB_ICONERROR);
			return false;
		}
		MessageBoxA(0, encrypt("Draw transition hooked!").decrypt(), encrypt("Orelia").decrypt(), 0);

		g_initialized = true;
		MessageBoxA(0, encrypt("Orelia initialized successfully!").decrypt(), encrypt("Orelia").decrypt(), MB_ICONINFORMATION);
		
		return true;
	}
}
