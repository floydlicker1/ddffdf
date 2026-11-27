#pragma once

namespace drawing {
    namespace backend {
        namespace renderer {
            class c_renderer {
            public:
                c_renderer(sdk::u_canvas* canvas, sdk::u_font* font) : m_shared_data(canvas, font) {}

                void draw(internal::s_draw_info& info) {
                    if (!m_shared_data.is_valid()) {
                        return;
                    }

                    auto canvas = m_shared_data.get_canvas();
                    if (!canvas)
                        return;

                    auto size = info.position_b - info.position_a;

                    switch (info.draw_type) {
                    case internal::e_draw_type::line:
                        canvas->k2_draw_line(info.position_a, info.position_b, info.thickness, info.color);
                        break;
                    case internal::e_draw_type::rectangle:
                        draw_rect(canvas, info.position_a, size, info.color, info.thickness);
                        break;
                    case internal::e_draw_type::rect_filled:
                        draw_rect_filled(canvas, info.position_a, size, info.color, info.thickness);
                        break;
                    case internal::e_draw_type::gradient_rect:
                        draw_gradient_rect(canvas, info.position_a, size, info.color, info.secondary_color, info.thickness);
                        break;
                    case internal::e_draw_type::circle:
                        draw_circle(canvas, info.position_a, info.color, info.radius, info.segments, info.thickness, info.filled);
                        break;
                    case internal::e_draw_type::text:
                        if (m_shared_data.get_font()) {
                            canvas->k2_draw_text(
                                m_shared_data.get_font(),
                                info.content,
                                info.position_a,
                                sdk::fvector2d(1.0f, 1.0f),
                                info.color,
                                0.f,
                                sdk::flinear_color(0.f, 0.f, 0.f, 0.f),
                                sdk::fvector2d(info.position_a.m_x + 1.5f, info.position_a.m_y + 1.5f),
                                info.centered_x,
                                info.centered_y,
                                info.outlined,
                                sdk::flinear_color(0.f, 0.f, 0.f, 1.f)
                            );
                        }
                        break;
                    case internal::e_draw_type::diamond:
                        draw_diamond(canvas, info.position_a, sdk::fvector2d(info.size, info.size), info.color);
                        break;
                    case internal::e_draw_type::rounded_rect:
                        draw_rounded_rect(canvas, info.position_a, size, info.color, static_cast<float>(info.radius), info.filled);
                        break;
                    default:
                        break;
                    }
                }

            private:
                void draw_circle(
                    sdk::u_canvas* canvas,
                    sdk::fvector2d position,
                    sdk::flinear_color color,
                    double radius,
                    double segments,
                    float thickness = 1.0f,
                    bool filled = false
                ) {
                    if (filled) {
                        canvas->k2_draw_polygon(nullptr, position, sdk::fvector2d(radius, radius), static_cast<int>(segments), color);
                    }
                    else {
                        auto step = sdk::math::pi * 2.0 / segments;

                        for (auto degree = 0.0; degree < sdk::math::pi * 2.0; degree += step) {
                            double x_1 = radius * sdk::kismet::g_math_library->cos(degree) + position.m_x;
                            double y_1 = radius * sdk::kismet::g_math_library->sin(degree) + position.m_y;
                            double x_2 = radius * sdk::kismet::g_math_library->cos(degree + step) + position.m_x;
                            double y_2 = radius * sdk::kismet::g_math_library->sin(degree + step) + position.m_y;

                            canvas->k2_draw_line(
                                sdk::fvector2d(x_1, y_1),
                                sdk::fvector2d(x_2, y_2),
                                thickness,
                                color
                            );
                        }
                    }
                }

                void draw_rect(
                    sdk::u_canvas* canvas,
                    sdk::fvector2d position,
                    sdk::fvector2d size,
                    sdk::flinear_color color,
                    float thickness
                ) {
                    // Always draw black outline first (2px offset)
                    sdk::flinear_color outline_color = sdk::flinear_color(0.f, 0.f, 0.f, 1.f);
                    float outline_offset = 1.0f;
                    
                    canvas->k2_draw_line(sdk::fvector2d(position.m_x - outline_offset, position.m_y - outline_offset),
                        sdk::fvector2d(position.m_x + size.m_x + outline_offset, position.m_y - outline_offset),
                        thickness + 2.0f, outline_color);

                    canvas->k2_draw_line(sdk::fvector2d(position.m_x + size.m_x + outline_offset, position.m_y - outline_offset),
                        sdk::fvector2d(position.m_x + size.m_x + outline_offset, position.m_y + size.m_y + outline_offset),
                        thickness + 2.0f, outline_color);

                    canvas->k2_draw_line(sdk::fvector2d(position.m_x + size.m_x + outline_offset, position.m_y + size.m_y + outline_offset),
                        sdk::fvector2d(position.m_x - outline_offset, position.m_y + size.m_y + outline_offset),
                        thickness + 2.0f, outline_color);

                    canvas->k2_draw_line(sdk::fvector2d(position.m_x - outline_offset, position.m_y + size.m_y + outline_offset),
                        sdk::fvector2d(position.m_x - outline_offset, position.m_y - outline_offset),
                        thickness + 2.0f, outline_color);
                    
                    // Draw main color on top
                    canvas->k2_draw_line(sdk::fvector2d(position.m_x, position.m_y),
                        sdk::fvector2d(position.m_x + size.m_x, position.m_y),
                        thickness, color);

                    canvas->k2_draw_line(sdk::fvector2d(position.m_x + size.m_x, position.m_y),
                        sdk::fvector2d(position.m_x + size.m_x, position.m_y + size.m_y),
                        thickness, color);

                    canvas->k2_draw_line(sdk::fvector2d(position.m_x + size.m_x, position.m_y + size.m_y),
                        sdk::fvector2d(position.m_x, position.m_y + size.m_y),
                        thickness, color);

                    canvas->k2_draw_line(sdk::fvector2d(position.m_x, position.m_y + size.m_y),
                        sdk::fvector2d(position.m_x, position.m_y),
                        thickness, color);
                }

                void draw_rect_filled(
                    sdk::u_canvas* canvas,
                    sdk::fvector2d position,
                    sdk::fvector2d size,
                    sdk::flinear_color color,
                    float thickness
                ) {
                    canvas->k2_draw_line(
                        sdk::fvector2d(position.m_x, position.m_y + (size.m_y / 2.0)),
                        sdk::fvector2d(position.m_x + size.m_x, position.m_y + (size.m_y / 2.0)),
                        static_cast<float>(size.m_y),
                        color
                    );
                }

                void draw_gradient_rect(
                    sdk::u_canvas* canvas,
                    sdk::fvector2d position,
                    sdk::fvector2d size,
                    sdk::flinear_color color_a,
                    sdk::flinear_color color_b,
                    float thickness
                ) {
                    for (double i = 0.0; i < size.m_y; i += 1.0) {
                        float alpha = static_cast<float>(i / size.m_y);
                        auto interpolated_color = sdk::kismet::g_math_library->linear_color_lerp_using_hsv(color_a, color_b, alpha);
                        canvas->k2_draw_line(
                            sdk::fvector2d(position.m_x, position.m_y + i),
                            sdk::fvector2d(position.m_x + size.m_x, position.m_y + i),
                            thickness,
                            interpolated_color
                        );
                    }
                }

                void draw_diamond(
                    sdk::u_canvas* canvas,
                    sdk::fvector2d position,
                    sdk::fvector2d radius,
                    sdk::flinear_color color
                ) {
                    canvas->k2_draw_polygon(nullptr, position, radius, 4, color);
                }

                void draw_rounded_rect(
                    sdk::u_canvas* canvas,
                    sdk::fvector2d position,
                    sdk::fvector2d size,
                    sdk::flinear_color color,
                    float rounding,
                    bool filled
                ) {
                    if (filled) {
                        draw_rect_filled(canvas,
                            sdk::fvector2d(position.m_x + rounding, position.m_y),
                            sdk::fvector2d(size.m_x - (rounding * 2.0), size.m_y),
                            color, 1.0f);

                        draw_rect_filled(canvas,
                            sdk::fvector2d(position.m_x, position.m_y + rounding),
                            sdk::fvector2d(size.m_x, size.m_y - (rounding * 2.0)),
                            color, 1.0f);
                    }
                    else {
                        canvas->k2_draw_line(sdk::fvector2d(position.m_x + rounding, position.m_y), sdk::fvector2d(position.m_x + size.m_x - rounding, position.m_y), 1.0f, color);
                        canvas->k2_draw_line(sdk::fvector2d(position.m_x + rounding, position.m_y + size.m_y), sdk::fvector2d(position.m_x + size.m_x - rounding, position.m_y + size.m_y), 1.0f, color);
                        canvas->k2_draw_line(sdk::fvector2d(position.m_x, position.m_y + rounding), sdk::fvector2d(position.m_x, position.m_y + size.m_y - rounding), 1.0f, color);
                        canvas->k2_draw_line(sdk::fvector2d(position.m_x + size.m_x, position.m_y + rounding), sdk::fvector2d(position.m_x + size.m_x, position.m_y + size.m_y - rounding), 1.0f, color);
                    }

                    draw_diamond(canvas, sdk::fvector2d(position.m_x + rounding, position.m_y + rounding), sdk::fvector2d(rounding, rounding), color);
                    draw_diamond(canvas, sdk::fvector2d(position.m_x + size.m_x - rounding, position.m_y + rounding), sdk::fvector2d(rounding, rounding), color);
                    draw_diamond(canvas, sdk::fvector2d(position.m_x + rounding, position.m_y + size.m_y - rounding), sdk::fvector2d(rounding, rounding), color);
                    draw_diamond(canvas, sdk::fvector2d(position.m_x + size.m_x - rounding, position.m_y + size.m_y - rounding), sdk::fvector2d(rounding, rounding), color);
                }

                internal::c_shared_data m_shared_data;
            };
        }
    }
}