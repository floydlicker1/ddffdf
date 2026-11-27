#pragma once

namespace drawing {
	namespace drawlist {
		class c_drawlist : public canvas::c_canvas {
		public:
			void draw_foreground() {
				for ( int i = 0; i < m_last_foreground_index; i++ )
					dispatch( m_foreground_draw_list[i] );
			}
			void draw_background() {
				for ( int i = 0; i < m_last_background_index; i++ )
					dispatch( m_background_draw_list[i] );
			}
			void clear_draw_list() {
				m_last_foreground_index = 0;
				m_last_background_index = 0;
				m_debug_box_y           = 5.f;
			}

			void line( sdk::fvector2d a, sdk::fvector2d b, sdk::flinear_color col, float thick, bool fg = false ) {
				s_draw_command cmd{};
				cmd.draw_type  = e_draw_type::line;
				cmd.position_a = a; cmd.position_b = b;
				cmd.color = col; cmd.thickness = thick;
				push( cmd, fg );
			}

			void rect( sdk::fvector2d pos, sdk::fvector2d sz, sdk::flinear_color col, float thick, bool fg = false ) {
				s_draw_command cmd{};
				cmd.draw_type  = e_draw_type::rectangle;
				cmd.position_a = pos; cmd.position_b = sz;
				cmd.color = col; cmd.thickness = thick;
				push( cmd, fg );
			}

			void filled_rect( sdk::fvector2d pos, sdk::fvector2d sz, sdk::flinear_color col, bool fg = false, bool = false ) {
				s_draw_command cmd{};
				cmd.draw_type  = e_draw_type::rect_filled;
				cmd.position_a = pos; cmd.position_b = sz;
				cmd.color = col;
				push( cmd, fg );
			}

			void gradient_rect( sdk::fvector2d pos, sdk::fvector2d sz,
			                    sdk::flinear_color a, sdk::flinear_color b,
			                    float thick = 1.f, bool fg = false ) {
				s_draw_command cmd{};
				cmd.draw_type       = e_draw_type::gradient_rect;
				cmd.position_a      = pos; cmd.position_b      = sz;
				cmd.color           = a;   cmd.secondary_color = b;
				cmd.thickness       = thick;
				push( cmd, fg );
			}

			void circle( sdk::fvector2d pos, sdk::flinear_color col, double radius, double segs,
			             float thick = 1.f, bool filled = false, bool fg = false ) {
				s_draw_command cmd{};
				cmd.draw_type  = e_draw_type::circle;
				cmd.position_a = pos; cmd.color    = col;
				cmd.radius     = radius; cmd.segments = segs;
				cmd.thickness  = thick; cmd.filled   = filled;
				push( cmd, fg );
			}

			void diamond( sdk::fvector2d pos, sdk::fvector2d rad, sdk::flinear_color col, bool fg = false ) {
				s_draw_command cmd{};
				cmd.draw_type  = e_draw_type::diamond;
				cmd.position_a = pos; cmd.position_b = rad; cmd.color = col;
				push( cmd, fg );
			}

			void rounded_rect( sdk::fvector2d pos, sdk::fvector2d sz, sdk::flinear_color col,
			                   float rnd, bool filled = false, bool fg = false ) {
				s_draw_command cmd{};
				cmd.draw_type  = e_draw_type::rounded_rect;
				cmd.position_a = pos; cmd.position_b = sz;
				cmd.color = col; cmd.radius = rnd; cmd.filled = filled;
				push( cmd, fg );
			}

			void text( sdk::fstring content, sdk::fvector2d pos, sdk::flinear_color col,
			           double sz = 12.0, bool cx = false, bool cy = false,
			           bool outlined = false, bool fg = true ) {
				wchar_t* src = content.c_str();
				if ( !src ) return;
				s_draw_command cmd{};
				cmd.draw_type  = e_draw_type::text;
				cmd.position_a = pos;
				cmd.color      = col;
				cmd.size       = sz;
				cmd.centered_x = cx;
				cmd.centered_y = cy;
				cmd.outlined   = outlined;
				int len = 0;
				while ( src[len] && len < 126 ) len++;
				wmemcpy( cmd.text_buf, src, len );
				cmd.text_buf[len] = L'\0';
				push( cmd, fg );
			}

		private:
			void push( const s_draw_command& cmd, bool fg ) {
				if ( fg ) {
					if ( m_last_foreground_index < (int)k_max_cmds )
						m_foreground_draw_list[m_last_foreground_index++] = cmd;
				} else {
					if ( m_last_background_index < (int)k_max_cmds )
						m_background_draw_list[m_last_background_index++] = cmd;
				}
			}

			void dispatch( const s_draw_command& cmd ) {
				switch ( cmd.draw_type ) {
				case e_draw_type::line:
					shapes::draw_line( m_canvas, cmd.position_a, cmd.position_b, cmd.thickness, cmd.color );
					break;
				case e_draw_type::rectangle:
					shapes::rect( m_canvas, cmd.position_a, cmd.position_b, cmd.color, cmd.thickness );
					break;
				case e_draw_type::rect_filled:
					shapes::rect_filled( m_canvas, cmd.position_a, cmd.position_b, cmd.color );
					break;
				case e_draw_type::gradient_rect:
					shapes::gradient_rect( m_canvas, cmd.position_a, cmd.position_b, cmd.color, cmd.secondary_color );
					break;
				case e_draw_type::circle:
					shapes::circle( m_canvas, cmd.position_a, cmd.color, cmd.radius, cmd.segments, cmd.thickness, cmd.filled );
					break;
				case e_draw_type::diamond:
					shapes::diamond( m_canvas, cmd.position_a, cmd.position_b, cmd.color );
					break;
				case e_draw_type::rounded_rect:
					shapes::rounded_rect( m_canvas, cmd.position_a, cmd.position_b, cmd.color, static_cast<float>( cmd.radius ), cmd.filled );
					break;
				case e_draw_type::text:
					shapes::draw_text( m_canvas, m_font, cmd.text_buf, cmd.position_a, cmd.color, cmd.size, cmd.centered_x, cmd.centered_y, cmd.outlined );
					break;
				default: break;
				}
			}
		};
	}
}
