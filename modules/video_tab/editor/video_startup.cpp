#include "video_startup.h"

#include "core/config/engine.h"
#include "core/object/callable_mp.h"
#include "core/string/print_string.h"
#include "scene/main/scene_tree.h"
#include "scene/main/window.h"
#include "servers/rendering/rendering_server.h"
#include "video_overlay.h"

static void _video_show_in_pm() {
	SceneTree *tree = SceneTree::get_singleton();
	if (tree == nullptr || tree->get_root() == nullptr) {
		print_line("[Video] SceneTree belum siap, Mode Video tidak dibuka");
		return;
	}
	tree->get_root()->add_child(memnew(VideoOverlay));
	print_line("[Video] Mode Video dibuka dari Project Manager");
}

static void _video_on_frame() {
	// Hanya sekali: lepas sambungan sinyal, lalu putuskan apakah ini Project Manager.
	RenderingServer *rs = RenderingServer::get_singleton();
	if (rs != nullptr) {
		rs->disconnect("frame_post_draw", callable_mp_static(&_video_on_frame));
	}
	if (!Engine::get_singleton()->is_project_manager_hint()) {
		return;
	}
	callable_mp_static(&_video_show_in_pm).call_deferred();
}

void video_startup_install() {
	RenderingServer *rs = RenderingServer::get_singleton();
	if (rs == nullptr) {
		return;
	}
	rs->connect("frame_post_draw", callable_mp_static(&_video_on_frame));
}
