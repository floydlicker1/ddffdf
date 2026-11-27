#pragma once
#include <intrin.h>

namespace validate {
	inline bool ptr( uintptr_t pointer ) {
		if ( pointer < 0x10000 )
			return false;

		if ( pointer > 0x7FFFFFFFFFFF )
			return false;

		if ( pointer <= 0xFFFFFFFF )
			return false;

		if ( pointer < 0x0000010000000000ULL )
			return false;

		if ( pointer & 0xFFFF000000000000ULL )
			return false;

		__try {
			auto val = *reinterpret_cast<std::uint8_t*>( pointer );
			_mm_mfence( );
			( void )val;
			_mm_mfence( );
			return true;
		}
		__except ( 1 ) {
			return false;
		}
	}

	inline bool ptr( const void* pointer ) {
		return ptr( reinterpret_cast<uintptr_t>( pointer ) );
	}
}
