#pragma once

namespace drawing {

	inline sdk::u_font* g_preloaded_font = nullptr;

	enum class e_draw_type : std::uint32_t {
		line,
		rectangle,
		circle,
		rect_filled,
		gradient_rect,
		diamond,
		rounded_rect,
		text
	};

	struct s_draw_command {
		e_draw_type        draw_type{};
		sdk::fvector2d     position_a{};
		sdk::fvector2d     position_b{};
		sdk::flinear_color color{};
		sdk::flinear_color secondary_color{};
		float              thickness{};
		double             radius{};
		double             segments{};
		double             size{};
		bool               filled{};
		bool               centered_x{};
		bool               centered_y{};
		bool               outlined{};
		wchar_t            text_buf[128]{};
	};

	constexpr std::uint32_t k_max_cmds = 9999;
	s_draw_command m_foreground_draw_list[k_max_cmds]{};
	s_draw_command m_background_draw_list[k_max_cmds]{};

	struct scroll_info {
		bool           initialized            = false;
		bool           is_scrolling           = false;
		float          scroll_value[6]        = {};
		float          current_content_height = 0.f;
		sdk::fvector2d window_pos;
		sdk::fvector2d window_size;
		const wchar_t* header                 = nullptr;
		int            current_tab            = 0;
	};

	class c_drawing {
	public:
		sdk::fvector2d get_screen_size()   const { return m_screen_size;   }
		sdk::fvector2d get_screen_center() const { return m_screen_center; }

		bool in_screen( sdk::fvector2d p ) const {
			return p.m_x >= 5.0 && p.m_x <= m_screen_size.m_x - 5.0 &&
			       p.m_y >= 5.0 && p.m_y <= m_screen_size.m_y - 5.0;
		}

		sdk::u_font*   m_font   = nullptr;
		sdk::u_canvas* m_canvas = nullptr;
		sdk::fvector2d m_screen_size{};
		sdk::fvector2d m_screen_center{};

		sdk::fvector2d m_mouse_position{};
		bool m_left_mouse_down    = false;
		bool m_left_mouse_clicked = false;
		bool m_right_mouse_down   = false;
		bool m_is_gui_active      = false;
		bool m_click_consumed     = false;

		sdk::fvector2d m_menu_position{ 200.0, 200.0 };
		sdk::fvector2d m_menu_size{};
		sdk::fvector2d m_offset{};

		bool m_window_hovered = false;
		bool m_window_grabbed = false;

		float       m_debug_box_y       = 5.f;
		float const m_debug_box_spacing = 4.f;
		float       m_debug_box_x       = 5.f;

		scroll_info m_left_child{};
		scroll_info m_right_child{};
		scroll_info m_bottom_child{};
		float const m_scroll_bar_width = 8.f;

		int m_last_foreground_index = 0;
		int m_last_background_index = 0;
	};
}

#include <workspace/drawing/canvas/canvas.hxx>
#include <workspace/drawing/render/shapes/shapes.hxx>
#include <workspace/drawing/render/drawlist/drawlist.hxx>
#include <workspace/drawing/menu/gui/gui.hxx>
#include <workspace/drawing/menu/widgets/scrollbar/scrollbar.hxx>
#include <workspace/drawing/menu/widgets/widgets.hxx>
#include <workspace/drawing/menu/menu.hxx>
#include <workspace/drawing/visuals/visuals.hxx>

namespace drawing {
	class c_framework : public visuals::c_visuals {
	public:
		bool in_circle( double radius, sdk::fvector2d p ) const {
			double dx = m_screen_center.m_x - p.m_x;
			double dy = m_screen_center.m_y - p.m_y;
			return ( dx * dx + dy * dy ) <= ( radius * radius );
		}
	};
}
