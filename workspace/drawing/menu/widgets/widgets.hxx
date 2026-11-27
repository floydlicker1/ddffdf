#pragma once

namespace drawing {
	namespace widgets {
		class c_widgets : public c_scrollbar {
		public:
			void color_picker( sdk::fvector2d base_pos, sdk::flinear_color* col, bool* active, bool = true ) {
				sdk::fvector2d pos{ base_pos.m_x + 192, base_pos.m_y };
				const float bsz = 12.f;

				filled_rect( pos, { bsz, bsz }, *col, false );
				rect       ( pos, { bsz, bsz }, sdk::math::from_rgb( 60, 60, 60 ), 1.5f, false );

				if ( m_left_mouse_clicked ) {
					if ( is_hovered( pos, { bsz, bsz } ) ) { *active = !*active; m_click_consumed = true; }
					else if ( *active && !is_hovered( { pos.m_x + bsz + 6, pos.m_y }, { 300, 210 } ) ) *active = false;
				}

				if ( *active ) {
					float r = col->m_r, g = col->m_g, b = col->m_b;
					float mx = r > g ? ( r > b ? r : b ) : ( g > b ? g : b );
					float mn = r < g ? ( r < b ? r : b ) : ( g < b ? g : b );
					float delta = mx - mn;
					float hue = 0.f;
					if ( delta > 0.001f ) {
						if ( mx == r )      hue = (g - b) / delta / 6.f;
						else if ( mx == g ) hue = ((b - r) / delta + 2.f) / 6.f;
						else                hue = ((r - g) / delta + 4.f) / 6.f;
						if ( hue < 0.f ) hue += 1.f;
					}
					float sat = mx > 0.001f ? delta / mx : 0.f;
					float val = mx;

					float circ_x = 0.f, circ_y = 0.f;

					sdk::fvector2d pp{ pos.m_x + bsz + 6, pos.m_y };
					filled_rect( pp, { 300, 210 }, sdk::math::from_rgb( 21, 21, 21 ), true );
					rect       ( pp, { 300, 210 }, sdk::math::from_rgb( 60, 60, 60 ), 1.5f, true );
					filled_rect( pp, { 300, 2.5f }, sdk::math::from_rgb( 170, 85, 235 ), true );

					sdk::fvector2d sq{ pp.m_x + 10, pp.m_y + 12 };
					sdk::fvector2d sq_sz{ 280, 160 };
					const float cell = 10.f; const int cols = 28, rows = 16;
					sdk::fvector2d cp = sq;
					for ( int row = 0; row < rows; row++ ) {
						for ( int c2 = 0; c2 < cols; c2++ ) {
							filled_rect( cp, { cell, cell }, hsv_rgb( hue, (float)c2 / ( cols - 1 ), 1.f - (float)row / ( rows - 1 ) ), true );
							cp.m_x += cell;
						}
						cp.m_x = sq.m_x; cp.m_y += cell;
					}

					circ_x = sq.m_x + sat * sq_sz.m_x;
					circ_y = sq.m_y + ( 1.f - val ) * sq_sz.m_y;

					sdk::fvector2d slp{ pp.m_x + 10, pp.m_y + 182 };
					sdk::fvector2d slsz{ 280, 20 };
					for ( float x = 0; x < slsz.m_x; x++ )
						line( { slp.m_x + x, slp.m_y }, { slp.m_x + x, slp.m_y + slsz.m_y }, hue_color( x / slsz.m_x ), 1.f, true );
					rect( slp, slsz, sdk::math::from_rgb( 60, 60, 60 ), 1.5f, true );

					float hx = slp.m_x + hue * slsz.m_x;
					circle( { hx, slp.m_y + slsz.m_y * 0.5f }, sdk::math::from_rgb( 48, 48, 48 ),   6.0, 32, 1.f, false, true );
					circle( { hx, slp.m_y + slsz.m_y * 0.5f }, sdk::math::from_rgb( 255, 255, 255 ), 5.0, 32, 1.f, false, true );

					if ( m_left_mouse_down ) {
						if ( is_hovered( slp, slsz ) ) {
							hue = static_cast<float>( ( m_mouse_position.m_x - slp.m_x ) / slsz.m_x );
							hue = hue < 0.f ? 0.f : hue > 1.f ? 1.f : hue;
							*col = hsv_rgb( hue, sat, val );
						} else if ( is_hovered( sq, sq_sz ) ) {
							circ_x = static_cast<float>( m_mouse_position.m_x );
							circ_y = static_cast<float>( m_mouse_position.m_y );
							float s2 = static_cast<float>( ( m_mouse_position.m_x - sq.m_x ) / sq_sz.m_x );
							float v2 = 1.f - static_cast<float>( ( m_mouse_position.m_y - sq.m_y ) / sq_sz.m_y );
							s2 = s2 < 0 ? 0 : s2 > 1 ? 1 : s2;
							v2 = v2 < 0 ? 0 : v2 > 1 ? 1 : v2;
							*col = hsv_rgb( hue, s2, v2 );
						}
					}

					circle( { circ_x, circ_y }, sdk::math::from_rgb( 255, 255, 255 ), 5.0, 32, 1.f, false, true );
				}
			}

			void toggle_box( const wchar_t* label, sdk::fvector2d pos, bool* val, bool fg = false ) {
				const float bsz = 16.f, tpad = 24.f;
				filled_rect( pos, { bsz, bsz }, sdk::math::from_rgb( 30, 30, 30 ), fg );
				rect( pos, { bsz, bsz }, sdk::math::from_rgb( 60, 60, 60 ), 1.f, fg );
				if ( *val )
					gradient_rect( { pos.m_x + 2, pos.m_y + 2 }, { bsz - 4, bsz - 4 },
					               sdk::math::from_rgb( 101, 51, 141 ), sdk::math::from_rgb( 170, 85, 235 ), 1.f, fg );
				text( sdk::fstring( label ), { pos.m_x + tpad, pos.m_y + bsz * 0.5f - 2 },
				      sdk::math::from_rgb( 150, 150, 150 ), 10.0, false, true, false, fg );
				if ( !m_click_consumed && is_hovered( pos, { bsz + tpad + 50, bsz } ) && m_left_mouse_clicked ) {
					*val = !*val;
					m_click_consumed = true;
				}
			}

			void slider( const wchar_t* label, sdk::fvector2d pos, float* val, float mn, float mx,
			             float width = 180.f, bool fg = false, bool show_m = false ) {
				static bool   dragging = false;
				static float* target   = nullptr;
				const float h = 6.f, lsp = 20.f;

				text( sdk::fstring( label ), pos, sdk::math::from_rgb( 150, 150, 150 ), 10.0, false, false, false, false );
				pos.m_y += lsp;

				filled_rect( pos, { width, h }, sdk::math::from_rgb( 41, 41, 41 ), fg );
				rect       ( pos, { width, h }, sdk::math::from_rgb( 60, 60, 60 ), 1.f, fg );

				float fw = ( ( *val - mn ) / ( mx - mn ) ) * width;
				gradient_rect( pos, { fw, h }, sdk::math::from_rgb( 101, 51, 141 ), sdk::math::from_rgb( 170, 85, 235 ), 1.f, fg );

				if ( !m_click_consumed && m_left_mouse_clicked && is_hovered( pos, { width + 3.f, h + 3.f } ) ) {
					dragging = true; target = val; m_click_consumed = true;
				}
				if ( dragging && target == val ) {
					if ( !m_left_mouse_down ) { dragging = false; target = nullptr; }
					else {
						float pct = static_cast<float>( ( m_mouse_position.m_x - pos.m_x ) / width );
						pct = pct < 0 ? 0 : pct > 1 ? 1 : pct;
						*val = mn + ( mx - mn ) * pct;
					}
				}

				wchar_t buf[32];
				if ( show_m ) swprintf_s( buf, L"%.0f m", *val );
				else          swprintf_s( buf, L"%.1f",   *val );
				text( sdk::fstring( buf ), { pos.m_x + fw - 15.f, pos.m_y }, sdk::math::from_rgb( 140, 140, 140 ), 10.0, true, true, true, false );
			}

			void slider( const wchar_t* label, sdk::fvector2d pos, int* val, int mn, int mx,
			             float width = 180.f, bool fg = false ) {
				static bool dragging_i = false;
				static int* target_i   = nullptr;
				const float h = 6.f, lsp = 20.f;

				text( sdk::fstring( label ), pos, sdk::math::from_rgb( 150, 150, 150 ), 10.0, false, false, false, false );
				pos.m_y += lsp;

				filled_rect( pos, { width, h }, sdk::math::from_rgb( 41, 41, 41 ), fg );
				rect       ( pos, { width, h }, sdk::math::from_rgb( 60, 60, 60 ), 1.f, fg );

				float fw = ( static_cast<float>( *val - mn ) / static_cast<float>( mx - mn ) ) * width;
				gradient_rect( pos, { fw, h }, sdk::math::from_rgb( 101, 51, 141 ), sdk::math::from_rgb( 170, 85, 235 ), 1.f, fg );

				if ( !m_click_consumed && m_left_mouse_clicked && is_hovered( pos, { width + 3.f, h + 3.f } ) ) {
					dragging_i = true; target_i = val; m_click_consumed = true;
				}
				if ( dragging_i && target_i == val ) {
					if ( !m_left_mouse_down ) { dragging_i = false; target_i = nullptr; }
					else {
						float pct = static_cast<float>( ( m_mouse_position.m_x - pos.m_x ) / width );
						pct = pct < 0.f ? 0.f : pct > 1.f ? 1.f : pct;
						*val = mn + static_cast<int>( ( mx - mn ) * pct + 0.5f );
					}
				}

				wchar_t buf[32];
				swprintf_s( buf, L"%d m", *val );
				text( sdk::fstring( buf ), { pos.m_x + fw - 15.f, pos.m_y }, sdk::math::from_rgb( 140, 140, 140 ), 10.0, true, true, true, false );
			}

			void combo_box( const wchar_t* label, sdk::fvector2d pos, int* cur,
			                const sdk::fstring* items, int item_count, bool = true ) {
				static bool  open   = false;
				static int*  active = nullptr;
				const float bw = 165.f, bh = 22.f, tpad = 14.f;

				filled_rect( pos, { bw, bh }, sdk::math::from_rgb( 41, 41, 41 ), false );
				rect       ( pos, { bw, bh }, sdk::math::from_rgb( 60, 60, 60 ), 1.f, false );

				if ( *cur >= 0 && *cur < item_count ) {
					text( sdk::fstring( label ), { pos.m_x + 9, pos.m_y + bh * 0.5f - 1 },
					      sdk::math::from_rgb( 150, 150, 150 ), 10.0, false, true, false, false );

					if ( m_font && m_canvas ) {
						double scale = 10.0 * 0.1;
						sdk::fstring item_copy = items[*cur];
						sdk::fvector2d tsz = m_canvas->k2_text_size( m_font, item_copy, sdk::fvector2d( scale, scale ) );
						float text_w = static_cast<float>( tsz.m_x );
						float right_edge = pos.m_x + bw - 28.f;
						float start_x = right_edge - text_w;
						text( items[*cur], { start_x, pos.m_y + bh * 0.5f - 1 },
						      sdk::math::from_rgb( 170, 85, 235 ), 10.0, false, true, false, false );
					}
				}

				float ax = pos.m_x + bw - 20.f, ay = pos.m_y + bh * 0.5f - 2.f;
				line( { ax, ay },         { ax + 5, ay + 5 }, sdk::math::from_rgb( 140, 140, 140 ), 1.f, true );
				line( { ax + 5, ay + 5 }, { ax + 10, ay },   sdk::math::from_rgb( 140, 140, 140 ), 1.f, true );

				bool hov = is_hovered( pos, { bw, bh } );
				if ( !m_click_consumed && hov && m_left_mouse_clicked ) {
					open   = ( active == cur ) ? !open : true;
					active = cur;
					m_click_consumed = true;
				}

				if ( open && active == cur ) {
					float dh = item_count * bh;
					sdk::fvector2d dp{ pos.m_x, pos.m_y + bh };

					filled_rect( dp, { bw, dh + 2 }, sdk::math::from_rgb( 28, 28, 28 ), true );
					rect       ( dp, { bw, dh + 2 }, sdk::math::from_rgb( 170, 85, 235 ), 1.f, true );

					for ( int i = 0; i < item_count; i++ ) {
						sdk::fvector2d ip{ dp.m_x, dp.m_y + i * bh };
						if ( is_hovered( ip, { bw, bh } ) )
							filled_rect( ip, { bw, bh }, sdk::math::from_rgb( 55, 40, 75 ), true );
						text( items[i], { ip.m_x + tpad, ip.m_y + bh * 0.5f },
						      i == *cur ? sdk::math::from_rgb( 170, 85, 235 ) : sdk::math::from_rgb( 185, 185, 185 ),
						      10.0, false, true, false, true );
						if ( !m_click_consumed && is_hovered( ip, { bw, bh } ) && m_left_mouse_clicked ) {
							*cur = i; open = false; active = nullptr;
							m_click_consumed = true;
						}
					}

					if ( !m_click_consumed && m_left_mouse_clicked && !is_hovered( dp, { bw, dh } ) && !hov ) {
						open = false; active = nullptr;
						m_click_consumed = true;
					}
					m_click_consumed = true;
				}
			}
		};
	}
}
