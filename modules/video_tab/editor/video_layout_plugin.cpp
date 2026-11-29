#include "video_layout_plugin.h"

#include "core/object/callable_mp.h"
#include "core/string/print_string.h"
#include "scene/main/scene_tree.h"
#include "scene/main/window.h"
#include "video_overlay.h"

void VideoLayoutPlugin::_notification(int p_what) {
	if (p_what == NOTIFICATION_READY) {
		print_line("[Video] plugin siap");
		add_tool_menu_item("Mode Video", callable_mp(this, &VideoLayoutPlugin::_show_overlay));
		// Tunggu sebentar supaya editor selesai dimuat, lalu tampilkan Mode Video.
		get_tree()->create_timer(1.5)->connect("timeout", callable_mp(this, &VideoLayoutPlugin::_build_overlay));
	}
}

void VideoLayoutPlugin::_build_overlay() {
	if (overlay != nullptr || get_tree() == nullptr) {
		return;
	}
	overlay = memnew(VideoOverlay);
	get_tree()->get_root()->add_child(overlay);
	print_line("[Video] Mode Video dibuka dari editor");
}

void VideoLayoutPlugin::_show_overlay() {
	if (overlay == nullptr) {
		_build_overlay();
		return;
	}
	overlay->show_main();
}
