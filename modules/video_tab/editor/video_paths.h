#pragma once

#include "core/io/dir_access.h"
#include "core/os/os.h"

// Lokasi file aplikasi (adegan, pengaturan) yang sama di Project Manager maupun di dalam proyek.
// Di Android, get_data_path() menunjuk ke folder data aplikasi yang tetap.
namespace VideoPaths {

inline String file(const String &p_name) {
	const String dir = OS::get_singleton()->get_data_path().path_join("VideoAI");
	DirAccess::make_dir_recursive_absolute(dir);
	return dir.path_join(p_name);
}

} // namespace VideoPaths
