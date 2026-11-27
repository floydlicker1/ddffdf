#pragma once

namespace drawing {
	namespace widgets {
		class c_scrollbar : public gui::c_gui {
		public:
			bool is_pos_visible( bool left, sdk::fvector2d pos ) {
				const scroll_info& ch = pick( left, pos.m_y );
				if ( !ch.initialized ) return true;
				float ry = static_cast<float>( pos.m_y - ch.window_pos.m_y );
				return ry >= 0.f && ry <= ch.window_size.m_y &&
				       ry + ch.scroll_value[ch.current_tab] >= 0.f &&
				       ry + ch.scroll_value[ch.current_tab] <= ch.current_content_height;
			}

			sdk::fvector2d scroll_adjusted( bool left, sdk::fvector2d pos ) {
				scroll_info& ch = pick_mut( left, pos.m_y );
				if ( !ch.initialized ) return pos;
				float ry = static_cast<float>( pos.m_y ) - static_cast<float>( ch.window_pos.m_y );
				ch.current_content_height = ch.current_content_height > ry ? ch.current_content_height : ry;
				return { pos.m_x, pos.m_y - ch.scroll_value[ch.current_tab] };
			}

			void begin_scroll_area( bool left, sdk::fvector2d pos, sdk::fvector2d sz, int tab, const wchar_t* hdr = nullptr ) {
				scroll_info& ch   = pick_mut( left, pos.m_y );
				ch.window_pos            = pos;
				ch.window_size           = sz;
				ch.initialized           = true;
				ch.header                = hdr;
				ch.current_content_height = 0.f;
				ch.current_tab           = tab;
				filled_rect( pos, sz, sdk::math::from_rgb( 25, 25, 25 ) );
				rect       ( pos, sz, sdk::math::from_rgb( 48, 48, 48 ), 1.f );
				if ( hdr ) text( hdr, { pos.m_x + 10, pos.m_y }, sdk::math::from_rgb( 140, 140, 140 ), 10.0, false, true, false );
			}

			void end_scroll_area( bool left ) {
				scroll_info& ch = pick_mut( left, m_mouse_position.m_y );
				if ( !ch.initialized ) return;
				if ( ch.current_content_height > ch.window_size.m_y ) {
					float pad   = 10.f, extra = 20.f;
					float sh    = ch.window_size.m_y / ( ch.current_content_height + pad + extra ) * ch.window_size.m_y;
					if ( sh > ch.window_size.m_y ) sh = ch.window_size.m_y;
					float mscr  = ch.current_content_height - ch.window_size.m_y + pad + extra;
					float ratio = ch.scroll_value[ch.current_tab] / mscr;
					ratio = ratio < 0.f ? 0.f : ratio > 1.f ? 1.f : ratio;
					sdk::fvector2d sp = {
						ch.window_pos.m_x + ch.window_size.m_x - m_scroll_bar_width,
						ch.window_pos.m_y + ratio * ( ch.window_size.m_y - sh )
					};
					filled_rect( { sp.m_x, ch.window_pos.m_y }, { m_scroll_bar_width, ch.window_size.m_y }, sdk::math::from_rgb( 45, 45, 45 ) );
					filled_rect( sp, { m_scroll_bar_width, sh },
					             ch.is_scrolling ? sdk::math::from_rgb( 170, 85, 235 ) : sdk::math::from_rgb( 65, 65, 65 ) );
					if ( is_hovered( sp, { m_scroll_bar_width, sh } ) && m_left_mouse_down ) ch.is_scrolling = true;
					if ( ch.is_scrolling ) {
						if ( !m_left_mouse_down ) {
							ch.is_scrolling = false;
						} else {
							float r = ( static_cast<float>( m_mouse_position.m_y ) - static_cast<float>( ch.window_pos.m_y ) ) / ch.window_size.m_y;
							ch.scroll_value[ch.current_tab] = r * mscr;
							if ( ch.scroll_value[ch.current_tab] < 0.f )   ch.scroll_value[ch.current_tab] = 0.f;
							if ( ch.scroll_value[ch.current_tab] > mscr )  ch.scroll_value[ch.current_tab] = mscr;
						}
					}
				}
				ch.initialized = false;
			}

			void handle_scroll_input( sdk::a_player_controller* ) {
				static short prev_wheel = 0;
				short cur_wheel = GetAsyncKeyState( VK_XBUTTON1 );
				float wheel = 0.f;

				POINT pt{};
				GetCursorPos( &pt );
				static POINT last_pt = pt;

				short wstate = GetKeyState( VK_XBUTTON1 );
				static short s_prev = 0;

				UINT msg = 0;
				MSG peek{};
				while ( PeekMessageA( &peek, nullptr, WM_MOUSEWHEEL, WM_MOUSEWHEEL, PM_REMOVE ) ) {
					short delta = GET_WHEEL_DELTA_WPARAM( peek.wParam );
					wheel += delta > 0 ? -25.f : 25.f;
				}

				auto handle = [&]( scroll_info& ch ) {
					if ( !ch.initialized ) return;
					if ( is_hovered( ch.window_pos, ch.window_size ) ) {
						float ms = ch.current_content_height - ch.window_size.m_y + 50.f;
						if ( ms > 0.f ) {
							ch.scroll_value[ch.current_tab] += wheel;
							if ( ch.scroll_value[ch.current_tab] < 0.f )  ch.scroll_value[ch.current_tab] = 0.f;
							if ( ch.scroll_value[ch.current_tab] > ms )   ch.scroll_value[ch.current_tab] = ms;
						}
					}
				};
				handle( m_left_child );
				handle( m_right_child );
				handle( m_bottom_child );
			}

		private:
			const scroll_info& pick( bool left, double y ) const {
				if ( left ) return m_left_child;
				return ( y > m_menu_position.m_y + m_menu_size.m_y * 0.5 ) ? m_bottom_child : m_right_child;
			}
			scroll_info& pick_mut( bool left, double y ) {
				if ( left ) return m_left_child;
				return ( y > m_menu_position.m_y + m_menu_size.m_y * 0.5 ) ? m_bottom_child : m_right_child;
			}
		};
	}
}
