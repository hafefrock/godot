#include "video_overlay.h"

#include "core/object/callable_mp.h"
#include "scene/gui/box_container.h"
#include "scene/gui/button.h"
#include "scene/gui/color_rect.h"
#include "scene/main/canvas_layer.h"
#include "scene/main/viewport.h"
#include "scene/resources/style_box_flat.h"
#include "scene/scene_string_names.h"
#include "video_style.h"
#include "video_tab_plugin.h"

Ref<Theme> VideoOverlay::_make_theme() const {
	Ref<Theme> t;
	t.instantiate();
	t->set_default_font_size(26);

	t->set_stylebox("normal", "Button", VideoStyle::box(VideoStyle::panel2()));
	t->set_stylebox("hover", "Button", VideoStyle::box(VideoStyle::panel2().lightened(0.12f)));
	t->set_stylebox("pressed", "Button", VideoStyle::box(VideoStyle::panel2().darkened(0.15f)));
	t->set_stylebox("disabled", "Button", VideoStyle::box(VideoStyle::panel()));
	t->set_color("font_color", "Button", VideoStyle::text());
	t->set_color("font_hover_color", "Button", VideoStyle::text());
	t->set_color("font_pressed_color", "Button", VideoStyle::text());

	t->set_stylebox("normal", "MenuButton", VideoStyle::box(VideoStyle::panel2()));
	t->set_stylebox("hover", "MenuButton", VideoStyle::box(VideoStyle::panel2().lightened(0.12f)));
	t->set_stylebox("pressed", "MenuButton", VideoStyle::box(VideoStyle::panel2().darkened(0.15f)));
	t->set_color("font_color", "MenuButton", VideoStyle::text());

	t->set_stylebox("normal", "LineEdit", VideoStyle::box(VideoStyle::panel2(), 12, 12));
	t->set_stylebox("focus", "LineEdit", VideoStyle::box(VideoStyle::panel2().lightened(0.08f), 12, 12));
	t->set_color("font_color", "LineEdit", VideoStyle::text());
	t->set_stylebox("panel", "PanelContainer", VideoStyle::box(VideoStyle::panel(), 16, 12));
	t->set_color("font_color", "Label", VideoStyle::text());
	t->set_color("font_color", "CheckBox", VideoStyle::text());
	return t;
}

VideoOverlay::VideoOverlay() {
	main_layer = memnew(CanvasLayer);
	main_layer->set_layer(100);
	add_child(main_layer);

	content = memnew(Control);
	main_layer->add_child(content);
	content->set_theme(_make_theme());

	ColorRect *bg = memnew(ColorRect);
	bg->set_color(VideoStyle::bg());
	bg->set_mouse_filter(Control::MOUSE_FILTER_STOP);
	content->add_child(bg);
	background = bg;

	VideoDock *video_dock = memnew(VideoDock);
	video_dock->set_exit_callback(callable_mp(this, &VideoOverlay::_hide_main));
	content->add_child(video_dock);
	dock = video_dock;

	entry_layer = memnew(CanvasLayer);
	entry_layer->set_layer(99);
	add_child(entry_layer);
	entry_button = memnew(Button);
	entry_button->set_text("Mode Video");
	entry_button->set_custom_minimum_size(Size2(200, 68));
	entry_button->add_theme_font_size_override("font_size", 26);
	VideoStyle::style_primary(entry_button);
	entry_button->connect(SceneStringName(pressed), callable_mp(this, &VideoOverlay::show_main));
	entry_layer->add_child(entry_button);
	entry_layer->set_visible(false);
}

// Mengatur ulang tata letak: HP tegak menumpuk panel di bawah, HP mendatar menaruhnya di kanan.
// Struktur yang diandalkan: dock > kotak utama > [bilah atas, isi, status]; isi > [kiri, panel].
void VideoOverlay::_set_portrait(bool p_portrait) {
	if (dock->get_child_count() == 0) {
		return;
	}
	Control *root = Object::cast_to<Control>(dock->get_child(0));
	if (root == nullptr || root->get_child_count() < 2) {
		return;
	}
	BoxContainer *body = Object::cast_to<BoxContainer>(root->get_child(1));
	if (body == nullptr || body->get_child_count() < 2) {
		return;
	}
	body->set_vertical(p_portrait);
	Control *left = Object::cast_to<Control>(body->get_child(0));
	Control *sheet = Object::cast_to<Control>(body->get_child(1));
	if (left != nullptr) {
		left->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	}
	if (sheet != nullptr) {
		sheet->set_custom_minimum_size(p_portrait ? Size2(0, 480) : Size2(400, 0));
		sheet->set_h_size_flags(p_portrait ? Control::SIZE_EXPAND_FILL : Control::SIZE_FILL);
	}
}

// Skala otomatis: kanvas rancangan diperkecil atau diperbesar sesuai ukuran layar,
// supaya tidak ada bagian yang terpotong.
void VideoOverlay::_apply_scale() {
	Viewport *vp = get_viewport();
	if (vp == nullptr) {
		return;
	}
	const Size2 vs = vp->get_visible_rect().size;
	if (vs.x <= 0.0f || vs.y <= 0.0f) {
		return;
	}
	const bool portrait = vs.y > vs.x;
	const float ref_w = portrait ? 840.0f : 1280.0f;
	const float ref_h = portrait ? 1500.0f : 720.0f;
	const float s = CLAMP(MIN(vs.x / ref_w, vs.y / ref_h), 0.4f, 1.6f);
	content->set_scale(Vector2(s, s));
	content->set_position(Vector2());
	content->set_size(vs / s);
	_set_portrait(portrait);
}

void VideoOverlay::_notification(int p_what) {
	if (p_what == NOTIFICATION_READY) {
		background->set_anchors_and_offsets_preset(Control::PRESET_FULL_RECT);
		dock->set_anchors_and_offsets_preset(Control::PRESET_FULL_RECT);
		entry_button->set_anchors_and_offsets_preset(Control::PRESET_TOP_RIGHT, Control::PRESET_MODE_MINSIZE, 12);
		get_viewport()->connect("size_changed", callable_mp(this, &VideoOverlay::_apply_scale));
		_apply_scale();
	}
}

void VideoOverlay::_hide_main() {
	main_layer->set_visible(false);
	entry_layer->set_visible(true);
}

void VideoOverlay::show_main() {
	main_layer->set_visible(true);
	entry_layer->set_visible(false);
}
