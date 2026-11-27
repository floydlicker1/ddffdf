#pragma once

namespace drawing {
	namespace visuals {
		class c_visuals : public menu::c_menu {
		public:
			float get_text_scale( float dist, float mn = 8.f, float mx = 10.f ) {
				float s = mx - dist * 0.007f;
				return s < mn ? mn : s > mx ? mx : s;
			}

			void get_top_position( sdk::fvector2d& out, sdk::fvector2d min_p, sdk::fvector2d sz, float& off_y, float spacing = 15.f, float scale = 1.f ) {
				out = { min_p.m_x + sz.m_x * 0.5, min_p.m_y - off_y };
				off_y += spacing * ( scale / 10.f );
			}

			void get_bottom_position( sdk::fvector2d& out, sdk::fvector2d min_p, sdk::fvector2d max_p, sdk::fvector2d sz, float& off_y, float spacing = 15.f, float scale = 1.f ) {
				out = { min_p.m_x + sz.m_x * 0.5, max_p.m_y + off_y };
				off_y += spacing * ( scale / 10.f );
			}

			void corner_box( sdk::fvector2d pos, sdk::fvector2d sz, sdk::flinear_color col,
			                 float cw_frac = 0.25f, float ch_frac = 0.25f, float thick = 1.f, bool fg = false ) {
				float cw = sz.m_x * cw_frac, ch = sz.m_y * ch_frac;
				line( { pos.m_x,             pos.m_y             }, { pos.m_x,             pos.m_y + ch         }, col, thick, fg );
				line( { pos.m_x,             pos.m_y             }, { pos.m_x + cw,         pos.m_y             }, col, thick, fg );
				line( { pos.m_x + sz.m_x - cw, pos.m_y          }, { pos.m_x + sz.m_x,     pos.m_y             }, col, thick, fg );
				line( { pos.m_x + sz.m_x,    pos.m_y             }, { pos.m_x + sz.m_x,     pos.m_y + ch        }, col, thick, fg );
				line( { pos.m_x,             pos.m_y + sz.m_y - ch }, { pos.m_x,            pos.m_y + sz.m_y    }, col, thick, fg );
				line( { pos.m_x,             pos.m_y + sz.m_y    }, { pos.m_x + cw,         pos.m_y + sz.m_y    }, col, thick, fg );
				line( { pos.m_x + sz.m_x - cw, pos.m_y + sz.m_y }, { pos.m_x + sz.m_x,     pos.m_y + sz.m_y    }, col, thick, fg );
				line( { pos.m_x + sz.m_x,    pos.m_y + sz.m_y - ch }, { pos.m_x + sz.m_x,  pos.m_y + sz.m_y    }, col, thick, fg );
			}

			void outlined_rect( sdk::fvector2d pos, sdk::fvector2d sz,
			                    sdk::flinear_color bc, sdk::flinear_color,
			                    float thick = 1.f, bool fg = false ) {
				static const sdk::flinear_color black{ 0.f, 0.f, 0.f, 1.f };
				rect( pos - sdk::fvector2d{ 1, 1 }, sz + sdk::fvector2d{ 2, 2 }, black, thick, fg );
				rect( pos + sdk::fvector2d{ 1, 1 }, sz - sdk::fvector2d{ 2, 2 }, black, thick, fg );
				rect( pos, sz, bc, thick, fg );
			}

			void outlined_corner_box( sdk::fvector2d pos, sdk::fvector2d sz,
			                          sdk::flinear_color bc, sdk::flinear_color,
			                          float cw = 0.25f, float ch = 0.25f,
			                          float thick = 1.f, bool fg = false ) {
				static const sdk::flinear_color black{ 0.f, 0.f, 0.f, 1.f };
				corner_box( pos - sdk::fvector2d{ 1, 1 }, sz + sdk::fvector2d{ 2, 2 }, black, cw, ch, thick, fg );
				corner_box( pos + sdk::fvector2d{ 1, 1 }, sz - sdk::fvector2d{ 2, 2 }, black, cw, ch, thick, fg );
				corner_box( pos, sz, bc, cw, ch, thick, fg );
			}
		};
	}
}
