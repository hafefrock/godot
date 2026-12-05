#pragma once

#include "core/templates/hash_map.h"
#include "core/templates/vector.h"
#include "scene/gui/control.h"
#include "scene/resources/material.h"
#include "scene/resources/texture.h"

class Camera3D;
class Node3D;
class SubViewport;
class VideoDock;

// Pratinjau adegan pada waktu yang dipilih. Teks, kotak, dan gambar digambar 2D dengan
// rumus gerak, fade, dan zoom yang sama seperti saat render. Karakter dan kamera digambar
// dengan adegan 3D kecil (SubViewport) di dalam editor.
class VideoPreview : public Control {
	GDCLASS(VideoPreview, Control);

	struct CharRig {
		Node3D *root = nullptr;
		Ref<StandardMaterial3D> legs;
		Ref<StandardMaterial3D> torso;
		Ref<StandardMaterial3D> head;
		Ref<StandardMaterial3D> hair;
	};

	VideoDock *dock = nullptr;
	HashMap<String, Ref<Texture2D>> textures;
	SubViewport *vp = nullptr;
	Camera3D *cam = nullptr;
	Vector<CharRig> rigs;
	uint64_t last_sig = 0;
	int settle = 0;

	Ref<Texture2D> _get_texture(const String &p_src);
	void _build_stage();
	void _ensure_rigs(int p_count);
	void _update_stage();

protected:
	void _notification(int p_what);

public:
	void set_dock(VideoDock *p_dock) { dock = p_dock; }
	void clear_cache() { textures.clear(); }

	VideoPreview();
};
