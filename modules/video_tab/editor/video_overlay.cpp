#include "video_overlay.h"

#include "core/object/callable_mp.h"
#include "scene/gui/button.h"
#include "scene/gui/color_rect.h"
#include "scene/main/canvas_layer.h"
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

void VideoOverlay::_notification(int p_what) {
	if (p_what == NOTIFICATION_READY) {
		// Tata letak penuh layar dihitung setelah masuk ke tree.
		content->set_anchors_and_offsets_preset(Control::PRESET_FULL_RECT);
		background->set_anchors_and_offsets_preset(Control::PRESET_FULL_RECT);
		dock->set_anchors_and_offsets_preset(Control::PRESET_FULL_RECT);
		entry_button->set_anchors_and_offsets_preset(Control::PRESET_TOP_RIGHT, Control::PRESET_MODE_MINSIZE, 12);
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
