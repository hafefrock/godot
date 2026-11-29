#pragma once

#include "scene/gui/control.h"
#include "scene/main/node.h"
#include "scene/resources/theme.h"

class Button;
class CanvasLayer;

// Lapisan layar penuh berisi editor video. Dipasang di jendela utama, di atas tampilan
// Godot apa pun (Project Manager maupun editor). Tombol kuning "Mode Video" di pojok kanan
// atas muncul saat lapisan ditutup, untuk membukanya lagi.
// Tampilan dirancang untuk kanvas 1280x720, lalu diskalakan otomatis agar selalu muat di layar.
class VideoOverlay : public Node {
	GDCLASS(VideoOverlay, Node);

	CanvasLayer *main_layer = nullptr;
	CanvasLayer *entry_layer = nullptr;
	Control *content = nullptr;
	Control *background = nullptr;
	Control *dock = nullptr;
	Button *entry_button = nullptr;

	Ref<Theme> _make_theme() const;
	void _hide_main();
	void _apply_scale();

protected:
	void _notification(int p_what);

public:
	void show_main();

	VideoOverlay();
};
