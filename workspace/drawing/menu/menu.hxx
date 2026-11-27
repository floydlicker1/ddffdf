#pragma once

namespace drawing {
	namespace menu {
		class c_menu : public widgets::c_widgets {
		public:
			void get_mouse_state( sdk::a_player_controller* ) {
				POINT pt{};
				GetCursorPos( &pt );
				HWND hwnd = GetForegroundWindow();
				RECT wr{};
				GetClientRect( hwnd, &wr );
				int cw = wr.right  - wr.left;
				int ch = wr.bottom - wr.top;
				double sx = cw > 0 ? m_screen_size.m_x / cw : 1.0;
				double sy = ch > 0 ? m_screen_size.m_y / ch : 1.0;
				POINT cp = pt;
				ScreenToClient( hwnd, &cp );
				m_mouse_position     = sdk::fvector2d( cp.x * sx, cp.y * sy );

				static bool prev = false;
				bool cur         = ( GetAsyncKeyState( VK_LBUTTON ) & 0x8000 ) != 0;
				m_left_mouse_down    = cur;
				m_left_mouse_clicked = cur && !prev;
				prev                 = cur;
				m_right_mouse_down   = ( GetAsyncKeyState( VK_RBUTTON ) & 0x8000 ) != 0;
				m_click_consumed     = false;
			}

			bool is_gui_enabled( sdk::a_player_controller* ) {
				static bool prev = false;
				bool cur = ( GetAsyncKeyState( VK_INSERT ) & 0x8000 ) != 0;
				if ( cur && !prev ) m_is_gui_active = !m_is_gui_active;
				prev = cur;
				return m_is_gui_active;
			}

			void handle_scroll_input( sdk::a_player_controller* pc ) {
				c_scrollbar::handle_scroll_input( pc );
			}

			void render_menu( const wchar_t* title, int* tab ) {
				m_menu_size = { 520.0, 560.0 };

				static sdk::fvector2d click_pos{};
				m_window_hovered = is_hovered( { m_menu_position.m_x, m_menu_position.m_y - 5.0 }, { m_menu_size.m_x, 26.0 } );
				m_window_grabbed = m_window_hovered ? m_left_mouse_down : false;

				if ( m_window_grabbed ) {
					if ( !click_pos ) click_pos = { m_mouse_position.m_x - m_menu_position.m_x, m_mouse_position.m_y - m_menu_position.m_y };
					m_window_hovered = true;
				}
				if ( click_pos ) m_menu_position = { m_mouse_position.m_x - m_menu_size.m_x * 0.5, m_mouse_position.m_y - 13.0 };
				if ( !m_left_mouse_down ) click_pos = {};

				filled_rect( m_menu_position, m_menu_size, sdk::math::from_rgb( 18, 18, 18 ) );
				rect       ( m_menu_position, m_menu_size, sdk::math::from_rgb( 58, 58, 58 ), 1.5f );

				m_offset = { 7.0, 7.0 };
				float bcx = m_menu_position.m_x + m_menu_size.m_x * 0.5;
				text( sdk::fstring( title ), { bcx, m_menu_position.m_y + m_offset.m_y },
				      sdk::math::from_rgb( 170, 85, 235 ), 10.0, true, false, false );
				m_offset.m_y += 20.0;

				filled_rect(
					{ m_menu_position.m_x + m_offset.m_x, m_menu_position.m_y + m_offset.m_y },
					{ m_menu_size.m_x - m_offset.m_x * 2.0, 2.0 },
					sdk::math::from_rgb( 170, 85, 235 )
				);
				m_offset.m_y += 8.0;

				const wchar_t* tabs[] = { L"Aimbot", L"Visuals", L"World", L"Exploits", L"Misc" };
				const int   ntabs = 5;
				const float tw = ( m_menu_size.m_x - m_offset.m_x * 2.0 ) / ntabs;
				const float th = 28.f;
				for ( int i = 0; i < ntabs; i++ ) {
					sdk::fvector2d tp{ m_menu_position.m_x + m_offset.m_x + i * tw, m_menu_position.m_y + m_offset.m_y };
					filled_rect( tp, { tw, th }, *tab == i ? sdk::math::from_rgb( 35, 25, 45 ) : sdk::math::from_rgb( 28, 28, 28 ) );
					if ( *tab == i )
						filled_rect( { tp.m_x, tp.m_y + th - 2 }, { tw, 2 }, sdk::math::from_rgb( 170, 85, 235 ) );
					rect( tp, { tw, th }, sdk::math::from_rgb( 58, 58, 58 ), 1.f );
					text( sdk::fstring( tabs[i] ),
					      { tp.m_x + tw * 0.5f, tp.m_y + th * 0.5f - 2 },
					      *tab == i ? sdk::math::from_rgb( 190, 100, 255 ) : sdk::math::from_rgb( 120, 120, 120 ),
					      10.0, true, true, false );
					if ( !m_click_consumed && is_hovered( tp, { tw, th } ) && m_left_mouse_clicked ) {
						*tab = i;
						m_click_consumed = true;
					}
				}
				m_offset.m_x = 7.0;
				m_offset.m_y += th + 4.0;

				float cw = m_menu_size.m_x - m_offset.m_x * 2.0;
				float ch = m_menu_size.m_y - m_offset.m_y - 10.0;
				filled_rect( { m_menu_position.m_x + m_offset.m_x, m_menu_position.m_y + m_offset.m_y }, { cw, ch }, sdk::math::from_rgb( 22, 22, 22 ) );
				rect       ( { m_menu_position.m_x + m_offset.m_x, m_menu_position.m_y + m_offset.m_y }, { cw, ch }, sdk::math::from_rgb( 50, 50, 50 ), 1.f );
				m_offset.m_y += 12.0;
			}

			void draw_columns( int tab ) {
				const float pad   = 5.f;
				const float gap   = 4.f;
				const float inner = m_menu_size.m_x - m_offset.m_x * 2.f - pad * 2.f - gap;
				const float cw    = inner * 0.5f;

				sdk::fvector2d lp{ m_menu_position.m_x + m_offset.m_x + pad,           m_menu_position.m_y + m_offset.m_y };
				sdk::fvector2d ls{ cw, m_menu_size.m_y - m_offset.m_y - 18.0 };
				sdk::fvector2d rp{ m_menu_position.m_x + m_offset.m_x + pad + cw + gap, m_menu_position.m_y + m_offset.m_y };
				sdk::fvector2d rs{ cw, m_menu_size.m_y - m_offset.m_y - 18.0 };

				const float lx = m_offset.m_x + pad + 10.0f;
				const float rx = m_offset.m_x + pad + cw + gap + 10.0f;

				if ( tab == 0 ) {
					begin_scroll_area( true,  lp, ls, tab, L"Aimbot" );
					begin_scroll_area( false, rp, rs, tab, L"Settings" );

					float ly = 15.0, ry = 15.0;

					auto lpos = [&]( float dy = 0.f ) {
						return scroll_adjusted( true, { m_menu_position.m_x + lx, m_menu_position.m_y + m_offset.m_y + ly + dy } );
					};
					auto rpos = [&]( float dy = 0.f ) {
						return scroll_adjusted( false, { m_menu_position.m_x + rx + 14.0f, m_menu_position.m_y + m_offset.m_y + ry + dy } );
					};

					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Enable",          lpos(), &settings::aimbot::enabled );        ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) {
						toggle_box( L"Draw FOV", lpos(), &settings::aimbot::draw_fov );
						static bool fc = false;
						sdk::fvector2d fp = lpos(); fp.m_x += 17.f;
						color_picker( fp, &settings::aimbot::fov_color, &fc );
					} ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) {
						toggle_box( L"Target Line", lpos(), &settings::aimbot::target_line );
						static bool lc = false;
						sdk::fvector2d lcp = lpos(); lcp.m_x += 17.f;
						color_picker( lcp, &settings::aimbot::line_color, &lc );
					} ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Prediction",       lpos(), &settings::aimbot::prediction );     ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Sticky Target",    lpos(), &settings::aimbot::sticky );         ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Aim Curve",        lpos(), &settings::aimbot::curve );          ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Only Visible",     lpos(), &settings::aimbot::only_visible );   ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Ignore Downed",    lpos(), &settings::aimbot::ignore_dbno );    ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Ignore Teammates", lpos(), &settings::aimbot::ignore_teammates ); ly += 23.f;

					{
						auto p = scroll_adjusted( true, { m_menu_position.m_x + lx + 24.0f, m_menu_position.m_y + m_offset.m_y + ly } );
						if ( is_pos_visible( true, p ) ) {
							sdk::fstring keys[] = { L"RMB", L"LShift", L"LAlt", L"Mouse4", L"Mouse5" };
							combo_box( L"Keybind", p, &settings::aimbot::keybind, keys, 5 );
						}
					} ly += 27.f;

					{
						auto p = scroll_adjusted( true, { m_menu_position.m_x + lx + 24.0f, m_menu_position.m_y + m_offset.m_y + ly } );
						if ( is_pos_visible( true, p ) ) {
							sdk::fstring bones[] = { L"Head", L"Neck", L"Chest", L"Pelvis" };
							combo_box( L"Aim Bone", p, &settings::aimbot::aim_bone, bones, 4 );
						}
					} ly += 27.f;

					if ( is_pos_visible( false, rpos() ) ) slider( L"FOV Radius", rpos(), &settings::aimbot::fov_radius, 10.f, 250.f, 150.f ); ry += 35.f;
					if ( is_pos_visible( false, rpos() ) ) slider( L"Smoothing",  rpos(), &settings::aimbot::smoothing,  1.f,   25.f, 150.f ); ry += 35.f;

					end_scroll_area( true );
					end_scroll_area( false );
				}
				else if ( tab == 1 ) {
					begin_scroll_area( true,  lp, ls, tab, L"Players" );
					begin_scroll_area( false, rp, rs, tab, L"Settings" );

					float ly = 15.0, ry = 15.0;

					auto lpos = [&]( float dy = 0.f ) {
						return scroll_adjusted( true, { m_menu_position.m_x + lx, m_menu_position.m_y + m_offset.m_y + ly + dy } );
					};
					auto rpos = [&]( float dy = 0.f ) {
						return scroll_adjusted( false, { m_menu_position.m_x + rx + 14.0f, m_menu_position.m_y + m_offset.m_y + ry + dy } );
					};

					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Enable ESP",  lpos(), &settings::visuals::enabled );    ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) {
						toggle_box( L"Box ESP", lpos(), &settings::visuals::box_esp );
						static bool b = false; color_picker( lpos(), &settings::visuals::box_color, &b );
						static bool bi = false;
						sdk::fvector2d bp2 = lpos(); bp2.m_x += 17.0;
						color_picker( bp2, &settings::visuals::invis_box_color, &bi );
					} ly += 23.f;

					{
						auto p = scroll_adjusted( true, { m_menu_position.m_x + lx + 24, m_menu_position.m_y + m_offset.m_y + ly } );
						if ( is_pos_visible( true, p ) ) {
							sdk::fstring bo[] = { L"2D Box", L"Corner Box" };
							combo_box( L"Box Type", p, &settings::visuals::box_type, bo, 2 );
						}
					} ly += 27.f;

					if ( is_pos_visible( true, lpos() ) ) {
						toggle_box( L"Filled Box", lpos(), &settings::visuals::filled_box );
						static bool ff = false;
						sdk::fvector2d ffp = lpos(); ffp.m_x += 17.0;
						color_picker( ffp, &settings::visuals::filled_color, &ff );
					} ly += 23.f;

					if ( is_pos_visible( true, lpos() ) ) {
						toggle_box( L"Skeleton", lpos(), &settings::visuals::skeleton );
						static bool sk = false; color_picker( lpos(), &settings::visuals::skeleton_color, &sk );
						static bool ski = false;
						sdk::fvector2d sp2 = lpos(); sp2.m_x += 17.0;
						color_picker( sp2, &settings::visuals::invis_skeleton_color, &ski );
					} ly += 23.f;

					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Name ESP",  lpos(), &settings::visuals::name );          ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Distance",  lpos(), &settings::visuals::distance );      ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Platform",  lpos(), &settings::visuals::platform );      ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Teammates", lpos(), &settings::visuals::show_teammates ); ly += 23.f;

					if ( is_pos_visible( false, rpos() ) ) slider( L"Max Distance", rpos(), &settings::visuals::max_distance, 50.f, 500.f, 150.f, false, true ); ry += 35.f;

					end_scroll_area( true );
					end_scroll_area( false );
				}
				else if ( tab == 2 ) {
					begin_scroll_area( true,  lp, ls, tab, L"World" );
					begin_scroll_area( false, rp, rs, tab, L"Settings" );

					float ly = 15.0, ry = 15.0;
					auto lpos = [&]( float dy = 0.f ) {
						return scroll_adjusted( true, { m_menu_position.m_x + lx, m_menu_position.m_y + m_offset.m_y + ly + dy } );
					};
					auto rpos = [&]( float dy = 0.f ) {
						return scroll_adjusted( false, { m_menu_position.m_x + rx + 14.0f, m_menu_position.m_y + m_offset.m_y + ry + dy } );
					};

					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Enable World",  lpos(), &settings::world::enabled );       ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Loot ESP",       lpos(), &settings::world::loot_esp );      ly += 23.f;

					{
						auto p = scroll_adjusted( true, { m_menu_position.m_x + lx + 24.0f, m_menu_position.m_y + m_offset.m_y + ly } );
						if ( is_pos_visible( true, p ) ) {
							sdk::fstring tiers[] = { L"All", L"Uncommon", L"Rare", L"Epic", L"Legendary", L"Mythic" };
							combo_box( L"Min Tier", p, &settings::world::loot_tier, tiers, 6 );
						}
					} ly += 27.f;

					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Chest ESP",           lpos(), &settings::world::chest_esp );       ly += 23.f;
					if (is_pos_visible(true, lpos())) toggle_box(L"Safe ESP",                 lpos(), &settings::world::chest_safe);      ly += 23.f;
					if (is_pos_visible(true, lpos())) toggle_box(L"Ammo Box ESP",             lpos(), &settings::world::chest_ammo);      ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Container Chams",     lpos(), &settings::world::chest_chams );     ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Container Wireframe", lpos(), &settings::world::chest_wireframe ); ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Weakspot ESP",        lpos(), &settings::world::weakspot_esp );    ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Weakspot Aimbot",     lpos(), &settings::world::weakspot_aim );    ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Vehicle ESP",         lpos(), &settings::world::vehicle_esp );     ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Vehicle Chams",       lpos(), &settings::world::vehicle_chams );   ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Vehicle Wireframe",   lpos(), &settings::world::vehicle_wireframe ); ly += 23.f;

					if ( is_pos_visible( false, rpos() ) ) slider( L"Loot Distance",          rpos(), &settings::world::loot_distance,       50,  500, 150.f ); ry += 35.f;
					if ( is_pos_visible( false, rpos() ) ) slider( L"Container Distance",     rpos(), &settings::world::chest_distance,       50,  500, 150.f ); ry += 35.f;
					if ( is_pos_visible( false, rpos() ) ) slider( L"Weakspot Distance",      rpos(), &settings::world::weakspot_distance,    10,  200, 150.f ); ry += 35.f;
					if ( is_pos_visible( false, rpos() ) ) slider( L"Weakspot Smoothing",     rpos(), &settings::world::weakspot_smoothing,   0.f, 20.f, 150.f ); ry += 35.f;
					if ( is_pos_visible( false, rpos() ) ) slider( L"Vehicle Distance",       rpos(), &settings::world::vehicle_distance,     50,  600, 150.f ); ry += 35.f;

					end_scroll_area( true );
					end_scroll_area( false );
				}
				else if ( tab == 3 ) {
					begin_scroll_area( true,  lp, ls, tab, L"Chams" );
					begin_scroll_area( false, rp, rs, tab, L"Settings" );

					float ly = 15.0, ry = 15.0;
					auto lpos = [&]( float dy = 0.f ) {
						return scroll_adjusted( true, { m_menu_position.m_x + lx, m_menu_position.m_y + m_offset.m_y + ly + dy } );
					};
					auto rpos = [&]( float dy = 0.f ) {
						return scroll_adjusted( false, { m_menu_position.m_x + rx + 14.0f, m_menu_position.m_y + m_offset.m_y + ry + dy } );
					};

					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Enable",              lpos(), &settings::exploits::enabled );            ly += 23.f;

					if ( is_pos_visible( true, lpos() ) ) {
						toggle_box( L"Player Chams", lpos(), &settings::exploits::chams );
						static bool cc = false;
						sdk::fvector2d cp = lpos(); cp.m_x += 17.f;
						color_picker( cp, &settings::exploits::chams_color, &cc );
					} ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Player Wireframe",    lpos(), &settings::exploits::wireframe );           ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Player Through Walls", lpos(), &settings::exploits::xray );               ly += 23.f;

					if ( is_pos_visible( true, lpos() ) ) {
						toggle_box( L"Self Chams", lpos(), &settings::exploits::local_chams );
						static bool sc = false;
						sdk::fvector2d sp = lpos(); sp.m_x += 17.f;
						color_picker( sp, &settings::exploits::local_chams_color, &sc );
					} ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Self Wireframe",      lpos(), &settings::exploits::local_wireframe );     ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Self Through Walls",  lpos(), &settings::exploits::local_xray );          ly += 23.f;

					if ( is_pos_visible( true, lpos() ) ) {
						toggle_box( L"Weapon Chams", lpos(), &settings::exploits::weapon_chams );
						static bool wc = false;
						sdk::fvector2d wp = lpos(); wp.m_x += 17.f;
						color_picker( wp, &settings::exploits::weapon_color, &wc );
					} ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Weapon Wireframe",    lpos(), &settings::exploits::weapon_wireframe );     ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Weapon Through Walls", lpos(), &settings::exploits::weapon_xray );         ly += 23.f;
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Local Weapon Chams",  lpos(), &settings::exploits::local_weapon_chams );   ly += 23.f;

					{
						auto p = scroll_adjusted( true, { m_menu_position.m_x + lx + 24.0f, m_menu_position.m_y + m_offset.m_y + ly } );
						if ( is_pos_visible( true, p ) ) {
							sdk::fstring mats[] = { L"Glow", L"Wave", L"Highlight", L"Glass", L"Holographic" };
							combo_box( L"Material", p, &settings::exploits::chams_material, mats, 5 );
						}
					} ly += 27.f;

					if ( is_pos_visible( false, rpos() ) ) slider( L"Emissive", rpos(), &settings::exploits::chams_emissive, 0.f, 600.f, 150.f ); ry += 35.f;

					end_scroll_area( true );
					end_scroll_area( false );
				}
				else if ( tab == 4 ) {
					begin_scroll_area( true, lp, ls, tab, L"Misc" );
					float ly = 15.0;
					auto lpos = [&]( float dy = 0.f ) {
						return scroll_adjusted( true, { m_menu_position.m_x + lx, m_menu_position.m_y + m_offset.m_y + ly + dy } );
					};
					if ( is_pos_visible( true, lpos() ) ) toggle_box( L"Watermark", lpos(), &settings::misc::show_watermark ); ly += 23.f;
					end_scroll_area( true );
				}
			}
		};
	}
}
