#pragma once

#include "scene/gui/base_button.h"
#include "scene/gui/margin_container.h"

class BoxContainer;
class Button;
class CheckBox;
class ColorPickerButton;
class Label;
class LineEdit;
class OptionButton;
class PanelContainer;
class ScrollContainer;
class SpinBox;
class Timer;
class VBoxContainer;
class VideoDock;
class VideoPreview;
class VideoRenderPanel;

// Tombol alat ala aplikasi video: ikon digambar sendiri (tanpa berkas gambar)
// dengan label kecil di bawahnya. Tanpa label, tombol hanya berisi ikon.
class VideoToolButton : public BaseButton {
	GDCLASS(VideoToolButton, BaseButton);

public:
	enum Icon {
		ICON_TEXT,
		ICON_RECT,
		ICON_IMAGE,
		ICON_BACKGROUND,
		ICON_DURATION,
		ICON_EDIT,
		ICON_SPLIT,
		ICON_COPY,
		ICON_DELETE,
		ICON_BACK,
		ICON_CLOSE,
		ICON_PLAY,
		ICON_PAUSE,
		ICON_UNDO,
		ICON_REDO,
		ICON_CHAR,
		ICON_CAMERA,
		ICON_DIALOG,
		ICON_UP,
		ICON_DOWN,
	};

private:
	Icon icon = ICON_TEXT;
	String label;

	void _draw_icon(const Point2 &p_center, float p_size, const Color &p_color);

protected:
	void _notification(int p_what);

public:
	void set_icon_kind(Icon p_icon) {
		icon = p_icon;
		queue_redraw();
	}

	VideoToolButton(Icon p_icon, const String &p_label, const Callable &p_action);
};

// Timeline: satu baris per item.
// Ketuk baris angka di atas untuk memindah waktu, tarik tengah batang untuk memindah,
// tarik ujung batang untuk memotong durasi. Batang dialog berurutan otomatis (tidak digeser).
class VideoTimeline : public Control {
	GDCLASS(VideoTimeline, Control);

	enum DragMode {
		DRAG_NONE,
		DRAG_SCRUB,
		DRAG_MOVE,
		DRAG_TRIM_START,
		DRAG_TRIM_END,
	};

	VideoDock *dock = nullptr;
	DragMode mode = DRAG_NONE;
	int drag_row = -1;
	double drag_dx = 0.0;

protected:
	void _notification(int p_what);
	virtual void gui_input(const Ref<InputEvent> &p_event) override;

public:
	static constexpr float ROW_H = 54.0f;
	static constexpr float TOP = 44.0f;
	static constexpr float HANDLE = 28.0f;

	void set_dock(VideoDock *p_dock) { dock = p_dock; }
};

// Editor video bergaya CapCut/Alight Motion untuk cutscene dan animasi game:
// pratinjau besar, waktu + putar + urung/ulang, timeline, bilah alat bawah,
// dan panel (karakter, kamera, dialog, proyek dan render) yang naik dari bawah.
class VideoDock : public MarginContainer {
	GDCLASS(VideoDock, MarginContainer);

	enum Field {
		FIELD_START,
		FIELD_END,
		FIELD_X,
		FIELD_Y,
		FIELD_SIZE,
	};

	enum ItemKind {
		KIND_TEXT,
		KIND_RECT,
		KIND_IMAGE,
		KIND_CHAR,
		KIND_CAMERA,
		KIND_DIALOG,
	};

	enum SheetMode {
		SHEET_NONE,
		SHEET_ITEM,
		SHEET_PROJECT,
	};

	Dictionary meta; // Semua kunci adegan selain "items".
	Array items; // Daftar Dictionary.
	int selected = -1;
	bool updating = false;
	bool portrait = true;
	SheetMode sheet_mode = SHEET_NONE;
	double current_time = 0.0;
	Vector<String> history;
	Vector<String> redo_stack;
	uint64_t last_snap_ms = 0;
	Callable exit_callback;

	Label *status = nullptr;
	BoxContainer *body = nullptr;
	VBoxContainer *left_col = nullptr;
	VBoxContainer *right_col = nullptr;
	VideoPreview *preview = nullptr;
	Label *time_label = nullptr;
	VideoToolButton *play_button = nullptr;
	Timer *play_timer = nullptr;
	Timer *save_timer = nullptr;
	ScrollContainer *timeline_scroll = nullptr;
	VideoTimeline *timeline = nullptr;
	PanelContainer *sheet = nullptr;
	Label *sheet_title = nullptr;
	VBoxContainer *props_box = nullptr;
	VBoxContainer *char_box = nullptr;
	VBoxContainer *camera_box = nullptr;
	VBoxContainer *dialog_box = nullptr;
	Label *world_note = nullptr;
	VBoxContainer *project_box = nullptr;
	ScrollContainer *main_tools = nullptr;
	ScrollContainer *item_tools = nullptr;
	Label *f_text_label = nullptr;
	LineEdit *f_text = nullptr;
	CheckBox *f_narrate = nullptr;
	SpinBox *f_start = nullptr;
	SpinBox *f_end = nullptr;
	SpinBox *f_x = nullptr;
	SpinBox *f_y = nullptr;
	SpinBox *f_size = nullptr;
	ColorPickerButton *f_color = nullptr;
	LineEdit *c_name = nullptr;
	OptionButton *c_pose = nullptr;
	OptionButton *c_place = nullptr;
	ColorPickerButton *c_outfit = nullptr;
	OptionButton *k_shot = nullptr;
	LineEdit *d_text = nullptr;
	OptionButton *d_speaker = nullptr;
	OptionButton *d_pose = nullptr;
	SpinBox *f_duration = nullptr;
	ColorPickerButton *f_bg = nullptr;
	VideoRenderPanel *render_panel = nullptr;

	Button *_make_button(const String &p_text, const Callable &p_action, bool p_primary = false);
	VideoToolButton *_make_tool(VideoToolButton::Icon p_icon, const String &p_label, const Callable &p_action);
	Label *_make_caption(VBoxContainer *p_parent, const String &p_text, bool p_accent = false);
	OptionButton *_make_option(VBoxContainer *p_parent, const String &p_caption);
	SpinBox *_make_spin(VBoxContainer *p_parent, const String &p_caption, double p_min, double p_max, double p_step, int p_field);
	bool _valid_sel() const;
	String _speaker_color(const String &p_name) const;
	void _say(const String &p_text);
	String _to_json() const;
	void _apply_scene(const Dictionary &p_scene);
	void _load_scene();
	void _save_scene();
	void _copy_json();
	void _add_item(int p_kind);
	void _duplicate_item();
	void _split_item();
	void _delete_item();
	void _move_item(int p_dir);
	void _reflow_dialog();
	void _refresh();
	void _fill_form();
	void _fill_project();
	void _update_toolbar();
	void _update_sheet();
	void _open_sheet(int p_mode);
	void _redraw_all();
	void _schedule_save();
	void _snapshot();
	void _snapshot_soon();
	void _restore(const String &p_json);

	void _on_project_menu(int p_id);
	void _on_undo();
	void _on_redo();
	void _on_exit();
	void _on_render();
	void _on_duration(double p_value);
	void _on_bg_color(const Color &p_color);
	void _on_text(const String &p_text);
	void _on_narrate(bool p_pressed);
	void _on_num(double p_value, int p_field);
	void _on_color(const Color &p_color);
	void _on_char_name(const String &p_text);
	void _on_char_pose(int p_index);
	void _on_char_place(int p_index);
	void _on_char_outfit(const Color &p_color);
	void _on_cam_shot(int p_index);
	void _on_dlg_text(const String &p_text);
	void _on_dlg_speaker(int p_index);
	void _on_dlg_pose(int p_index);
	void _on_play();
	void _on_tick();

public:
	Array &get_items() { return items; }
	double get_duration() const;
	double get_time() const { return current_time; }
	Color get_background() const;
	int get_selected() const { return selected; }
	String get_scene_json() const { return _to_json(); }
	String item_label(const Dictionary &p_item) const;
	bool is_dialog(int p_index) const;
	void select_item(int p_index);
	void set_time(double p_time);
	void timeline_changed();
	void begin_edit() { _snapshot(); }
	void set_exit_callback(const Callable &p_callback) { exit_callback = p_callback; }
	// HP tegak: pratinjau di atas, timeline dan alat di bawah. HP mendatar: pratinjau kiri, timeline dan alat kanan.
	void set_portrait(bool p_portrait);

	VideoDock();
};
