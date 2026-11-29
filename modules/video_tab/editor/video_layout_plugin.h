#pragma once

#include "editor/plugins/editor_plugin.h"

class VideoOverlay;

// Memasang Mode Video di dalam editor proyek (bila proyek dibuka dari Project Manager).
// Tombol kuning "Mode Video" dan menu Project > Tools > Mode Video membukanya kembali.
class VideoLayoutPlugin : public EditorPlugin {
	GDCLASS(VideoLayoutPlugin, EditorPlugin);

	VideoOverlay *overlay = nullptr;

	void _build_overlay();
	void _show_overlay();

protected:
	void _notification(int p_what);

public:
	virtual String get_plugin_name() const override { return "VideoLayout"; }
};
