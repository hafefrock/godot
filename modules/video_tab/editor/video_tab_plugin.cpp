#include "video_tab_plugin.h"

#include "core/input/input_event.h"
#include "core/io/file_access.h"
#include "core/io/json.h"
#include "core/object/callable_mp.h"
#include "core/os/os.h"
#include "scene/gui/box_container.h"
#include "scene/gui/button.h"
#include "scene/gui/check_box.h"
#include "scene/gui/color_picker.h"
#include "scene/gui/label.h"
#include "scene/gui/line_edit.h"
#include "scene/gui/menu_button.h"
#include "scene/gui/option_button.h"
#include "scene/gui/panel_container.h"
#include "scene/gui/popup_menu.h"
#include "scene/gui/scroll_container.h"
#include "scene/gui/separator.h"
#include "scene/gui/spin_box.h"
#include "scene/main/timer.h"
#include "scene/resources/font.h"
#include "scene/scene_string_names.h"
#include "servers/display/display_server.h"
#include "video_paths.h"
#include "video_preview.h"
#include "video_render_panel.h"
#include "video_style.h"

// Adegan disimpan di folder data aplikasi, sehingga sama di Project Manager maupun di dalam proyek.
static String _scene_path() {
	return VideoPaths::file("scene.json");
}

// Waktu dalam bentuk menit:detik.persepuluh, mis. 0:03.5
static String _fmt_time(double p_t) {
	const int total_tenths = (int)Math::round(MAX(p_t, 0.0) * 10.0);
	const int tenths = total_tenths % 10;
	const int secs = (total_tenths / 10) % 60;
	const int mins = total_tenths / 600;
	return vformat("%d:%02d.%d", mins, secs, tenths);
}

// ---------- Pilihan siap pakai untuk cutscene ----------

static const int POSE_COUNT = 9;
static const char *POSE_KEYS[] = { "idle", "talk", "smug", "angry", "panic", "eat", "hold", "walk", "cheer" };
static const char *POSE_NAMES[] = { "Diam", "Bicara", "Sinis", "Marah", "Panik", "Makan", "Pegang", "Jalan", "Sorak" };

static const int PLACE_COUNT = 3;
static const char *PLACE_KEYS[] = { "kiri", "tengah", "kanan" };
static const char *PLACE_NAMES[] = { "Kiri", "Tengah", "Kanan" };
static const double PLACE_X[] = { -2.0, 0.0, 2.0 };
static const double PLACE_ROT[] = { 15.0, 0.0, -15.0 };

static const int SHOT_COUNT = 5;
static const char *SHOT_KEYS[] = { "otomatis", "lebar", "dekat", "belakang", "atas" };
static const char *SHOT_NAMES[] = { "Otomatis (ikut yang bicara)", "Lebar", "Dekat", "Dari belakang", "Dari atas" };

static const char *SPEAKER_COLORS[] = { "#FFD400", "#87CEFA", "#FF9AA2", "#B5EAD7", "#C7CEEA" };
static const char *OUTFIT_COLORS[] = { "#5BB8F0", "#F0A35B", "#7ED957", "#C77DFF" };

static Array _v3(double p_x, double p_y, double p_z) {
	Array a;
	a.push_back(p_x);
	a.push_back(p_y);
	a.push_back(p_z);
	return a;
}

static int _find_key(const char *const *p_keys, int p_count, const String &p_key, int p_default) {
	for (int i = 0; i < p_count; i++) {
		if (p_key == String(p_keys[i])) {
			return i;
		}
	}
	return p_default;
}

// Dialog = teks yang dibacakan (narrate). Waktunya berurutan otomatis.
static bool _is_dialog_dict(const Dictionary &p_item) {
	return String(p_item.get("type", "text")) == "text" && (bool)p_item.get("narrate", false);
}

static bool _is_world_kind(const String &p_kind) {
	return p_kind == "box3d" || p_kind == "model3d" || p_kind == "room3d" || p_kind == "light3d";
}

static Color _clip_color(const Dictionary &p_item) {
	const String kind = p_item.get("type", "text");
	if (kind == "rect") {
		return VideoStyle::clip_rect();
	}
	if (kind == "image") {
		return VideoStyle::clip_image();
	}
	if (kind == "char3d") {
		return VideoStyle::clip_char();
	}
	if (kind == "camera3d") {
		return VideoStyle::clip_camera();
	}
	if (_is_world_kind(kind)) {
		return VideoStyle::clip_world();
	}
	return VideoStyle::clip_text();
}

// Mengisi item kamera sesuai bidikan siap pakai.
static void _apply_shot(Dictionary &p_item, int p_index) {
	p_item["shot"] = String(SHOT_KEYS[p_index]);
	switch (p_index) {
		case 1: {
			p_item["auto"] = false;
			p_item["pos"] = _v3(0, 2.5, 12);
			p_item["look"] = _v3(0, 2.0, 0);
			p_item["fov"] = 55;
		} break;
		case 2: {
			p_item["auto"] = false;
			p_item["pos"] = _v3(0, 2.0, 8);
			p_item["look"] = _v3(0, 1.9, 4.8);
			p_item["fov"] = 45;
		} break;
		case 3: {
			p_item["auto"] = false;
			p_item["pos"] = _v3(0, 2.2, 1.5);
			p_item["look"] = _v3(0, 1.9, 5);
			p_item["fov"] = 55;
		} break;
		case 4: {
			p_item["auto"] = false;
			p_item["pos"] = _v3(0, 9, 8);
			p_item["look"] = _v3(0, 0, 4.8);
			p_item["fov"] = 55;
		} break;
		default: {
			p_item["auto"] = true;
			p_item["pos"] = _v3(0, 1.8, 10.5);
			p_item["look"] = _v3(0, 2.4, 0);
			p_item["fov"] = 55;
		} break;
	}
}

// ---------- Tombol alat ----------

VideoToolButton::VideoToolButton(Icon p_icon, const String &p_label, const Callable &p_action) {
	icon = p_icon;
	label = p_label;
	set_focus_mode(FOCUS_NONE);
	set_custom_minimum_size(p_label.is_empty() ? Size2(72, 72) : Size2(140, 104));
	if (p_action.is_valid()) {
		connect(SceneStringName(pressed), p_action);
	}
}

void VideoToolButton::_notification(int p_what) {
	if (p_what != NOTIFICATION_DRAW) {
		return;
	}
	const Size2 sz = get_size();
	const DrawMode dm = get_draw_mode();
	const bool down = dm == DRAW_PRESSED || dm == DRAW_HOVER_PRESSED;
	if (down) {
		draw_style_box(VideoStyle::box(Color(1, 1, 1, 0.10f), 16, 0), Rect2(Point2(), sz));
	}
	const Color col = down ? VideoStyle::text().darkened(0.25f) : VideoStyle::text();
	if (label.is_empty()) {
		_draw_icon(sz / 2.0f, MIN(sz.x, sz.y) * 0.5f, col);
		return;
	}
	_draw_icon(Point2(sz.x / 2.0f, sz.y * 0.38f), 40.0f, col);
	Ref<Font> font = get_theme_default_font();
	draw_string(font, Point2(0, sz.y - 14.0f), label, HORIZONTAL_ALIGNMENT_CENTER, sz.x, 20, VideoStyle::muted().lerp(col, 0.6f));
}

void VideoToolButton::_draw_icon(const Point2 &p_c, float p_s, const Color &p_col) {
	const float h = p_s / 2.0f;
	const float lw = MAX(3.0f, p_s / 11.0f);
	switch (icon) {
		case ICON_TEXT: {
			draw_line(p_c + Vector2(-h * 0.75f, -h * 0.7f), p_c + Vector2(h * 0.75f, -h * 0.7f), p_col, lw + 1.0f, true);
			draw_line(p_c + Vector2(0, -h * 0.7f), p_c + Vector2(0, h * 0.8f), p_col, lw + 1.0f, true);
		} break;
		case ICON_RECT: {
			draw_rect(Rect2(p_c + Vector2(-h * 0.85f, -h * 0.6f), Size2(h * 1.7f, h * 1.2f)), p_col, false, lw);
		} break;
		case ICON_IMAGE: {
			draw_rect(Rect2(p_c + Vector2(-h * 0.85f, -h * 0.7f), Size2(h * 1.7f, h * 1.4f)), p_col, false, lw);
			Vector<Point2> tri;
			tri.push_back(p_c + Vector2(-h * 0.65f, h * 0.5f));
			tri.push_back(p_c + Vector2(-h * 0.15f, -h * 0.05f));
			tri.push_back(p_c + Vector2(h * 0.2f, h * 0.5f));
			draw_colored_polygon(tri, p_col);
			draw_circle(p_c + Vector2(h * 0.45f, -h * 0.3f), h * 0.16f, p_col);
		} break;
		case ICON_BACKGROUND: {
			draw_rect(Rect2(p_c + Vector2(-h * 0.8f, -h * 0.8f), Size2(h * 1.6f, h * 1.6f)), p_col, false, lw);
			Vector<Point2> half;
			half.push_back(p_c + Vector2(-h * 0.8f, -h * 0.8f));
			half.push_back(p_c + Vector2(-h * 0.8f, h * 0.8f));
			half.push_back(p_c + Vector2(h * 0.8f, h * 0.8f));
			draw_colored_polygon(half, p_col);
		} break;
		case ICON_DURATION: {
			draw_arc(p_c, h * 0.85f, 0.0f, (float)Math::TAU, 40, p_col, lw, true);
			draw_line(p_c, p_c + Vector2(0, -h * 0.5f), p_col, lw, true);
			draw_line(p_c, p_c + Vector2(h * 0.4f, 0), p_col, lw, true);
		} break;
		case ICON_EDIT: {
			draw_line(p_c + Vector2(-h * 0.6f, h * 0.6f), p_c + Vector2(h * 0.55f, -h * 0.55f), p_col, lw * 2.0f, true);
			draw_line(p_c + Vector2(-h * 0.85f, h * 0.9f), p_c + Vector2(-h * 0.3f, h * 0.9f), p_col, lw, true);
		} break;
		case ICON_SPLIT: {
			draw_line(p_c + Vector2(0, -h), p_c + Vector2(0, h), p_col, lw, true);
			draw_rect(Rect2(p_c + Vector2(-h * 0.95f, -h * 0.4f), Size2(h * 0.75f, h * 0.8f)), p_col, false, lw);
			draw_rect(Rect2(p_c + Vector2(h * 0.2f, -h * 0.4f), Size2(h * 0.75f, h * 0.8f)), p_col, false, lw);
		} break;
		case ICON_COPY: {
			draw_rect(Rect2(p_c + Vector2(-h * 0.8f, -h * 0.8f), Size2(h * 1.1f, h * 1.1f)), p_col, false, lw);
			draw_rect(Rect2(p_c + Vector2(-h * 0.3f, -h * 0.3f), Size2(h * 1.1f, h * 1.1f)), p_col, false, lw);
		} break;
		case ICON_DELETE: {
			draw_line(p_c + Vector2(-h * 0.8f, -h * 0.6f), p_c + Vector2(h * 0.8f, -h * 0.6f), p_col, lw, true);
			draw_line(p_c + Vector2(-h * 0.3f, -h * 0.6f), p_c + Vector2(-h * 0.3f, -h * 0.9f), p_col, lw, true);
			draw_line(p_c + Vector2(h * 0.3f, -h * 0.6f), p_c + Vector2(h * 0.3f, -h * 0.9f), p_col, lw, true);
			draw_line(p_c + Vector2(-h * 0.3f, -h * 0.9f), p_c + Vector2(h * 0.3f, -h * 0.9f), p_col, lw, true);
			draw_rect(Rect2(p_c + Vector2(-h * 0.6f, -h * 0.5f), Size2(h * 1.2f, h * 1.4f)), p_col, false, lw);
			draw_line(p_c + Vector2(-h * 0.2f, -h * 0.2f), p_c + Vector2(-h * 0.2f, h * 0.6f), p_col, lw * 0.7f, true);
			draw_line(p_c + Vector2(h * 0.2f, -h * 0.2f), p_c + Vector2(h * 0.2f, h * 0.6f), p_col, lw * 0.7f, true);
		} break;
		case ICON_BACK: {
			draw_line(p_c + Vector2(h * 0.3f, -h * 0.8f), p_c + Vector2(-h * 0.4f, 0), p_col, lw + 1.0f, true);
			draw_line(p_c + Vector2(-h * 0.4f, 0), p_c + Vector2(h * 0.3f, h * 0.8f), p_col, lw + 1.0f, true);
		} break;
		case ICON_CLOSE: {
			draw_line(p_c + Vector2(-h * 0.6f, -h * 0.6f), p_c + Vector2(h * 0.6f, h * 0.6f), p_col, lw, true);
			draw_line(p_c + Vector2(h * 0.6f, -h * 0.6f), p_c + Vector2(-h * 0.6f, h * 0.6f), p_col, lw, true);
		} break;
		case ICON_PLAY: {
			Vector<Point2> tri;
			tri.push_back(p_c + Vector2(-h * 0.5f, -h * 0.8f));
			tri.push_back(p_c + Vector2(h * 0.8f, 0));
			tri.push_back(p_c + Vector2(-h * 0.5f, h * 0.8f));
			draw_colored_polygon(tri, p_col);
		} break;
		case ICON_PAUSE: {
			draw_rect(Rect2(p_c + Vector2(-h * 0.55f, -h * 0.7f), Size2(h * 0.4f, h * 1.4f)), p_col);
			draw_rect(Rect2(p_c + Vector2(h * 0.15f, -h * 0.7f), Size2(h * 0.4f, h * 1.4f)), p_col);
		} break;
		case ICON_UNDO: {
			const Point2 ctr = p_c + Vector2(0, h * 0.1f);
			draw_arc(ctr, h * 0.6f, -(float)Math::PI, (float)Math::PI * 0.25f, 24, p_col, lw, true);
			const Point2 tip = ctr + Vector2(-h * 0.6f, 0);
			Vector<Point2> head;
			head.push_back(tip + Vector2(-h * 0.3f, 0));
			head.push_back(tip + Vector2(h * 0.3f, 0));
			head.push_back(tip + Vector2(0, h * 0.45f));
			draw_colored_polygon(head, p_col);
		} break;
		case ICON_REDO: {
			const Point2 ctr = p_c + Vector2(0, h * 0.1f);
			draw_arc(ctr, h * 0.6f, (float)Math::PI * 0.75f, (float)Math::TAU, 24, p_col, lw, true);
			const Point2 tip = ctr + Vector2(h * 0.6f, 0);
			Vector<Point2> head;
			head.push_back(tip + Vector2(-h * 0.3f, 0));
			head.push_back(tip + Vector2(h * 0.3f, 0));
			head.push_back(tip + Vector2(0, h * 0.45f));
			draw_colored_polygon(head, p_col);
		} break;
		case ICON_CHAR: {
			draw_circle(p_c + Vector2(0, -h * 0.5f), h * 0.32f, p_col);
			draw_rect(Rect2(p_c + Vector2(-h * 0.5f, -h * 0.1f), Size2(h * 1.0f, h * 0.75f)), p_col);
			draw_line(p_c + Vector2(-h * 0.25f, h * 0.65f), p_c + Vector2(-h * 0.25f, h * 0.95f), p_col, lw, true);
			draw_line(p_c + Vector2(h * 0.25f, h * 0.65f), p_c + Vector2(h * 0.25f, h * 0.95f), p_col, lw, true);
		} break;
		case ICON_CAMERA: {
			draw_rect(Rect2(p_c + Vector2(-h * 0.9f, -h * 0.5f), Size2(h * 1.3f, h * 1.0f)), p_col, false, lw);
			Vector<Point2> lens;
			lens.push_back(p_c + Vector2(h * 0.5f, -h * 0.1f));
			lens.push_back(p_c + Vector2(h * 0.95f, -h * 0.45f));
			lens.push_back(p_c + Vector2(h * 0.95f, h * 0.45f));
			lens.push_back(p_c + Vector2(h * 0.5f, h * 0.1f));
			draw_colored_polygon(lens, p_col);
		} break;
		case ICON_DIALOG: {
			draw_rect(Rect2(p_c + Vector2(-h * 0.9f, -h * 0.7f), Size2(h * 1.8f, h * 1.2f)), p_col, false, lw);
			Vector<Point2> tail;
			tail.push_back(p_c + Vector2(-h * 0.4f, h * 0.45f));
			tail.push_back(p_c + Vector2(-h * 0.5f, h * 0.95f));
			tail.push_back(p_c + Vector2(h * 0.1f, h * 0.45f));
			draw_colored_polygon(tail, p_col);
			draw_line(p_c + Vector2(-h * 0.5f, -h * 0.25f), p_c + Vector2(h * 0.5f, -h * 0.25f), p_col, lw * 0.7f, true);
			draw_line(p_c + Vector2(-h * 0.5f, h * 0.1f), p_c + Vector2(h * 0.2f, h * 0.1f), p_col, lw * 0.7f, true);
		} break;
		case ICON_UP: {
			draw_line(p_c + Vector2(-h * 0.7f, h * 0.3f), p_c + Vector2(0, -h * 0.4f), p_col, lw + 1.0f, true);
			draw_line(p_c + Vector2(0, -h * 0.4f), p_c + Vector2(h * 0.7f, h * 0.3f), p_col, lw + 1.0f, true);
		} break;
		case ICON_DOWN: {
			draw_line(p_c + Vector2(-h * 0.7f, -h * 0.3f), p_c + Vector2(0, h * 0.4f), p_col, lw + 1.0f, true);
			draw_line(p_c + Vector2(0, h * 0.4f), p_c + Vector2(h * 0.7f, -h * 0.3f), p_col, lw + 1.0f, true);
		} break;
	}
}

// ---------- Timeline ----------

void VideoTimeline::_notification(int p_what) {
	if (p_what != NOTIFICATION_DRAW || dock == nullptr) {
		return;
	}
	Ref<Font> font = get_theme_default_font();
	const double dur = MAX(dock->get_duration(), 0.1);
	const float w = get_size().x;
	const float h = get_size().y;

	draw_rect(Rect2(Vector2(), get_size()), VideoStyle::panel());

	// Penggaris waktu.
	double step = 1.0;
	if (dur > 30.0) {
		step = 5.0;
	} else if (dur > 12.0) {
		step = 2.0;
	}
	for (double t = 0.0; t <= dur; t += step) {
		const float x = w * t / dur;
		draw_line(Vector2(x, TOP - 10.0f), Vector2(x, h), Color(1, 1, 1, 0.06));
		draw_string(font, Vector2(x + 4, 28), itos((int)t) + "s", HORIZONTAL_ALIGNMENT_LEFT, -1, 18, Color(1, 1, 1, 0.55));
	}
	draw_line(Vector2(0, TOP - 2.0f), Vector2(w, TOP - 2.0f), Color(1, 1, 1, 0.10));

	Array &items = dock->get_items();
	if (items.is_empty()) {
		draw_string(font, Point2(0, TOP + 56.0f), "Belum ada klip. Ketuk Karakter, Kamera, atau Dialog di bawah.", HORIZONTAL_ALIGNMENT_CENTER, w, 22, VideoStyle::muted());
	}

	for (int i = 0; i < items.size(); i++) {
		Dictionary it = items[i];
		const float y = TOP + i * ROW_H;
		const float x1 = w * (double)it.get("start", 0.0) / dur;
		const float x2 = w * (double)it.get("end", dur) / dur;
		const Rect2 r(x1, y + 4.0f, MAX(x2 - x1, 14.0f), ROW_H - 10.0f);
		const Color col = _clip_color(it);
		const bool sel = i == dock->get_selected();
		Ref<StyleBoxFlat> sb = VideoStyle::box(col, 12, 0);
		if (sel) {
			sb->set_border_width_all(3);
			sb->set_border_color(Color(1, 1, 1));
		}
		draw_style_box(sb, r);
		const float pad = sel ? 22.0f : 10.0f;
		draw_string(font, Vector2(r.position.x + pad, r.position.y + r.size.y / 2.0f + 7.0f), dock->item_label(it), HORIZONTAL_ALIGNMENT_LEFT, MAX(r.size.x - pad * 2.0f, 10.0f), 18, Color(1, 1, 1, 0.97f));
		if (sel) {
			const float hw = 14.0f;
			draw_style_box(VideoStyle::box(Color(1, 1, 1), 7, 0), Rect2(r.position.x, r.position.y, hw, r.size.y));
			draw_style_box(VideoStyle::box(Color(1, 1, 1), 7, 0), Rect2(r.position.x + r.size.x - hw, r.position.y, hw, r.size.y));
			const Color grip(0.1, 0.1, 0.12);
			draw_line(Vector2(r.position.x + hw / 2.0f, r.position.y + r.size.y * 0.3f), Vector2(r.position.x + hw / 2.0f, r.position.y + r.size.y * 0.7f), grip, 2.0f);
			draw_line(Vector2(r.position.x + r.size.x - hw / 2.0f, r.position.y + r.size.y * 0.3f), Vector2(r.position.x + r.size.x - hw / 2.0f, r.position.y + r.size.y * 0.7f), grip, 2.0f);
		}
	}

	// Garis putih penunjuk waktu.
	const float px = w * CLAMP(dock->get_time() / dur, 0.0, 1.0);
	draw_line(Vector2(px, 0), Vector2(px, h), Color(1, 1, 1), 3.0f);
	draw_circle(Vector2(px, 10), 9.0f, Color(1, 1, 1));
}

void VideoTimeline::gui_input(const Ref<InputEvent> &p_event) {
	if (dock == nullptr) {
		return;
	}
	const double dur = MAX(dock->get_duration(), 0.1);
	Array &items = dock->get_items();

	Ref<InputEventMouseButton> mb = p_event;
	if (mb.is_valid() && mb->get_button_index() == MouseButton::LEFT) {
		if (mb->is_pressed()) {
			accept_event();
			const Vector2 pos = mb->get_position();
			if (pos.y < TOP) {
				mode = DRAG_SCRUB;
				dock->set_time(CLAMP(pos.x / get_size().x * dur, 0.0, dur));
				return;
			}
			const int row = (int)((pos.y - TOP) / ROW_H);
			if (row < 0 || row >= items.size()) {
				dock->select_item(-1);
				return;
			}
			Dictionary it = items[row];
			const float x1 = get_size().x * (double)it.get("start", 0.0) / dur;
			const float x2 = get_size().x * (double)it.get("end", dur) / dur;
			dock->select_item(row);
			// Batang dialog berurutan otomatis: hanya dipilih, tidak digeser.
			if (dock->is_dialog(row)) {
				mode = DRAG_NONE;
				return;
			}
			drag_row = row;
			const double tpos = pos.x / get_size().x * dur;
			const float hz = MIN(HANDLE, (x2 - x1) / 3.0f);
			if (pos.x <= x1 + hz) {
				mode = DRAG_TRIM_START;
			} else if (pos.x >= x2 - hz) {
				mode = DRAG_TRIM_END;
			} else {
				mode = DRAG_MOVE;
				drag_dx = tpos - (double)it.get("start", 0.0);
			}
			dock->begin_edit();
		} else {
			mode = DRAG_NONE;
		}
		return;
	}

	Ref<InputEventMouseMotion> mm = p_event;
	if (mm.is_valid() && mode != DRAG_NONE) {
		accept_event();
		const double tpos = CLAMP(mm->get_position().x / get_size().x * dur, 0.0, dur);
		if (mode == DRAG_SCRUB) {
			dock->set_time(tpos);
			return;
		}
		if (drag_row < 0 || drag_row >= items.size()) {
			return;
		}
		Dictionary it = items[drag_row];
		const double t_start = it.get("start", 0.0);
		const double t_end = it.get("end", dur);
		if (mode == DRAG_MOVE) {
			const double length = t_end - t_start;
			const double new_start = CLAMP(tpos - drag_dx, 0.0, MAX(dur - length, 0.0));
			it["start"] = Math::snapped(new_start, 0.1);
			it["end"] = Math::snapped(new_start + length, 0.1);
		} else if (mode == DRAG_TRIM_START) {
			it["start"] = Math::snapped(MIN(tpos, t_end - 0.2), 0.1);
		} else if (mode == DRAG_TRIM_END) {
			it["end"] = Math::snapped(MAX(tpos, t_start + 0.2), 0.1);
		}
		dock->timeline_changed();
	}
}

// ---------- Dock ----------

Button *VideoDock::_make_button(const String &p_text, const Callable &p_action, bool p_primary) {
	Button *b = memnew(Button);
	b->set_text(p_text);
	b->set_custom_minimum_size(Size2(0, 52));
	b->connect(SceneStringName(pressed), p_action);
	if (p_primary) {
		VideoStyle::style_primary(b);
	}
	return b;
}

VideoToolButton *VideoDock::_make_tool(VideoToolButton::Icon p_icon, const String &p_label, const Callable &p_action) {
	VideoToolButton *b = memnew(VideoToolButton(p_icon, p_label, p_action));
	b->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	return b;
}

Label *VideoDock::_make_caption(VBoxContainer *p_parent, const String &p_text, bool p_accent) {
	Label *l = memnew(Label);
	l->set_text(p_text);
	l->add_theme_color_override("font_color", p_accent ? VideoStyle::accent() : VideoStyle::muted());
	p_parent->add_child(l);
	return l;
}

OptionButton *VideoDock::_make_option(VBoxContainer *p_parent, const String &p_caption) {
	_make_caption(p_parent, p_caption);
	OptionButton *o = memnew(OptionButton);
	o->set_custom_minimum_size(Size2(0, 52));
	o->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	o->set_fit_to_longest_item(false);
	p_parent->add_child(o);
	return o;
}

SpinBox *VideoDock::_make_spin(VBoxContainer *p_parent, const String &p_caption, double p_min, double p_max, double p_step, int p_field) {
	_make_caption(p_parent, p_caption);
	SpinBox *s = memnew(SpinBox);
	s->set_min(p_min);
	s->set_max(p_max);
	s->set_step(p_step);
	s->set_allow_greater(true);
	s->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	s->connect(SceneStringName(value_changed), callable_mp(this, &VideoDock::_on_num).bind(p_field));
	p_parent->add_child(s);
	return s;
}

VideoDock::VideoDock() {
	set_name("Video");
	meta["duration"] = 10.0;
	meta["background"] = "#101A2B";
	meta["language"] = "id";

	add_theme_constant_override("margin_left", 10);
	add_theme_constant_override("margin_right", 10);
	add_theme_constant_override("margin_top", 10);
	add_theme_constant_override("margin_bottom", 10);

	VBoxContainer *root = memnew(VBoxContainer);
	root->add_theme_constant_override("separation", 8);
	add_child(root);

	// Bilah atas: judul, menu proyek, Render. Tidak ada lagi tombol ke editor game;
	// editor Godot hanya lewat menu Proyek (lanjutan).
	HBoxContainer *top = memnew(HBoxContainer);
	top->add_theme_constant_override("separation", 8);
	root->add_child(top);
	Label *title = memnew(Label);
	title->set_text("Video AI");
	title->add_theme_color_override("font_color", VideoStyle::accent());
	title->add_theme_font_size_override("font_size", 28);
	title->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	title->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_LEFT);
	title->set_vertical_alignment(VERTICAL_ALIGNMENT_CENTER);
	top->add_child(title);
	MenuButton *project_menu = memnew(MenuButton);
	project_menu->set_text("Proyek");
	project_menu->set_custom_minimum_size(Size2(0, 52));
	project_menu->get_popup()->add_item("Muat scene.json", 0);
	project_menu->get_popup()->add_item("Simpan", 1);
	project_menu->get_popup()->add_item("Salin JSON", 2);
	project_menu->get_popup()->add_separator();
	project_menu->get_popup()->add_item("Editor Godot (lanjutan)", 3);
	project_menu->get_popup()->connect("id_pressed", callable_mp(this, &VideoDock::_on_project_menu));
	top->add_child(project_menu);
	top->add_child(_make_button("Render", callable_mp(this, &VideoDock::_on_render), true));

	// Isi: HP tegak menumpuk atas-bawah, HP mendatar kiri-kanan (diatur set_portrait).
	body = memnew(BoxContainer);
	body->set_vertical(true);
	body->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	body->add_theme_constant_override("separation", 10);
	root->add_child(body);

	// Kolom pratinjau: pratinjau besar, lalu waktu, putar, urung/ulang.
	left_col = memnew(VBoxContainer);
	left_col->add_theme_constant_override("separation", 6);
	body->add_child(left_col);

	preview = memnew(VideoPreview);
	preview->set_dock(this);
	preview->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	left_col->add_child(preview);

	HBoxContainer *transport = memnew(HBoxContainer);
	transport->add_theme_constant_override("separation", 8);
	left_col->add_child(transport);
	time_label = memnew(Label);
	time_label->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	time_label->set_vertical_alignment(VERTICAL_ALIGNMENT_CENTER);
	time_label->add_theme_color_override("font_color", VideoStyle::muted());
	transport->add_child(time_label);
	play_button = memnew(VideoToolButton(VideoToolButton::ICON_PLAY, String(), callable_mp(this, &VideoDock::_on_play)));
	play_button->set_custom_minimum_size(Size2(96, 72));
	transport->add_child(play_button);
	HBoxContainer *history_row = memnew(HBoxContainer);
	history_row->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	history_row->set_alignment(BoxContainer::ALIGNMENT_END);
	transport->add_child(history_row);
	history_row->add_child(memnew(VideoToolButton(VideoToolButton::ICON_UNDO, String(), callable_mp(this, &VideoDock::_on_undo))));
	history_row->add_child(memnew(VideoToolButton(VideoToolButton::ICON_REDO, String(), callable_mp(this, &VideoDock::_on_redo))));

	// Kolom edit: panggung (timeline atau panel) dan bilah alat di dasar.
	right_col = memnew(VBoxContainer);
	right_col->add_theme_constant_override("separation", 8);
	body->add_child(right_col);

	VBoxContainer *stage = memnew(VBoxContainer);
	stage->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	right_col->add_child(stage);

	timeline_scroll = memnew(ScrollContainer);
	timeline_scroll->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	timeline_scroll->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
	stage->add_child(timeline_scroll);
	timeline = memnew(VideoTimeline);
	timeline->set_dock(this);
	timeline->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	timeline_scroll->add_child(timeline);

	// Panel yang naik dari bawah (menggantikan timeline selagi terbuka).
	sheet = memnew(PanelContainer);
	sheet->add_theme_style_override("panel", VideoStyle::box_top(VideoStyle::panel2(), 24, 14));
	sheet->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	sheet->set_visible(false);
	stage->add_child(sheet);
	VBoxContainer *sheet_col = memnew(VBoxContainer);
	sheet_col->add_theme_constant_override("separation", 6);
	sheet->add_child(sheet_col);
	HBoxContainer *sheet_head = memnew(HBoxContainer);
	sheet_col->add_child(sheet_head);
	sheet_title = memnew(Label);
	sheet_title->add_theme_color_override("font_color", VideoStyle::accent());
	sheet_title->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	sheet_title->set_vertical_alignment(VERTICAL_ALIGNMENT_CENTER);
	sheet_head->add_child(sheet_title);
	sheet_head->add_child(memnew(VideoToolButton(VideoToolButton::ICON_CLOSE, String(), callable_mp(this, &VideoDock::_open_sheet).bind((int)SHEET_NONE))));
	ScrollContainer *sheet_scroll = memnew(ScrollContainer);
	sheet_scroll->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	sheet_scroll->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
	sheet_col->add_child(sheet_scroll);
	VBoxContainer *box = memnew(VBoxContainer);
	box->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	box->add_theme_constant_override("separation", 8);
	sheet_scroll->add_child(box);

	// Isi panel: teks, kotak, gambar (properti umum).
	props_box = memnew(VBoxContainer);
	props_box->add_theme_constant_override("separation", 8);
	box->add_child(props_box);
	f_text_label = _make_caption(props_box, "Teks");
	f_text = memnew(LineEdit);
	f_text->connect(SceneStringName(text_changed), callable_mp(this, &VideoDock::_on_text));
	props_box->add_child(f_text);
	f_narrate = memnew(CheckBox);
	f_narrate->set_text("Dibacakan (narasi)");
	f_narrate->connect("toggled", callable_mp(this, &VideoDock::_on_narrate));
	props_box->add_child(f_narrate);
	f_start = _make_spin(props_box, "Mulai (detik)", 0.0, 600.0, 0.1, FIELD_START);
	f_end = _make_spin(props_box, "Selesai (detik)", 0.0, 600.0, 0.1, FIELD_END);
	f_x = _make_spin(props_box, "Posisi x", -2000.0, 4000.0, 1.0, FIELD_X);
	f_y = _make_spin(props_box, "Posisi y", -2000.0, 4000.0, 1.0, FIELD_Y);
	f_size = _make_spin(props_box, "Ukuran huruf", 8.0, 400.0, 1.0, FIELD_SIZE);
	_make_caption(props_box, "Warna");
	f_color = memnew(ColorPickerButton);
	f_color->set_custom_minimum_size(Size2(0, 48));
	f_color->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	f_color->connect("color_changed", callable_mp(this, &VideoDock::_on_color));
	props_box->add_child(f_color);

	// Isi panel: karakter.
	char_box = memnew(VBoxContainer);
	char_box->add_theme_constant_override("separation", 8);
	box->add_child(char_box);
	_make_caption(char_box, "Nama karakter (huruf kecil, tanpa spasi)");
	c_name = memnew(LineEdit);
	c_name->connect(SceneStringName(text_changed), callable_mp(this, &VideoDock::_on_char_name));
	char_box->add_child(c_name);
	c_pose = _make_option(char_box, "Pose dasar");
	for (int pi = 0; pi < POSE_COUNT; pi++) {
		c_pose->add_item(String(POSE_NAMES[pi]));
	}
	c_pose->connect("item_selected", callable_mp(this, &VideoDock::_on_char_pose));
	c_place = _make_option(char_box, "Posisi di trotoar");
	for (int li = 0; li < PLACE_COUNT; li++) {
		c_place->add_item(String(PLACE_NAMES[li]));
	}
	c_place->connect("item_selected", callable_mp(this, &VideoDock::_on_char_place));
	_make_caption(char_box, "Warna baju");
	c_outfit = memnew(ColorPickerButton);
	c_outfit->set_custom_minimum_size(Size2(0, 48));
	c_outfit->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	c_outfit->connect("color_changed", callable_mp(this, &VideoDock::_on_char_outfit));
	char_box->add_child(c_outfit);

	// Isi panel: kamera.
	camera_box = memnew(VBoxContainer);
	camera_box->add_theme_constant_override("separation", 8);
	box->add_child(camera_box);
	k_shot = _make_option(camera_box, "Bidikan kamera");
	for (int si = 0; si < SHOT_COUNT; si++) {
		k_shot->add_item(String(SHOT_NAMES[si]));
	}
	k_shot->connect("item_selected", callable_mp(this, &VideoDock::_on_cam_shot));

	// Isi panel: dialog.
	dialog_box = memnew(VBoxContainer);
	dialog_box->add_theme_constant_override("separation", 8);
	box->add_child(dialog_box);
	_make_caption(dialog_box, "Kalimat");
	d_text = memnew(LineEdit);
	d_text->connect(SceneStringName(text_changed), callable_mp(this, &VideoDock::_on_dlg_text));
	dialog_box->add_child(d_text);
	d_speaker = _make_option(dialog_box, "Siapa yang bicara");
	d_speaker->connect("item_selected", callable_mp(this, &VideoDock::_on_dlg_speaker));
	d_pose = _make_option(dialog_box, "Ekspresi saat bicara");
	d_pose->add_item("(pose dasar)");
	for (int di = 0; di < POSE_COUNT; di++) {
		d_pose->add_item(String(POSE_NAMES[di]));
	}
	d_pose->connect("item_selected", callable_mp(this, &VideoDock::_on_dlg_pose));

	// Catatan untuk benda dunia 3D (jalan, gedung, lampu): belum bisa diedit di sini.
	world_note = memnew(Label);
	world_note->set_text("Benda dunia 3D, belum bisa diedit.");
	world_note->add_theme_color_override("font_color", VideoStyle::muted());
	box->add_child(world_note);

	// Isi panel: proyek (durasi, warna latar) dan render lewat GitHub.
	project_box = memnew(VBoxContainer);
	project_box->add_theme_constant_override("separation", 8);
	box->add_child(project_box);
	_make_caption(project_box, "Durasi (detik)");
	f_duration = memnew(SpinBox);
	f_duration->set_min(1.0);
	f_duration->set_max(600.0);
	f_duration->set_step(0.5);
	f_duration->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	f_duration->connect(SceneStringName(value_changed), callable_mp(this, &VideoDock::_on_duration));
	project_box->add_child(f_duration);
	_make_caption(project_box, "Warna latar");
	f_bg = memnew(ColorPickerButton);
	f_bg->set_custom_minimum_size(Size2(0, 48));
	f_bg->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	f_bg->connect("color_changed", callable_mp(this, &VideoDock::_on_bg_color));
	project_box->add_child(f_bg);
	project_box->add_child(memnew(HSeparator));
	render_panel = memnew(VideoRenderPanel(this));
	project_box->add_child(render_panel);

	// Bilah alat bawah: alat umum, atau alat item bila ada yang terpilih.
	PanelContainer *tool_panel = memnew(PanelContainer);
	tool_panel->add_theme_style_override("panel", VideoStyle::box(VideoStyle::panel(), 18, 6));
	right_col->add_child(tool_panel);

	main_tools = memnew(ScrollContainer);
	main_tools->set_vertical_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
	main_tools->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_SHOW_NEVER);
	tool_panel->add_child(main_tools);
	HBoxContainer *mt = memnew(HBoxContainer);
	mt->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	mt->add_theme_constant_override("separation", 6);
	main_tools->add_child(mt);
	mt->add_child(_make_tool(VideoToolButton::ICON_CHAR, "Karakter", callable_mp(this, &VideoDock::_add_item).bind((int)KIND_CHAR)));
	mt->add_child(_make_tool(VideoToolButton::ICON_CAMERA, "Kamera", callable_mp(this, &VideoDock::_add_item).bind((int)KIND_CAMERA)));
	mt->add_child(_make_tool(VideoToolButton::ICON_DIALOG, "Dialog", callable_mp(this, &VideoDock::_add_item).bind((int)KIND_DIALOG)));
	mt->add_child(_make_tool(VideoToolButton::ICON_TEXT, "Teks", callable_mp(this, &VideoDock::_add_item).bind((int)KIND_TEXT)));
	mt->add_child(_make_tool(VideoToolButton::ICON_RECT, "Kotak", callable_mp(this, &VideoDock::_add_item).bind((int)KIND_RECT)));
	mt->add_child(_make_tool(VideoToolButton::ICON_IMAGE, "Gambar", callable_mp(this, &VideoDock::_add_item).bind((int)KIND_IMAGE)));
	mt->add_child(_make_tool(VideoToolButton::ICON_BACKGROUND, "Latar", callable_mp(this, &VideoDock::_open_sheet).bind((int)SHEET_PROJECT)));
	mt->add_child(_make_tool(VideoToolButton::ICON_DURATION, "Durasi", callable_mp(this, &VideoDock::_open_sheet).bind((int)SHEET_PROJECT)));

	item_tools = memnew(ScrollContainer);
	item_tools->set_vertical_scroll_mode(ScrollContainer::SCROLL_MODE_DISABLED);
	item_tools->set_horizontal_scroll_mode(ScrollContainer::SCROLL_MODE_SHOW_NEVER);
	tool_panel->add_child(item_tools);
	HBoxContainer *it_row = memnew(HBoxContainer);
	it_row->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	it_row->add_theme_constant_override("separation", 6);
	item_tools->add_child(it_row);
	it_row->add_child(_make_tool(VideoToolButton::ICON_BACK, "Kembali", callable_mp(this, &VideoDock::select_item).bind(-1)));
	it_row->add_child(_make_tool(VideoToolButton::ICON_EDIT, "Edit", callable_mp(this, &VideoDock::_open_sheet).bind((int)SHEET_ITEM)));
	it_row->add_child(_make_tool(VideoToolButton::ICON_UP, "Naik", callable_mp(this, &VideoDock::_move_item).bind(-1)));
	it_row->add_child(_make_tool(VideoToolButton::ICON_DOWN, "Turun", callable_mp(this, &VideoDock::_move_item).bind(1)));
	it_row->add_child(_make_tool(VideoToolButton::ICON_SPLIT, "Pisah", callable_mp(this, &VideoDock::_split_item)));
	it_row->add_child(_make_tool(VideoToolButton::ICON_COPY, "Salin", callable_mp(this, &VideoDock::_duplicate_item)));
	it_row->add_child(_make_tool(VideoToolButton::ICON_DELETE, "Hapus", callable_mp(this, &VideoDock::_delete_item)));

	// Status.
	status = memnew(Label);
	status->add_theme_color_override("font_color", VideoStyle::muted());
	root->add_child(status);

	// Pewaktu: putar dan simpan otomatis.
	play_timer = memnew(Timer);
	play_timer->set_wait_time(1.0 / 30.0);
	play_timer->connect("timeout", callable_mp(this, &VideoDock::_on_tick));
	add_child(play_timer);
	save_timer = memnew(Timer);
	save_timer->set_one_shot(true);
	save_timer->set_wait_time(1.0);
	save_timer->connect("timeout", callable_mp(this, &VideoDock::_save_scene));
	add_child(save_timer);

	set_portrait(true);
	_open_sheet(SHEET_NONE);
	_load_scene();
}

void VideoDock::set_portrait(bool p_portrait) {
	portrait = p_portrait;
	body->set_vertical(p_portrait);
	preview->set_custom_minimum_size(Size2(0, p_portrait ? 470 : 200));
	left_col->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	left_col->set_v_size_flags(p_portrait ? Control::SIZE_FILL : Control::SIZE_EXPAND_FILL);
	left_col->set_stretch_ratio(1.4f);
	right_col->set_h_size_flags(Control::SIZE_EXPAND_FILL);
	right_col->set_v_size_flags(Control::SIZE_EXPAND_FILL);
	right_col->set_stretch_ratio(1.0f);
	right_col->set_custom_minimum_size(p_portrait ? Size2() : Size2(520, 0));
}

// ---------- Data ----------

double VideoDock::get_duration() const {
	return (double)meta.get("duration", 10.0);
}

Color VideoDock::get_background() const {
	return Color::html(String(meta.get("background", "#000000")));
}

bool VideoDock::_valid_sel() const {
	return selected >= 0 && selected < items.size();
}

bool VideoDock::is_dialog(int p_index) const {
	if (p_index < 0 || p_index >= items.size()) {
		return false;
	}
	Dictionary it = items[p_index];
	return _is_dialog_dict(it);
}

// Warna dialog menurut urutan karakter (karakter pertama kuning, kedua biru muda, dst.).
String VideoDock::_speaker_color(const String &p_name) const {
	int n = 0;
	for (int i = 0; i < items.size(); i++) {
		Dictionary o = items[i];
		if (String(o.get("type", "")) != "char3d") {
			continue;
		}
		if (String(o.get("name", "")) == p_name) {
			break;
		}
		n++;
	}
	return String(SPEAKER_COLORS[n % 5]);
}

String VideoDock::item_label(const Dictionary &p_item) const {
	const String kind = p_item.get("type", "text");
	if (kind == "text") {
		const String t = p_item.get("text", "");
		const String sp = p_item.get("speaker", "");
		if (!sp.is_empty()) {
			return sp + ": " + t;
		}
		return t;
	}
	if (kind == "image") {
		return "gambar: " + String(p_item.get("src", ""));
	}
	if (kind == "char3d") {
		return "karakter: " + String(p_item.get("name", ""));
	}
	if (kind == "camera3d") {
		const int idx = _find_key(SHOT_KEYS, SHOT_COUNT, String(p_item.get("shot", "otomatis")), 0);
		return String("kamera: ") + SHOT_NAMES[idx];
	}
	if (_is_world_kind(kind)) {
		return "dunia: " + kind;
	}
	return "kotak";
}

void VideoDock::_say(const String &p_text) {
	status->set_text(p_text);
}

String VideoDock::_to_json() const {
	Dictionary data = meta.duplicate();
	data["items"] = items;
	return JSON::stringify(data, "  ", false);
}

void VideoDock::_apply_scene(const Dictionary &p_scene) {
	items.clear();
	meta.clear();
	meta["duration"] = 10.0;
	meta["background"] = "#101A2B";
	meta["language"] = "id";
	Array keys = p_scene.keys();
	for (int i = 0; i < keys.size(); i++) {
		if (String(keys[i]) != "items") {
			meta[keys[i]] = p_scene[keys[i]];
		}
	}
	Array arr = p_scene.get("items", Array());
	for (int i = 0; i < arr.size(); i++) {
		if (arr[i].get_type() == Variant::DICTIONARY) {
			items.push_back(arr[i]);
		}
	}
	selected = -1;
	preview->clear_cache();
	_reflow_dialog();
	_fill_project();
	_refresh();
	set_time(MIN(current_time, get_duration()));
}

void VideoDock::_load_scene() {
	const String path = _scene_path();
	if (FileAccess::exists(path)) {
		String raw = FileAccess::get_file_as_string(path);
		raw = raw.replace("\\[", "[").replace("\\]", "]");
		Variant parsed = JSON::parse_string(raw);
		if (parsed.get_type() == Variant::DICTIONARY) {
			_apply_scene(parsed);
			_say(vformat("Dimuat: %d item", items.size()));
			return;
		}
		_say("scene.json tidak valid, mulai kosong");
	} else {
		_say("Proyek baru (belum ada scene.json)");
	}
	_apply_scene(Dictionary());
}

void VideoDock::_save_scene() {
	Ref<FileAccess> f = FileAccess::open(_scene_path(), FileAccess::WRITE);
	if (f.is_null()) {
		_say("Gagal menyimpan");
		return;
	}
	f->store_string(_to_json());
	f->close();
	_say("Tersimpan");
}

void VideoDock::_copy_json() {
	DisplayServer::get_singleton()->clipboard_set(_to_json());
	_say("JSON disalin.");
}

void VideoDock::_schedule_save() {
	save_timer->start();
}

// ---------- Urung / ulang ----------

void VideoDock::_snapshot() {
	history.push_back(_to_json());
	if (history.size() > 60) {
		history.remove_at(0);
	}
	redo_stack.clear();
}

void VideoDock::_snapshot_soon() {
	const uint64_t now = OS::get_singleton()->get_ticks_msec();
	if (now - last_snap_ms > 800) {
		_snapshot();
	}
	last_snap_ms = now;
}

void VideoDock::_restore(const String &p_json) {
	Variant parsed = JSON::parse_string(p_json);
	if (parsed.get_type() == Variant::DICTIONARY) {
		_apply_scene(parsed);
		_schedule_save();
	}
}

void VideoDock::_on_undo() {
	if (history.is_empty()) {
		return;
	}
	redo_stack.push_back(_to_json());
	const String prev = history[history.size() - 1];
	history.remove_at(history.size() - 1);
	_restore(prev);
}

void VideoDock::_on_redo() {
	if (redo_stack.is_empty()) {
		return;
	}
	history.push_back(_to_json());
	const String next = redo_stack[redo_stack.size() - 1];
	redo_stack.remove_at(redo_stack.size() - 1);
	_restore(next);
}

// ---------- Item ----------

// Dialog disusun berurutan: tiap kalimat mulai setelah kalimat sebelumnya selesai.
// Lama kalimat hanya perkiraan dari panjang teks; saat render, durasi sebenarnya dihitung dari suara.
void VideoDock::_reflow_dialog() {
	double t = 0.0;
	bool any = false;
	for (int i = 0; i < items.size(); i++) {
		Dictionary it = items[i];
		if (!_is_dialog_dict(it)) {
			continue;
		}
		any = true;
		const String tx = it.get("text", "");
		const double len = MAX(1.5, tx.length() * 0.07);
		it["start"] = Math::snapped(t, 0.1);
		it["end"] = Math::snapped(t + len, 0.1);
		t += len;
	}
	if (any) {
		meta["duration"] = MAX(3.0, Math::ceil(t + 1.0));
	}
	_fill_project();
	set_time(current_time);
}

void VideoDock::_add_item(int p_kind) {
	// Hanya satu kamera dalam adegan: kalau sudah ada, pilih saja.
	if (p_kind == KIND_CAMERA) {
		for (int j = 0; j < items.size(); j++) {
			Dictionary c = items[j];
			if (String(c.get("type", "")) == "camera3d") {
				select_item(j);
				_say("Adegan hanya punya satu kamera. Ketuk Edit untuk mengubah bidikannya.");
				return;
			}
		}
	}
	_snapshot();
	const double start = Math::snapped(current_time, 0.1);
	const double end = Math::snapped(MIN(current_time + 3.0, get_duration()), 0.1);
	Dictionary it;
	bool timed = false;
	if (p_kind == KIND_RECT) {
		it["type"] = "rect";
		it["x"] = 0;
		it["y"] = 300;
		it["w"] = 1280;
		it["h"] = 6;
		it["color"] = "#FFD400";
		timed = true;
	} else if (p_kind == KIND_IMAGE) {
		it["type"] = "image";
		it["src"] = "assets/latar.jpg";
		it["x"] = 0;
		it["y"] = 0;
		it["w"] = 1280;
		it["h"] = 720;
		timed = true;
	} else if (p_kind == KIND_CHAR) {
		int n = 0;
		for (int i = 0; i < items.size(); i++) {
			Dictionary o = items[i];
			if (String(o.get("type", "")) == "char3d") {
				n++;
			}
		}
		const int place = n == 0 ? 0 : (n == 1 ? 2 : 1);
		it["type"] = "char3d";
		it["name"] = "tokoh" + itos(n + 1);
		it["place"] = String(PLACE_KEYS[place]);
		it["pos"] = _v3(PLACE_X[place], 0, 4.8);
		it["rot_y"] = PLACE_ROT[place];
		it["skin"] = "#F1C27D";
		it["hair"] = "#1A1208";
		it["hair_style"] = "short";
		it["outfit"] = String(OUTFIT_COLORS[n % 4]);
		it["pants"] = "#2B3A5A";
		it["pose"] = "idle";
	} else if (p_kind == KIND_CAMERA) {
		it["type"] = "camera3d";
		_apply_shot(it, 0);
	} else if (p_kind == KIND_DIALOG) {
		Vector<String> names;
		int dialogs = 0;
		for (int i = 0; i < items.size(); i++) {
			Dictionary o = items[i];
			if (String(o.get("type", "")) == "char3d") {
				names.push_back(String(o.get("name", "")));
			} else if (_is_dialog_dict(o)) {
				dialogs++;
			}
		}
		it["type"] = "text";
		it["text"] = "Kalimat baru";
		it["narrate"] = true;
		it["x"] = 80;
		it["y"] = 600;
		it["w"] = 1120;
		it["size"] = 52;
		if (!names.is_empty()) {
			const String sp = names[dialogs % names.size()];
			it["speaker"] = sp;
			it["color"] = _speaker_color(sp);
		} else {
			it["color"] = "#FFD400";
		}
	} else {
		it["type"] = "text";
		it["text"] = "Teks baru";
		it["x"] = 80;
		it["y"] = 300;
		it["w"] = 1120;
		it["size"] = 52;
		it["color"] = "#FFFFFF";
		timed = true;
	}
	if (timed || p_kind == KIND_TEXT) {
		it["start"] = start;
		it["end"] = end;
	}
	items.push_back(it);
	if (p_kind == KIND_DIALOG) {
		_reflow_dialog();
	}
	_refresh();
	select_item(items.size() - 1);
	_schedule_save();
}

void VideoDock::_duplicate_item() {
	if (!_valid_sel()) {
		return;
	}
	_snapshot();
	Dictionary src = items[selected];
	Dictionary copy = src.duplicate(true);
	if (String(copy.get("type", "")) == "char3d") {
		copy["name"] = String(copy.get("name", "tokoh")) + "2";
	}
	const bool dialog = _is_dialog_dict(copy);
	items.push_back(copy);
	if (dialog) {
		_reflow_dialog();
	}
	_refresh();
	select_item(items.size() - 1);
	_schedule_save();
}

// Pisah: memotong item terpilih menjadi dua di posisi garis putih.
void VideoDock::_split_item() {
	if (!_valid_sel()) {
		return;
	}
	Dictionary it = items[selected];
	if (_is_dialog_dict(it)) {
		_say("Dialog tidak bisa dipisah. Tambah dialog baru lewat tombol Dialog.");
		return;
	}
	const double s = it.get("start", 0.0);
	const double e = it.get("end", get_duration());
	const double t = Math::snapped(current_time, 0.1);
	if (t <= s + 0.1 || t >= e - 0.1) {
		_say("Geser garis putih ke dalam batang dulu, baru tekan Pisah.");
		return;
	}
	_snapshot();
	Dictionary second = it.duplicate(true);
	it["end"] = t;
	second["start"] = t;
	items.insert(selected + 1, second);
	_refresh();
	select_item(selected + 1);
	_schedule_save();
}

void VideoDock::_delete_item() {
	if (!_valid_sel()) {
		return;
	}
	_snapshot();
	Dictionary it = items[selected];
	const bool dialog = _is_dialog_dict(it);
	items.remove_at(selected);
	selected = -1;
	if (dialog) {
		_reflow_dialog();
	}
	_refresh();
	_schedule_save();
}

// Naik/Turun: menukar urutan dialog dengan dialog di atas atau di bawahnya.
void VideoDock::_move_item(int p_dir) {
	if (!_valid_sel()) {
		return;
	}
	Dictionary cur = items[selected];
	if (!_is_dialog_dict(cur)) {
		_say("Naik dan Turun hanya untuk dialog.");
		return;
	}
	int j = selected + p_dir;
	while (j >= 0 && j < items.size()) {
		if (is_dialog(j)) {
			break;
		}
		j += p_dir;
	}
	if (j < 0 || j >= items.size()) {
		return;
	}
	_snapshot();
	Variant a = items[selected];
	Variant b = items[j];
	items[selected] = b;
	items[j] = a;
	_reflow_dialog();
	_refresh();
	select_item(j);
	_schedule_save();
}

// ---------- Tampilan ----------

void VideoDock::_redraw_all() {
	timeline->queue_redraw();
	preview->queue_redraw();
}

void VideoDock::_refresh() {
	timeline->set_custom_minimum_size(Size2(0, MAX(VideoTimeline::TOP + items.size() * VideoTimeline::ROW_H + 12.0f, 130.0f)));
	if (selected >= items.size()) {
		selected = -1;
	}
	_fill_form();
	_redraw_all();
}

void VideoDock::select_item(int p_index) {
	selected = p_index;
	_fill_form();
	_redraw_all();
}

void VideoDock::timeline_changed() {
	_fill_form();
	_redraw_all();
	_schedule_save();
}

void VideoDock::set_time(double p_time) {
	current_time = CLAMP(p_time, 0.0, get_duration());
	time_label->set_text(_fmt_time(current_time) + " / " + _fmt_time(get_duration()));
	_redraw_all();
}

// Bilah alat: alat umum bila tidak ada item terpilih, alat item bila ada.
void VideoDock::_update_toolbar() {
	const bool has = _valid_sel();
	main_tools->set_visible(!has);
	item_tools->set_visible(has);
	if (!has && sheet_mode == SHEET_ITEM) {
		_open_sheet(SHEET_NONE);
	}
}

// Membuka atau menutup panel bawah. Selagi terbuka, panel menggantikan timeline.
void VideoDock::_open_sheet(int p_mode) {
	sheet_mode = (SheetMode)p_mode;
	const bool open = sheet_mode != SHEET_NONE;
	sheet->set_visible(open);
	timeline_scroll->set_visible(!open);
	_update_sheet();
}

// Menampilkan bagian panel yang sesuai dengan jenis item terpilih.
void VideoDock::_update_sheet() {
	const bool has = _valid_sel();
	String kind;
	bool dialog = false;
	if (has) {
		Dictionary it = items[selected];
		kind = it.get("type", "text");
		dialog = _is_dialog_dict(it);
	}
	const bool item_mode = sheet_mode == SHEET_ITEM && has;
	props_box->set_visible(item_mode && !dialog && (kind == "text" || kind == "rect" || kind == "image"));
	dialog_box->set_visible(item_mode && dialog);
	char_box->set_visible(item_mode && kind == "char3d");
	camera_box->set_visible(item_mode && kind == "camera3d");
	world_note->set_visible(item_mode && _is_world_kind(kind));
	project_box->set_visible(sheet_mode == SHEET_PROJECT);
	String title = "Proyek dan render";
	if (sheet_mode == SHEET_ITEM) {
		if (dialog) {
			title = "Dialog";
		} else if (kind == "char3d") {
			title = "Karakter";
		} else if (kind == "camera3d") {
			title = "Kamera";
		} else {
			title = "Edit item";
		}
	}
	sheet_title->set_text(title);
}

void VideoDock::_fill_project() {
	updating = true;
	f_duration->set_value_no_signal(get_duration());
	f_bg->set_pick_color(get_background());
	updating = false;
}

void VideoDock::_fill_form() {
	_update_toolbar();
	updating = true;
	if (_valid_sel()) {
		Dictionary it = items[selected];
		const String kind = it.get("type", "text");
		if (_is_dialog_dict(it)) {
			d_text->set_text(String(it.get("text", "")));
			d_speaker->clear();
			d_speaker->add_item("(narator)");
			const String sp = it.get("speaker", "");
			int chosen = 0;
			for (int i = 0; i < items.size(); i++) {
				Dictionary o = items[i];
				if (String(o.get("type", "")) == "char3d") {
					const String nm = o.get("name", "");
					d_speaker->add_item(nm);
					if (nm == sp) {
						chosen = d_speaker->get_item_count() - 1;
					}
				}
			}
			d_speaker->select(chosen);
			d_pose->select(it.has("pose") ? _find_key(POSE_KEYS, POSE_COUNT, String(it.get("pose", "")), -1) + 1 : 0);
		} else if (kind == "char3d") {
			c_name->set_text(String(it.get("name", "")));
			c_pose->select(_find_key(POSE_KEYS, POSE_COUNT, String(it.get("pose", "idle")), 0));
			c_place->select(_find_key(PLACE_KEYS, PLACE_COUNT, String(it.get("place", "tengah")), 1));
			c_outfit->set_pick_color(Color::html(String(it.get("outfit", "#5BB8F0"))));
		} else if (kind == "camera3d") {
			k_shot->select(_find_key(SHOT_KEYS, SHOT_COUNT, String(it.get("shot", "otomatis")), 0));
		} else if (kind == "text" || kind == "rect" || kind == "image") {
			f_text_label->set_text(kind == "image" ? "File gambar" : "Teks");
			f_text->set_editable(kind != "rect");
			const String text_key = kind == "image" ? "src" : "text";
			f_text->set_text(String(it.get(text_key, "")));
			f_narrate->set_visible(kind == "text");
			f_narrate->set_pressed_no_signal((bool)it.get("narrate", false));
			f_start->set_value_no_signal((double)it.get("start", 0.0));
			f_end->set_value_no_signal((double)it.get("end", get_duration()));
			f_x->set_value_no_signal((double)it.get("x", 0));
			f_y->set_value_no_signal((double)it.get("y", 0));
			f_size->set_value_no_signal((double)it.get("size", 48));
			f_color->set_pick_color(Color::html(String(it.get("color", "#ffffff"))));
		}
	}
	updating = false;
	_update_sheet();
}

// ---------- Perubahan dari panel ----------

void VideoDock::_on_project_menu(int p_id) {
	if (p_id == 0) {
		_load_scene();
	} else if (p_id == 1) {
		_save_scene();
	} else if (p_id == 2) {
		_copy_json();
	} else if (p_id == 3) {
		_on_exit();
	}
}

void VideoDock::_on_exit() {
	_save_scene();
	if (exit_callback.is_valid()) {
		exit_callback.call();
	}
}

// Tombol Render di bilah atas: simpan, lalu buka panel proyek (token GitHub dan tombol Kirim & Render ada di sana).
void VideoDock::_on_render() {
	_save_scene();
	_open_sheet(SHEET_PROJECT);
}

void VideoDock::_on_duration(double p_value) {
	if (updating) {
		return;
	}
	_snapshot_soon();
	meta["duration"] = p_value;
	set_time(MIN(current_time, p_value));
	_schedule_save();
}

void VideoDock::_on_bg_color(const Color &p_color) {
	if (updating) {
		return;
	}
	_snapshot_soon();
	meta["background"] = "#" + p_color.to_html(false);
	_redraw_all();
	_schedule_save();
}

void VideoDock::_on_text(const String &p_text) {
	if (updating || !_valid_sel()) {
		return;
	}
	_snapshot_soon();
	Dictionary it = items[selected];
	const String key = String(it.get("type", "text")) == "image" ? "src" : "text";
	it[key] = p_text;
	if (key == "src") {
		preview->clear_cache();
	}
	_redraw_all();
	_schedule_save();
}

void VideoDock::_on_narrate(bool p_pressed) {
	if (updating || !_valid_sel()) {
		return;
	}
	_snapshot();
	Dictionary it = items[selected];
	it["narrate"] = p_pressed;
	_reflow_dialog();
	_fill_form();
	_redraw_all();
	_schedule_save();
}

void VideoDock::_on_num(double p_value, int p_field) {
	if (updating || !_valid_sel()) {
		return;
	}
	_snapshot_soon();
	static const char *keys[] = { "start", "end", "x", "y", "size" };
	Dictionary it = items[selected];
	it[String(keys[p_field])] = p_value;
	_redraw_all();
	_schedule_save();
}

void VideoDock::_on_color(const Color &p_color) {
	if (updating || !_valid_sel()) {
		return;
	}
	_snapshot_soon();
	Dictionary it = items[selected];
	it["color"] = "#" + p_color.to_html(false);
	_redraw_all();
	_schedule_save();
}

// ----- Karakter -----

void VideoDock::_on_char_name(const String &p_text) {
	if (updating || !_valid_sel()) {
		return;
	}
	_snapshot_soon();
	Dictionary it = items[selected];
	it["name"] = p_text.strip_edges().to_lower().replace(" ", "_");
	_redraw_all();
	_schedule_save();
}

void VideoDock::_on_char_pose(int p_index) {
	if (updating || !_valid_sel() || p_index < 0 || p_index >= POSE_COUNT) {
		return;
	}
	_snapshot();
	Dictionary it = items[selected];
	it["pose"] = String(POSE_KEYS[p_index]);
	_schedule_save();
}

void VideoDock::_on_char_place(int p_index) {
	if (updating || !_valid_sel() || p_index < 0 || p_index >= PLACE_COUNT) {
		return;
	}
	_snapshot();
	Dictionary it = items[selected];
	it["place"] = String(PLACE_KEYS[p_index]);
	it["pos"] = _v3(PLACE_X[p_index], 0, 4.8);
	it["rot_y"] = PLACE_ROT[p_index];
	_redraw_all();
	_schedule_save();
}

void VideoDock::_on_char_outfit(const Color &p_color) {
	if (updating || !_valid_sel()) {
		return;
	}
	_snapshot_soon();
	Dictionary it = items[selected];
	it["outfit"] = "#" + p_color.to_html(false);
	_redraw_all();
	_schedule_save();
}

// ----- Kamera -----

void VideoDock::_on_cam_shot(int p_index) {
	if (updating || !_valid_sel() || p_index < 0 || p_index >= SHOT_COUNT) {
		return;
	}
	_snapshot();
	Dictionary it = items[selected];
	_apply_shot(it, p_index);
	_redraw_all();
	_schedule_save();
}

// ----- Dialog -----

void VideoDock::_on_dlg_text(const String &p_text) {
	if (updating || !_valid_sel()) {
		return;
	}
	_snapshot_soon();
	Dictionary it = items[selected];
	it["text"] = p_text;
	_reflow_dialog();
	_redraw_all();
	_schedule_save();
}

void VideoDock::_on_dlg_speaker(int p_index) {
	if (updating || !_valid_sel() || p_index < 0) {
		return;
	}
	_snapshot();
	Dictionary it = items[selected];
	if (p_index == 0) {
		it.erase("speaker");
		it["color"] = "#FFD400";
	} else {
		const String nm = d_speaker->get_item_text(p_index);
		it["speaker"] = nm;
		it["color"] = _speaker_color(nm);
	}
	_redraw_all();
	_schedule_save();
}

void VideoDock::_on_dlg_pose(int p_index) {
	if (updating || !_valid_sel() || p_index < 0) {
		return;
	}
	_snapshot();
	Dictionary it = items[selected];
	if (p_index == 0) {
		it.erase("pose");
	} else if (p_index <= POSE_COUNT) {
		it["pose"] = String(POSE_KEYS[p_index - 1]);
	}
	_schedule_save();
}

void VideoDock::_on_play() {
	if (play_timer->is_stopped()) {
		if (current_time >= get_duration() - 0.05) {
			set_time(0.0);
		}
		play_timer->start();
		play_button->set_icon_kind(VideoToolButton::ICON_PAUSE);
	} else {
		play_timer->stop();
		play_button->set_icon_kind(VideoToolButton::ICON_PLAY);
	}
}

void VideoDock::_on_tick() {
	set_time(current_time + 1.0 / 30.0);
	if (current_time >= get_duration()) {
		play_timer->stop();
		play_button->set_icon_kind(VideoToolButton::ICON_PLAY);
	}
}
