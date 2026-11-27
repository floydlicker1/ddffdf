#pragma once

namespace drawing {
	namespace gui {

		template<typename T> static T clamp_f( T v, T lo, T hi ) { return v < lo ? lo : v > hi ? hi : v; }
		static float abs_f( float v )              { return v < 0.f ? -v : v; }
		static float fmod_f( float x, float y )    { return x - static_cast<int>( x / y ) * y; }

		class c_gui : public drawlist::c_drawlist {
		public:
			bool is_hovered( sdk::fvector2d pos, sdk::fvector2d sz ) {
				return m_mouse_position.m_x > pos.m_x &&
				       m_mouse_position.m_y > pos.m_y &&
				       m_mouse_position.m_x < pos.m_x + sz.m_x &&
				       m_mouse_position.m_y < pos.m_y + sz.m_y;
			}

			float tri_sign( sdk::fvector2d p1, sdk::fvector2d p2, sdk::fvector2d p3 ) {
				return static_cast<float>(
					( p1.m_x - p3.m_x ) * ( p2.m_y - p3.m_y ) -
					( p2.m_x - p3.m_x ) * ( p1.m_y - p3.m_y )
				);
			}

			bool in_triangle( sdk::fvector2d pt, sdk::fvector2d v1, sdk::fvector2d v2, sdk::fvector2d v3 ) {
				float d1 = tri_sign( pt, v1, v2 );
				float d2 = tri_sign( pt, v2, v3 );
				float d3 = tri_sign( pt, v3, v1 );
				bool neg = ( d1 < 0 ) || ( d2 < 0 ) || ( d3 < 0 );
				bool pos = ( d1 > 0 ) || ( d2 > 0 ) || ( d3 > 0 );
				return !( neg && pos );
			}

			void filled_triangle( sdk::fvector2d a, sdk::fvector2d b, sdk::fvector2d c, sdk::flinear_color col, bool fg = true ) {
				float mn_x = a.m_x < b.m_x ? ( a.m_x < c.m_x ? a.m_x : c.m_x ) : ( b.m_x < c.m_x ? b.m_x : c.m_x );
				float mx_x = a.m_x > b.m_x ? ( a.m_x > c.m_x ? a.m_x : c.m_x ) : ( b.m_x > c.m_x ? b.m_x : c.m_x );
				float mn_y = a.m_y < b.m_y ? ( a.m_y < c.m_y ? a.m_y : c.m_y ) : ( b.m_y < c.m_y ? b.m_y : c.m_y );
				float mx_y = a.m_y > b.m_y ? ( a.m_y > c.m_y ? a.m_y : c.m_y ) : ( b.m_y > c.m_y ? b.m_y : c.m_y );
				line( a, b, col, 1.f, fg );
				line( b, c, col, 1.f, fg );
				line( c, a, col, 1.f, fg );
				for ( float y = mn_y; y <= mx_y; y++ )
					for ( float x = mn_x; x <= mx_x; x++ )
						if ( in_triangle( { x, y }, a, b, c ) )
							line( { x, y }, { x + 1, y }, col, 1.f, fg );
			}

			sdk::flinear_color hue_color( float h ) {
				float t = h * 6.f;
				float x = 1.f - abs_f( fmod_f( t, 2.f ) - 1.f );
				if ( t < 1 ) return sdk::math::from_rgb( 255, x * 255, 0 );
				if ( t < 2 ) return sdk::math::from_rgb( x * 255, 255, 0 );
				if ( t < 3 ) return sdk::math::from_rgb( 0, 255, x * 255 );
				if ( t < 4 ) return sdk::math::from_rgb( 0, x * 255, 255 );
				if ( t < 5 ) return sdk::math::from_rgb( x * 255, 0, 255 );
				return sdk::math::from_rgb( 255, 0, x * 255 );
			}

			sdk::flinear_color hsv_rgb( float h, float s, float v ) {
				float c = v * s;
				float x = c * ( 1.f - abs_f( fmod_f( h * 6.f, 2.f ) - 1.f ) );
				float m = v - c;
				float r, g, b;
				if      ( h < 1.f / 6.f ) { r = c; g = x; b = 0; }
				else if ( h < 2.f / 6.f ) { r = x; g = c; b = 0; }
				else if ( h < 3.f / 6.f ) { r = 0; g = c; b = x; }
				else if ( h < 4.f / 6.f ) { r = 0; g = x; b = c; }
				else if ( h < 5.f / 6.f ) { r = x; g = 0; b = c; }
				else                      { r = c; g = 0; b = x; }
				return sdk::math::from_rgb( ( r + m ) * 255, ( g + m ) * 255, ( b + m ) * 255 );
			}

			struct color_set_t {
				sdk::flinear_color box, filled, skeleton, text, outline;
			};

			color_set_t determine_colors( bool visible, bool teammate, bool knocked ) {
				color_set_t r{
					visible ? settings::visuals::box_color       : settings::visuals::invis_box_color,
					settings::visuals::filled_color,
					visible ? settings::visuals::skeleton_color  : settings::visuals::invis_skeleton_color,
					visible ? settings::visuals::text_color      : settings::visuals::invis_text_color,
					settings::visuals::outline_color
				};
				if ( knocked ) {
					r.box = r.filled = r.skeleton = r.text = settings::visuals::knocked_color;
					r.outline = settings::visuals::outline_color;
				}
				if ( teammate ) {
					r.box = r.filled = r.skeleton = r.text = settings::visuals::team_color;
					r.outline = settings::visuals::outline_color;
				}
				return r;
			}
		};
	}
}
