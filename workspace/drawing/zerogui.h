#pragma once

wchar_t* s2wc_orelia(const char* c) {
	const size_t cSize = strlen(c) + 1;
	wchar_t* wc = new wchar_t[cSize];
	size_t converted = 0;
	mbstowcs_s(&converted, wc, cSize, c, cSize - 1);
	return wc;
}

namespace zerogui {
	namespace input {
		bool mouse_down[5];
		bool mouse_down_already[256];

		bool is_any_mouse_down() {
			for (int i = 0; i < 5; i++)
				if (mouse_down[i]) return true;
			return false;
		}

		bool is_mouse_clicked(int button, int element_id, bool repeat) {
			if (mouse_down[button]) {
				if (!mouse_down_already[element_id]) {
					mouse_down_already[element_id] = true;
					return true;
				}
				if (repeat)
					return true;
			}
			else {
				mouse_down_already[element_id] = false;
			}
			return false;
		}

		void handle() {
			if (GetAsyncKeyState(0x01))
				mouse_down[0] = true;
			else
				mouse_down[0] = false;
		}
	}

	namespace colors {
		sdk::flinear_color text = { 1.0f, 1.0f, 1.0f, 1.0f };
		sdk::flinear_color text_shadow = { 0.0f, 0.0f, 0.0f, 0.0f };
		sdk::flinear_color text_outline = { 0.0f, 0.0f, 0.0f, 0.30f };
		sdk::flinear_color window_background = { 0.f, 0.f, 0.f, 1.0f };
		sdk::flinear_color window_header = { 1.f, 1.f, 1.f, 1.0f };
		sdk::flinear_color button_idle = { 0.2f, 0.2f, 0.2f, 1.0f };
		sdk::flinear_color button_hovered = { 0.9f, 0.9f, 0.9f, 1.0f };
		sdk::flinear_color button_active = { 1.0f, 1.0f, 1.0f, 1.0f };
		sdk::flinear_color checkbox_idle = { 0.2f, 0.2f, 0.2f, 1.0f };
		sdk::flinear_color checkbox_hovered = { 0.9f, 0.9f, 0.9f, 1.0f };
		sdk::flinear_color checkbox_enabled = { 1.0f, 1.0f, 1.0f, 1.0f };
		sdk::flinear_color slider_idle = { 0.10f, 0.10f, 0.10f, 1.0f };
		sdk::flinear_color slider_hovered = { 0.15f, 0.15f, 0.15f, 1.0f };
		sdk::flinear_color slider_progress = { 1.0f, 1.0f, 1.0f, 1.0f };
		sdk::flinear_color slider_button = { 0.50f, 0.10f, 0.00f, 1.0f };
	}

	sdk::u_canvas* canvas = nullptr;
	bool hover_element = false;
	sdk::fvector2d menu_pos = { 0, 0 };
	float offset_x = 0.0f;
	float offset_y = 0.0f;
	sdk::fvector2d first_element_pos = { 0, 0 };
	sdk::fvector2d last_element_pos = { 0, 0 };
	sdk::fvector2d last_element_size = { 0, 0 };
	int current_element = -1;
	int elements_count = 0;
	bool same_line = false;
	bool push_y = false;
	float push_y_value = 0.0f;

	void setup_canvas(sdk::u_canvas* _canvas) {
		canvas = _canvas;
	}

	sdk::fvector2d cursor_pos() {
		POINT pos;
		GetCursorPos(&pos);
		return sdk::fvector2d{ (float)pos.x, (float)pos.y };
	}

	bool mouse_in_zone(sdk::fvector2d pos, sdk::fvector2d size) {
		sdk::fvector2d cursor = cursor_pos();
		if (cursor.m_x > pos.m_x && cursor.m_y > pos.m_y)
			if (cursor.m_x < pos.m_x + size.m_x && cursor.m_y < pos.m_y + size.m_y)
				return true;
		return false;
	}

	void same_line_element() {
		same_line = true;
	}

	void push_next_element_y(float y, bool from_last = true) {
		push_y = true;
		if (from_last)
			push_y_value = last_element_pos.m_y + last_element_size.m_y + y;
		else
			push_y_value = y;
	}

	void next_column(float x) {
		offset_x = x;
		push_next_element_y(first_element_pos.m_y, false);
	}

	void text_left(const char* name, sdk::fvector2d pos, sdk::flinear_color color) {
		canvas->k2_draw_text(
			drawing::g_font,
			sdk::fstring(s2wc_orelia(name)),
			sdk::fvector2d(pos.m_x + 1, pos.m_y + 1),
			sdk::fvector2d(1.0f, 1.0f),
			color,
			0.f,
			sdk::flinear_color(0.f, 0.f, 0.f, 0.f),
			sdk::fvector2d(pos.m_x + 1, pos.m_y + 1),
			false,
			true,
			true,
			sdk::flinear_color(0.f, 0.f, 0.f, 1.f)
		);
	}

	void text_center(const char* name, sdk::fvector2d pos, sdk::flinear_color color) {
		canvas->k2_draw_text(
			drawing::g_font,
			sdk::fstring(s2wc_orelia(name)),
			sdk::fvector2d(pos.m_x + 1, pos.m_y + 1),
			sdk::fvector2d(1.0f, 1.0f),
			color,
			0.f,
			sdk::flinear_color(0.f, 0.f, 0.f, 0.f),
			sdk::fvector2d(pos.m_x + 1, pos.m_y + 1),
			true,
			true,
			true,
			sdk::flinear_color(0.f, 0.f, 0.f, 1.f)
		);
	}

	void draw_line(sdk::fvector2d from, sdk::fvector2d to, int thickness, sdk::flinear_color color) {
		canvas->k2_draw_line(from, to, thickness, color);
	}

	void draw_filled_rect(sdk::fvector2d pos, float w, float h, sdk::flinear_color color) {
		for (float i = 0.0f; i < h; i += 1.0f)
			canvas->k2_draw_line({ pos.m_x, pos.m_y + i }, { pos.m_x + w, pos.m_y + i }, 1.0f, color);
	}

	void draw_filled_circle(sdk::fvector2d pos, float r, sdk::flinear_color color) {
		float smooth = 0.07f;
		double PI = 3.14159265359;
		float angle = 0.0f;
		for (; angle < 2 * PI; angle += smooth) {
			draw_line(pos, { pos.m_x + cosf(angle) * r, pos.m_y + sinf(angle) * r }, 1.0f, color);
		}
	}

	sdk::fvector2d drag_pos;
	bool window(const char* name, sdk::fvector2d* pos, sdk::fvector2d size, bool is_open) {
		elements_count = 0;

		if (!is_open)
			return false;

		bool is_hovered = mouse_in_zone(*pos, size);

		if (current_element != -1 && !(GetAsyncKeyState(0x1) & 0x8000))
			current_element = -1;

		if (hover_element && (GetAsyncKeyState(0x1) & 0x8000)) {
		}
		else if ((is_hovered || drag_pos.m_x != 0) && !hover_element) {
			if (input::is_mouse_clicked(0, elements_count, true)) {
				sdk::fvector2d cursor = cursor_pos();
				cursor.m_x -= size.m_x;
				cursor.m_y -= size.m_y;

				if (drag_pos.m_x == 0) {
					drag_pos.m_x = cursor.m_x - pos->m_x;
					drag_pos.m_y = cursor.m_y - pos->m_y;
				}
				pos->m_x = cursor.m_x - drag_pos.m_x;
				pos->m_y = cursor.m_y - drag_pos.m_y;
			}
			else {
				drag_pos = { 0, 0 };
			}
		}
		else {
			hover_element = false;
		}

		offset_x = 0.0f;
		offset_y = 0.0f;
		menu_pos = *pos;
		first_element_pos = { 0, 0 };

		draw_filled_rect(*pos, size.m_x, size.m_y, colors::window_background);
		draw_filled_rect(*pos, size.m_x, 25.0f, colors::window_header);
		offset_y += 25.0f;

		sdk::fvector2d title_pos = { pos->m_x + size.m_x / 2, pos->m_y + 25 / 2 };
		text_center(name, title_pos, { 0.0f, 0.0f, 0.0f, 1.0f });

		return true;
	}

	void text(const char* text_str, bool center = false) {
		elements_count++;

		float size = 25;
		sdk::fvector2d padding = { 10, 10 };
		sdk::fvector2d pos = { menu_pos.m_x + padding.m_x + offset_x, menu_pos.m_y + padding.m_y + offset_y };
		
		if (same_line) {
			pos.m_x = last_element_pos.m_x + last_element_size.m_x + padding.m_x;
			pos.m_y = last_element_pos.m_y;
		}
		if (push_y) {
			pos.m_y = push_y_value;
			push_y = false;
			push_y_value = 0.0f;
			offset_y = pos.m_y - menu_pos.m_y;
		}

		if (!same_line)
			offset_y += size + padding.m_y;

		sdk::fvector2d text_pos = { pos.m_x + 5.0f, pos.m_y + size / 2 };
		if (center)
			text_center(text_str, text_pos, colors::text);
		else
			text_left(text_str, text_pos, colors::text);

		same_line = false;
		last_element_pos = pos;
		if (first_element_pos.m_x == 0.0f)
			first_element_pos = pos;
	}

	bool button_tab(const char* name, sdk::fvector2d size, bool active) {
		elements_count++;

		sdk::fvector2d padding = { 5, 10 };
		sdk::fvector2d pos = { menu_pos.m_x + padding.m_x + offset_x, menu_pos.m_y + padding.m_y + offset_y };

		if (same_line) {
			pos.m_x = last_element_pos.m_x + last_element_size.m_x + padding.m_x;
			pos.m_y = last_element_pos.m_y;
		}
		if (push_y) {
			pos.m_y = push_y_value;
			push_y = false;
			push_y_value = 0.0f;
			offset_y = pos.m_y - menu_pos.m_y;
		}

		bool is_hovered = mouse_in_zone(pos, size);

		sdk::flinear_color button_color = active ? colors::button_active : (is_hovered ? colors::button_hovered : colors::button_idle);
		draw_filled_rect(pos, size.m_x, size.m_y, button_color);

		if (!same_line)
			offset_y += size.m_y + padding.m_y;

		sdk::fvector2d text_pos = { pos.m_x + size.m_x / 2, pos.m_y + size.m_y / 2 };
		text_center(name, text_pos, { 0.0f, 0.0f, 0.0f, 1.0f });

		same_line = false;
		last_element_pos = pos;
		last_element_size = size;
		if (first_element_pos.m_x == 0.0f)
			first_element_pos = pos;

		if (is_hovered && input::is_mouse_clicked(0, elements_count, false))
			return true;

		return false;
	}

	void checkbox(const char* name, bool* value) {
		elements_count++;

		float size = 18;
		sdk::fvector2d padding = { 10, 10 };
		sdk::fvector2d pos = { menu_pos.m_x + padding.m_x + offset_x, menu_pos.m_y + padding.m_y + offset_y };
		
		if (same_line) {
			pos.m_x = last_element_pos.m_x + last_element_size.m_x + padding.m_x;
			pos.m_y = last_element_pos.m_y;
		}
		if (push_y) {
			pos.m_y = push_y_value;
			push_y = false;
			push_y_value = 0.0f;
			offset_y = pos.m_y - menu_pos.m_y;
		}
		
		bool is_hovered = mouse_in_zone(pos, { size, size });

		if (is_hovered) {
			draw_filled_rect(pos, size, size, colors::checkbox_hovered);
			hover_element = true;
		}
		else {
			draw_filled_rect(pos, size, size, colors::checkbox_idle);
		}

		if (!same_line)
			offset_y += size + padding.m_y;

		if (*value)
			draw_filled_rect({ pos.m_x + 3, pos.m_y + 3 }, size - 6, size - 6, colors::checkbox_enabled);

		sdk::fvector2d text_pos = { pos.m_x + size + 5.0f, pos.m_y + size / 2 };
		text_left(name, text_pos, colors::text);

		same_line = false;
		last_element_pos = pos;
		if (first_element_pos.m_x == 0.0f)
			first_element_pos = pos;

		if (is_hovered && input::is_mouse_clicked(0, elements_count, false))
			*value = !*value;
	}

	void slider_float(const char* name, float* value, float min, float max, const char* format = "%.0f") {
		elements_count++;

		sdk::fvector2d size = { 180, 40 };
		sdk::fvector2d slider_size = { 140, 7 };
		sdk::fvector2d adjust_zone = { 0, 20 };
		sdk::fvector2d padding = { 10, 15 };
		sdk::fvector2d pos = { menu_pos.m_x + padding.m_x + offset_x, menu_pos.m_y + padding.m_y + offset_y };

		if (same_line) {
			pos.m_x = last_element_pos.m_x + last_element_size.m_x + padding.m_x;
			pos.m_y = last_element_pos.m_y;
		}
		if (push_y) {
			pos.m_y = push_y_value;
			push_y = false;
			push_y_value = 0.0f;
			offset_y = pos.m_y - menu_pos.m_y;
		}

		bool is_hovered = mouse_in_zone(pos, { slider_size.m_x, slider_size.m_y + adjust_zone.m_y * 1.5f });

		if (!same_line)
			offset_y += size.m_y + padding.m_y;

		sdk::flinear_color slider_idle_color = is_hovered || current_element == elements_count ? colors::slider_hovered : colors::slider_idle;
		draw_filled_rect({ pos.m_x, pos.m_y + slider_size.m_y + padding.m_y }, slider_size.m_x, slider_size.m_y, slider_idle_color);
		draw_filled_circle({ pos.m_x, pos.m_y + padding.m_y + 9.3f }, 3.1f, colors::slider_progress);
		draw_filled_circle({ pos.m_x + slider_size.m_x, pos.m_y + padding.m_y + 9.3f }, 3.1f, slider_idle_color);

		if (is_hovered || current_element == elements_count) {
			if (input::is_mouse_clicked(0, elements_count, true)) {
				current_element = elements_count;
				sdk::fvector2d cursor = cursor_pos();
				*value = ((cursor.m_x - pos.m_x) * ((max - min) / slider_size.m_x)) + min;
				if (*value < min) *value = min;
				if (*value > max) *value = max;
			}
			hover_element = true;
		}

		sdk::fvector2d text_pos = { pos.m_x, pos.m_y + 5 };
		text_left(name, text_pos, colors::text);

		float oneP = slider_size.m_x / (max - min);
		draw_filled_rect({ pos.m_x, pos.m_y + slider_size.m_y + padding.m_y }, oneP * (*value - min), slider_size.m_y, colors::slider_progress);
		draw_filled_circle({ pos.m_x + oneP * (*value - min), pos.m_y + slider_size.m_y + 2.66f + padding.m_y }, 8.0f, colors::slider_button);
		draw_filled_circle({ pos.m_x + oneP * (*value - min), pos.m_y + slider_size.m_y + 2.66f + padding.m_y }, 4.0f, colors::slider_progress);

		char buffer[32];
		sprintf_s(buffer, format, *value);
		sdk::fvector2d value_pos = { pos.m_x + oneP * (*value - min), pos.m_y + slider_size.m_y + 20 + padding.m_y };
		text_center(buffer, value_pos, colors::text);

		same_line = false;
		last_element_pos = pos;
		last_element_size = size;
		if (first_element_pos.m_x == 0.0f)
			first_element_pos = pos;
	}

	void slider_int(const char* name, int* value, int min, int max) {
		elements_count++;

		sdk::fvector2d size = { 240, 50 };
		sdk::fvector2d slider_size = { 200, 10 };
		sdk::fvector2d padding = { 10, 15 };
		sdk::fvector2d pos = { menu_pos.m_x + padding.m_x + offset_x, menu_pos.m_y + padding.m_y + offset_y };
		
		if (same_line) {
			pos.m_x = last_element_pos.m_x + last_element_size.m_x + padding.m_x;
			pos.m_y = last_element_pos.m_y;
		}
		if (push_y) {
			pos.m_y = push_y_value;
			push_y = false;
			push_y_value = 0.0f;
			offset_y = pos.m_y - menu_pos.m_y;
		}
		
		bool is_hovered = mouse_in_zone({ pos.m_x, pos.m_y + slider_size.m_y + padding.m_y }, slider_size);

		if (!same_line)
			offset_y += size.m_y + padding.m_y;

		if (is_hovered || current_element == elements_count) {
			if (input::is_mouse_clicked(0, elements_count, true)) {
				current_element = elements_count;
				sdk::fvector2d cursor = cursor_pos();
				*value = ((cursor.m_x - pos.m_x) * ((max - min) / slider_size.m_x)) + min;
				if (*value < min) *value = min;
				if (*value > max) *value = max;
			}
			draw_filled_rect({ pos.m_x, pos.m_y + slider_size.m_y + padding.m_y }, slider_size.m_x, slider_size.m_y, colors::slider_hovered);
			hover_element = true;
		}
		else {
			draw_filled_rect({ pos.m_x, pos.m_y + slider_size.m_y + padding.m_y }, slider_size.m_x, slider_size.m_y, colors::slider_idle);
		}

		float oneP = slider_size.m_x / (max - min);
		draw_filled_rect({ pos.m_x, pos.m_y + slider_size.m_y + padding.m_y }, oneP * (*value - min), slider_size.m_y, colors::slider_progress);
		draw_filled_circle({ pos.m_x + oneP * (*value - min), pos.m_y + slider_size.m_y + 3.3f + padding.m_y }, 10.0f, colors::slider_button);
		draw_filled_circle({ pos.m_x + oneP * (*value - min), pos.m_y + slider_size.m_y + 3.3f + padding.m_y }, 5.0f, colors::slider_progress);

		char buffer[32];
		sprintf_s(buffer, "%i", *value);
		sdk::fvector2d value_pos = { pos.m_x + oneP * (*value - min), pos.m_y + slider_size.m_y + 25 + padding.m_y };
		text_center(buffer, value_pos, colors::text);

		sdk::fvector2d text_pos = { pos.m_x + 5, pos.m_y + 10 };
		text_left(name, text_pos, colors::text);

		same_line = false;
		last_element_pos = pos;
		last_element_size = size;
		if (first_element_pos.m_x == 0.0f)
			first_element_pos = pos;
	}
}
