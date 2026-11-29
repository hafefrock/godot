#include "video_autostart.h"

#include "core/config/engine.h"
#include "core/io/dir_access.h"
#include "core/io/file_access.h"
#include "core/object/callable_mp.h"
#include "core/os/os.h"
#include "core/string/print_string.h"
#include "servers/rendering/rendering_server.h"

static void _video_launch() {
	const String dir = OS::get_singleton()->get_data_path().path_join("VideoAI");
	DirAccess::make_dir_recursive_absolute(dir);

	const String cfg_path = dir.path_join("project.godot");
	if (!FileAccess::exists(cfg_path)) {
		Dictionary version = Engine::get_singleton()->get_version_info();
		const String ver = vformat("%d.%d", (int)version["major"], (int)version["minor"]);
		Ref<FileAccess> f = FileAccess::open(cfg_path, FileAccess::WRITE);
		if (f.is_valid()) {
			f->store_string(vformat("config_version=5\n\n[application]\n\nconfig/name=\"Video AI\"\nconfig/features=PackedStringArray(\"%s\")\n\n[rendering]\n\nrenderer/rendering_method=\"gl_compatibility\"\nrenderer/rendering_method.mobile=\"gl_compatibility\"\n", ver));
		}
	}

	List<String> args;
	args.push_back("--editor");
	args.push_back("--path");
	args.push_back(dir);
	const Error err = OS::get_singleton()->create_instance(args);
	print_line(vformat("[Video] membuka project bawaan %s (kode %d)", dir, (int)err));
}

static void _video_on_frame() {
	// Hanya sekali: lepas sambungan sinyal, lalu putuskan apakah perlu membuka project bawaan.
	RenderingServer *rs = RenderingServer::get_singleton();
	if (rs != nullptr) {
		rs->disconnect("frame_post_draw", callable_mp_static(&_video_on_frame));
	}
	if (!Engine::get_singleton()->is_project_manager_hint()) {
		return;
	}
	const List<String> &cmdline = OS::get_singleton()->get_cmdline_args();
	if (!cmdline.is_empty()) {
		print_line("[Video] Project Manager dibuka dengan argumen, tidak membuka otomatis");
		return;
	}
	print_line("[Video] Project Manager terdeteksi, membuka project bawaan");
	callable_mp_static(&_video_launch).call_deferred();
}

void video_autostart_install() {
	RenderingServer *rs = RenderingServer::get_singleton();
	if (rs == nullptr) {
		return;
	}
	rs->connect("frame_post_draw", callable_mp_static(&_video_on_frame));
}
