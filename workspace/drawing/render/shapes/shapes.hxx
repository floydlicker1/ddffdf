#pragma once

namespace drawing {
	namespace shapes {

		inline void circle(sdk::u_canvas* c, sdk::fvector2d pos, sdk::flinear_color col,
		                   double radius, double segs, float thick, bool filled) {
			double step = sdk::math::pi * 2.0 / segs;
			if (filled) {
				for (double r = 0; r <= radius; r += 1.0) {
					sdk::fvector2d prev{}; bool first = true;
					for (double d = 0.0; d < sdk::math::pi * 2.0; d += step) {
						double x = r * cos(d) + pos.m_x;
						double y = r * sin(d) + pos.m_y;
						if (!first) c->k2_draw_line(prev, sdk::fvector2d(x, y), 1.f, col);
						prev = sdk::fvector2d(x, y); first = false;
					}
				}
			} else {
				for (double d = 0.0; d < sdk::math::pi * 2.0; d += step) {
					c->k2_draw_line(
						sdk::fvector2d(radius * cos(d)        + pos.m_x, radius * sin(d)        + pos.m_y),
						sdk::fvector2d(radius * cos(d + step) + pos.m_x, radius * sin(d + step) + pos.m_y),
						thick, col);
				}
			}
		}

		inline void rect(sdk::u_canvas* c, sdk::fvector2d pos, sdk::fvector2d sz,
		                 sdk::flinear_color col, float thick) {
			c->k2_draw_line({pos.m_x,          pos.m_y         }, {pos.m_x + sz.m_x, pos.m_y         }, thick, col);
			c->k2_draw_line({pos.m_x + sz.m_x, pos.m_y         }, {pos.m_x + sz.m_x, pos.m_y + sz.m_y}, thick, col);
			c->k2_draw_line({pos.m_x + sz.m_x, pos.m_y + sz.m_y}, {pos.m_x,          pos.m_y + sz.m_y}, thick, col);
			c->k2_draw_line({pos.m_x,          pos.m_y + sz.m_y}, {pos.m_x,          pos.m_y         }, thick, col);
		}

		inline void rect_filled(sdk::u_canvas* c, sdk::fvector2d pos, sdk::fvector2d sz,
		                        sdk::flinear_color col) {
			auto tex = c->default_texture();
			c->k2_draw_texture(
				tex,
				pos,
				sz,
				sdk::fvector2d(),
				sdk::fvector2d( 1.0, 1.0 ),
				col,
				sdk::e_blend_mode::translucent,
				0.f,
				sdk::fvector2d()
			);
		}

		inline void gradient_rect(sdk::u_canvas* c, sdk::fvector2d pos, sdk::fvector2d sz,
		                          sdk::flinear_color a, sdk::flinear_color b) {
			for (double i = pos.m_y; i < pos.m_y + sz.m_y; i += 1.0) {
				float t = static_cast<float>((i - pos.m_y) / sz.m_y);
				sdk::flinear_color col{
					a.m_r + ( b.m_r - a.m_r ) * t,
					a.m_g + ( b.m_g - a.m_g ) * t,
					a.m_b + ( b.m_b - a.m_b ) * t,
					a.m_a + ( b.m_a - a.m_a ) * t
				};
				c->k2_draw_line(sdk::fvector2d(pos.m_x, i), sdk::fvector2d(pos.m_x + sz.m_x, i), 1.f, col);
			}
		}

		inline void draw_line( sdk::u_canvas* c, sdk::fvector2d a, sdk::fvector2d b, float thick, sdk::flinear_color col ) {
			c->k2_draw_line( a, b, thick, col );
		}

		inline void draw_text( sdk::u_canvas* c, sdk::u_font* font, const wchar_t* buf, sdk::fvector2d pos,
		                       sdk::flinear_color col, double sz, bool cx, bool cy, bool outlined ) {
			if ( !font ) return;
			sdk::fstring s( buf );
			double scale = sz * 0.1;
			c->k2_draw_text(
				font, s, pos,
				sdk::fvector2d( scale, scale ),
				col, 0.f,
				sdk::flinear_color{ 0.f, 0.f, 0.f, 0.f },
				sdk::fvector2d( pos.m_x + 1.0, pos.m_y + 1.0 ),
				cx, cy,
				outlined,
				sdk::flinear_color{ 0.f, 0.f, 0.f, 1.f }
			);
		}

		inline void diamond(sdk::u_canvas* c, sdk::fvector2d pos, sdk::fvector2d rad, sdk::flinear_color col) {
			c->k2_draw_polygon(nullptr, pos, rad, 4, col);
		}

		inline void rounded_rect(sdk::u_canvas* c, sdk::fvector2d pos, sdk::fvector2d sz,
		                         sdk::flinear_color col, float rnd, bool filled) {
			if (filled) {
				rect_filled(c, {pos.m_x + rnd, pos.m_y},        {sz.m_x - rnd * 2.0, sz.m_y},       col);
				rect_filled(c, {pos.m_x,       pos.m_y + rnd},  {sz.m_x,             sz.m_y - rnd * 2.0}, col);
			} else {
				c->k2_draw_line({pos.m_x + rnd,          pos.m_y           }, {pos.m_x + sz.m_x - rnd, pos.m_y           }, 1.f, col);
				c->k2_draw_line({pos.m_x + rnd,          pos.m_y + sz.m_y  }, {pos.m_x + sz.m_x - rnd, pos.m_y + sz.m_y  }, 1.f, col);
				c->k2_draw_line({pos.m_x,                pos.m_y + rnd     }, {pos.m_x,                pos.m_y + sz.m_y - rnd}, 1.f, col);
				c->k2_draw_line({pos.m_x + sz.m_x,       pos.m_y + rnd     }, {pos.m_x + sz.m_x,       pos.m_y + sz.m_y - rnd}, 1.f, col);
			}
			diamond(c, {pos.m_x + rnd - 2.0,          pos.m_y + rnd + 3.0           }, {rnd - 1.0, rnd - 2.0}, col);
			diamond(c, {pos.m_x + sz.m_x - rnd + 1.0, pos.m_y + rnd + 3.0           }, {rnd - 1.0, rnd - 2.0}, col);
			diamond(c, {pos.m_x + rnd - 2.0,          pos.m_y + sz.m_y - rnd + 5.0  }, {rnd - 1.0, rnd - 2.0}, col);
			diamond(c, {pos.m_x + sz.m_x - rnd + 1.0, pos.m_y + sz.m_y - rnd + 5.0  }, {rnd - 1.0, rnd - 2.0}, col);
		}

	}
}
