#pragma once

#include "scene/gui/button.h"
#include "scene/resources/style_box_flat.h"

// Warna dan gaya bersama untuk tampilan editor video.
namespace VideoStyle {

inline Color bg() { return Color(0.059f, 0.067f, 0.082f); }
inline Color panel() { return Color(0.09f, 0.10f, 0.13f); }
inline Color panel2() { return Color(0.125f, 0.14f, 0.18f); }
inline Color accent() { return Color(1.0f, 0.83f, 0.0f); }
inline Color text() { return Color(0.91f, 0.92f, 0.93f); }
inline Color muted() { return Color(0.55f, 0.58f, 0.63f); }

// Warna batang di timeline menurut jenis item.
inline Color clip_text() { return Color(0.26f, 0.48f, 0.96f); }
inline Color clip_rect() { return Color(0.56f, 0.42f, 0.95f); }
inline Color clip_image() { return Color(0.20f, 0.70f, 0.52f); }
inline Color clip_char() { return Color(0.93f, 0.52f, 0.20f); }
inline Color clip_camera() { return Color(0.15f, 0.62f, 0.80f); }
inline Color clip_world() { return Color(0.33f, 0.36f, 0.43f); }

inline Ref<StyleBoxFlat> box(const Color &p_color, int p_radius = 14, float p_margin = 12.0f) {
	Ref<StyleBoxFlat> sb;
	sb.instantiate();
	sb->set_bg_color(p_color);
	sb->set_corner_radius_all(p_radius);
	sb->set_content_margin_all(p_margin);
	return sb;
}

// Kotak dengan sudut bulat hanya di atas (untuk panel yang naik dari bawah).
inline Ref<StyleBoxFlat> box_top(const Color &p_color, int p_radius = 24, float p_margin = 14.0f) {
	Ref<StyleBoxFlat> sb;
	sb.instantiate();
	sb->set_bg_color(p_color);
	sb->set_corner_radius_individual(p_radius, p_radius, 0, 0);
	sb->set_content_margin_all(p_margin);
	return sb;
}

inline void style_primary(Button *p_button) {
	p_button->add_theme_style_override("normal", box(accent()));
	p_button->add_theme_style_override("hover", box(accent().lightened(0.12f)));
	p_button->add_theme_style_override("pressed", box(accent().darkened(0.15f)));
	p_button->add_theme_color_override("font_color", Color(0, 0, 0));
	p_button->add_theme_color_override("font_hover_color", Color(0, 0, 0));
	p_button->add_theme_color_override("font_pressed_color", Color(0, 0, 0));
}

} // namespace VideoStyle
