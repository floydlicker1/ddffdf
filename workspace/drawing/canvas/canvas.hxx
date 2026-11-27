#pragma once

namespace drawing {
	namespace canvas {
		class c_canvas : public c_drawing {
		public:
			bool setup( sdk::u_canvas* canvas ) {
				if ( !canvas ) return false;

				m_canvas        = canvas;
				m_screen_size   = sdk::fvector2d( canvas->clip_x(), canvas->clip_y() );
				m_screen_center = sdk::fvector2d( m_screen_size.m_x * 0.5, m_screen_size.m_y * 0.5 );

				if ( !m_font ) m_font = g_preloaded_font;

				return m_font != nullptr;
			}

			bool project( sdk::fvector world, sdk::fvector2d* out ) {
				if ( !m_canvas || !out ) return false;
				auto r = m_canvas->k2_project( world );
				if ( r.m_z <= 0.0 ) {
					r.m_x = -r.m_x + m_screen_size.m_x;
					r.m_y = -r.m_y + m_screen_size.m_y;
				}
				if ( r.m_z > 0.0 ) *out = sdk::fvector2d( r.m_x, r.m_y );
				return r.m_z > 0.0 && in_screen( *out );
			}
		};
	}
}
