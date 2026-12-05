#include "video_preview.h"

#include "core/config/project_settings.h"
#include "core/io/image.h"
#include "scene/3d/camera_3d.h"
#include "scene/3d/light_3d.h"
#include "scene/3d/mesh_instance_3d.h"
#include "scene/3d/node_3d.h"
#include "scene/main/viewport.h"
#include "scene/resources/3d/primitive_meshes.h"
#include "scene/resources/font.h"
#include "scene/resources/image_texture.h"
#include "video_tab_plugin.h"

// Ukuran gambar adegan 3D (16:9).
static const int STAGE_W = 768;
static const int STAGE_H = 432;

static Vector3 _vec3(const Array &p_arr, const Vector3 &p_default) {
	if (p_arr.size() < 3) {
		return p_default;
	}
	return Vector3((double)p_arr[0], (double)p_arr[1], (double)p_arr[2]);
}

// Satu bagian tubuh karakter: bentuk, posisi di dalam karakter, dan bahannya.
static void _add_part(Node3D *p_parent, const Ref<Mesh> &p_mesh, const Vector3 &p_pos, Ref<StandardMaterial3D> &r_mat) {
	r_mat.instantiate();
	MeshInstance3D *mi = memnew(MeshInstance3D);
	mi->set_mesh(p_mesh);
	mi->set_position(p_pos);
	mi->set_material_override(r_mat);
	p_parent->add_child(mi);
}

VideoPreview::VideoPreview() {
	set_clip_contents(true);
	set_custom_minimum_size(Size2(0, 240));
	_build_stage();
}

// Adegan 3D: lantai, dua lampu (utama dan pengisi), dan kamera.
void VideoPreview::_build_stage() {
	vp = memnew(SubViewport);
	vp->set_size(Size2i(STAGE_W, STAGE_H));
	vp->set_use_own_world_3d(true);
	vp->set_transparent_background(true);
	vp->set_update_mode(SubViewport::UPDATE_ALWAYS);
	add_child(vp);

	cam = memnew(Camera3D);
	cam->set_perspective(55.0f, 0.1f, 200.0f);
	vp->add_child(cam);
	cam->look_at_from_position(Vector3(0, 1.8f, 10.5f), Vector3(0, 2.4f, 0));

	DirectionalLight3D *key_light = memnew(DirectionalLight3D);
	key_light->set_rotation_degrees(Vector3(-45, -30, 0));
	key_light->set_param(Light3D::PARAM_ENERGY, 1.1f);
	vp->add_child(key_light);

	DirectionalLight3D *fill_light = memnew(DirectionalLight3D);
	fill_light->set_rotation_degrees(Vector3(-20, 150, 0));
	fill_light->set_param(Light3D::PARAM_ENERGY, 0.6f);
	vp->add_child(fill_light);

	Ref<PlaneMesh> floor_mesh;
	floor_mesh.instantiate();
	floor_mesh->set_size(Size2(80, 80));
	MeshInstance3D *floor_node = memnew(MeshInstance3D);
	floor_node->set_mesh(floor_mesh);
	Ref<StandardMaterial3D> floor_mat;
	floor_mat.instantiate();
	floor_mat->set_albedo(Color(0.24f, 0.25f, 0.29f));
	floor_node->set_material_override(floor_mat);
	vp->add_child(floor_node);
}

// Memastikan ada cukup boneka karakter 3D (kaki, badan, kepala, rambut).
void VideoPreview::_ensure_rigs(int p_count) {
	while (rigs.size() < p_count) {
		CharRig r;
		r.root = memnew(Node3D);
		vp->add_child(r.root);

		Ref<BoxMesh> legs_mesh;
		legs_mesh.instantiate();
		legs_mesh->set_size(Vector3(0.34f, 0.9f, 0.22f));
		_add_part(r.root, legs_mesh, Vector3(0, 0.45f, 0), r.legs);

		Ref<BoxMesh> torso_mesh;
		torso_mesh.instantiate();
		torso_mesh->set_size(Vector3(0.55f, 0.7f, 0.3f));
		_add_part(r.root, torso_mesh, Vector3(0, 1.25f, 0), r.torso);

		Ref<SphereMesh> head_mesh;
		head_mesh.instantiate();
		head_mesh->set_radius(0.2f);
		head_mesh->set_height(0.4f);
		_add_part(r.root, head_mesh, Vector3(0, 1.8f, 0), r.head);

		Ref<SphereMesh> hair_mesh;
		hair_mesh.instantiate();
		hair_mesh->set_radius(0.215f);
		hair_mesh->set_height(0.43f);
		_add_part(r.root, hair_mesh, Vector3(0, 1.87f, -0.03f), r.hair);

		rigs.push_back(r);
	}
}

// Menyesuaikan adegan 3D dengan data adegan pada waktu sekarang.
void VideoPreview::_update_stage() {
	const double now = dock->get_time();
	const double total = dock->get_duration();
	Array &items = dock->get_items();

	// Siapa yang sedang bicara.
	String speaker;
	int char_count = 0;
	for (int k = 0; k < items.size(); k++) {
		Dictionary o = items[k];
		const String okind = o.get("type", "text");
		if (okind == "char3d") {
			char_count++;
		} else if (okind == "text" && (bool)o.get("narrate", false)) {
			const double o_start = o.get("start", 0.0);
			const double o_end = o.get("end", total);
			if (now >= o_start && now < o_end) {
				speaker = String(o.get("speaker", ""));
			}
		}
	}
	_ensure_rigs(char_count);

	int used = 0;
	bool has_speaker = false;
	Vector3 speaker_pos;
	Vector3 cam_pos(0, 1.8f, 10.5f);
	Vector3 cam_look(0, 2.4f, 0);
	double fov = 55.0;
	bool cam_auto = true;
	for (int k = 0; k < items.size(); k++) {
		Dictionary o = items[k];
		const String kind = o.get("type", "text");
		if (kind == "camera3d") {
			cam_pos = _vec3(o.get("pos", Array()), cam_pos);
			cam_look = _vec3(o.get("look", Array()), cam_look);
			fov = (double)o.get("fov", 55.0);
			cam_auto = (bool)o.get("auto", true);
		} else if (kind == "char3d") {
			const CharRig &rig = rigs[used];
			used++;
			const double c_start = o.get("start", 0.0);
			const double c_end = o.get("end", total);
			rig.root->set_visible(now >= c_start && now < c_end);
			const Vector3 p = _vec3(o.get("pos", Array()), Vector3());
			rig.root->set_position(p);
			rig.root->set_rotation_degrees(Vector3(0, (double)o.get("rot_y", 0.0), 0));
			Variant sv = o.get("scale", 1.0);
			const double sc = sv.get_type() == Variant::ARRAY ? 1.0 : (double)sv;
			rig.root->set_scale(Vector3(sc, sc, sc));
			rig.legs->set_albedo(Color::html(String(o.get("pants", "#2B3A5A"))));
			rig.torso->set_albedo(Color::html(String(o.get("outfit", "#5BB8F0"))));
			rig.head->set_albedo(Color::html(String(o.get("skin", "#F1C27D"))));
			rig.hair->set_albedo(Color::html(String(o.get("hair", "#1A1208"))));
			if (!speaker.is_empty() && String(o.get("name", "")) == speaker) {
				has_speaker = true;
				speaker_pos = p;
			}
		}
	}
	// Boneka sisa (karakter yang sudah dihapus) disembunyikan.
	for (int j = used; j < rigs.size(); j++) {
		rigs[j].root->set_visible(false);
	}

	// Kamera otomatis: close-up ke yang sedang bicara.
	if (cam_auto && has_speaker) {
		cam_pos = speaker_pos + Vector3(0, 1.6f, 3.2f);
		cam_look = speaker_pos + Vector3(0, 1.5f, 0);
		fov = 45.0;
	}
	cam->set_perspective(fov, 0.1f, 200.0f);
	cam->look_at_from_position(cam_pos, cam_look);
}

Ref<Texture2D> VideoPreview::_get_texture(const String &p_src) {
	if (textures.has(p_src)) {
		return textures[p_src];
	}
	Ref<Texture2D> tex;
	String path = p_src;
	if (!p_src.begins_with("/")) {
		path = ProjectSettings::get_singleton()->globalize_path("res://" + p_src.trim_prefix("res://"));
	}
	Ref<Image> img = Image::load_from_file(path);
	if (img.is_valid() && !img->is_empty()) {
		tex = ImageTexture::create_from_image(img);
	}
	textures[p_src] = tex;
	return tex;
}

void VideoPreview::_notification(int p_what) {
	// Beberapa kali gambar ulang setelah adegan 3D berubah, supaya gambar 3D terbaru ikut tampil.
	if (p_what == NOTIFICATION_PROCESS) {
		if (settle > 0) {
			settle--;
			queue_redraw();
		} else {
			set_process(false);
		}
		return;
	}
	if (p_what != NOTIFICATION_DRAW || dock == nullptr) {
		return;
	}
	const Size2 avail = get_size();
	const float s = MIN(avail.x / 1280.0f, avail.y / 720.0f);
	if (s <= 0.0f) {
		return;
	}
	const Size2 canvas = Size2(1280, 720) * s;
	const Point2 origin = (avail - canvas) / 2.0f;

	// Perbarui adegan 3D hanya bila waktu atau isi adegan berubah.
	const uint64_t sig = ((uint64_t)dock->get_items().hash() << 16) ^ (uint64_t)(dock->get_time() * 1000.0) ^ ((uint64_t)(dock->get_duration() * 10.0) << 48);
	if (sig != last_sig) {
		last_sig = sig;
		settle = 4;
		set_process(true);
		_update_stage();
	}

	draw_rect(Rect2(Point2(), avail), Color(0.05, 0.05, 0.06));
	draw_rect(Rect2(origin, canvas), dock->get_background());
	draw_texture_rect(vp->get_texture(), Rect2(origin, canvas), false);

	Ref<Font> font = get_theme_default_font();
	const double now = dock->get_time();
	const double total = dock->get_duration();
	Array &items = dock->get_items();

	// Siapa yang sedang bicara, dan apakah adegan berisi benda 3D.
	String speaker;
	bool has3d = false;
	for (int k = 0; k < items.size(); k++) {
		Dictionary o = items[k];
		const String okind = o.get("type", "text");
		if (okind == "char3d" || okind == "camera3d" || okind == "light3d" || okind == "box3d" || okind == "model3d" || okind == "room3d") {
			has3d = true;
		}
		if (okind == "text" && (bool)o.get("narrate", false)) {
			const double o_start = o.get("start", 0.0);
			const double o_end = o.get("end", total);
			if (now >= o_start && now < o_end) {
				speaker = String(o.get("speaker", ""));
			}
		}
	}

	for (int i = 0; i < items.size(); i++) {
		Dictionary it = items[i];
		const double start = it.get("start", 0.0);
		const double end = it.get("end", total);
		if (now < start || now >= end) {
			continue;
		}
		const double span = MAX(end - start, 0.001);
		const double t = CLAMP((now - start) / span, 0.0, 1.0);
		const double fade = it.get("fade", 0.3);
		double alpha = 1.0;
		if (fade > 0.0) {
			alpha = CLAMP(MIN((now - start) / fade, (end - now) / fade), 0.0, 1.0);
		}
		const Vector2 base((double)it.get("x", 0), (double)it.get("y", 0));
		const Vector2 target((double)it.get("to_x", base.x), (double)it.get("to_y", base.y));
		const Point2 pos = origin + base.lerp(target, t) * s;
		const float zoom = (float)Math::lerp((double)it.get("zoom_from", 1.0), (double)it.get("zoom_to", 1.0), t);
		const float a = (float)alpha;
		const String kind = it.get("type", "text");

		// Kamera, lampu, ruangan, benda, dan model dunia belum digambar di pratinjau ini.
		if (kind == "camera3d" || kind == "light3d" || kind == "box3d" || kind == "model3d" || kind == "room3d") {
			continue;
		}

		// Karakter digambar oleh adegan 3D; di sini hanya nama di atas kepalanya.
		if (kind == "char3d") {
			if (cam != nullptr && cam->is_inside_tree()) {
				const Vector3 foot = _vec3(it.get("pos", Array()), Vector3());
				Variant sv = it.get("scale", 1.0);
				const double sc = sv.get_type() == Variant::ARRAY ? 1.0 : (double)sv;
				const Vector3 label_pos = foot + Vector3(0, 2.3 * sc, 0);
				if (!cam->is_position_behind(label_pos)) {
					const Vector2 sp = cam->unproject_position(label_pos) * (canvas.x / (float)STAGE_W);
					const String cname = it.get("name", "");
					const bool talking = !speaker.is_empty() && cname == speaker;
					draw_string(font, origin + sp - Vector2(100.0f * s, 0), cname, HORIZONTAL_ALIGNMENT_CENTER, 200.0f * s, MAX(8, (int)(26.0f * s)), talking ? Color(1, 0.83f, 0) : Color(1, 1, 1, 0.9f));
				}
			}
			continue;
		}

		if (kind == "text") {
			const String text = it.get("text", "");
			const int fs = MAX(6, (int)((double)it.get("size", 48) * s * zoom));
			const float w = (float)((double)it.get("w", 1280) * s);
			HorizontalAlignment align = HORIZONTAL_ALIGNMENT_CENTER;
			const String align_name = it.get("align", "center");
			if (align_name == "left") {
				align = HORIZONTAL_ALIGNMENT_LEFT;
			} else if (align_name == "right") {
				align = HORIZONTAL_ALIGNMENT_RIGHT;
			}
			Color col = Color::html(String(it.get("color", "#ffffff")));
			col.a *= a;
			const Point2 p = pos + Vector2(0, font->get_ascent(fs));
			draw_multiline_string(font, p + Vector2(2, 2), text, align, w, fs, -1, Color(0, 0, 0, 0.8f * a));
			draw_multiline_string(font, p, text, align, w, fs, -1, col);
		} else {
			const Size2 size0 = Size2((double)it.get("w", kind == "image" ? 1280 : 100), (double)it.get("h", kind == "image" ? 720 : 100)) * s;
			const Point2 center = pos + size0 / 2.0f;
			const Size2 size1 = size0 * zoom;
			const Rect2 r(center - size1 / 2.0f, size1);
			if (kind == "rect") {
				Color col = Color::html(String(it.get("color", "#ffffff")));
				col.a *= a;
				draw_rect(r, col);
			} else {
				Ref<Texture2D> tex = _get_texture(String(it.get("src", "")));
				if (tex.is_null()) {
					draw_rect(r, Color(0.4, 0.4, 0.4, 0.5f * a));
				} else {
					const Size2 ts = tex->get_size();
					const float k = MAX(r.size.x / ts.x, r.size.y / ts.y);
					const Size2 src_size = r.size / k;
					const Rect2 src((ts - src_size) / 2.0f, src_size);
					draw_texture_rect_region(tex, r, src, Color(1, 1, 1, a));
				}
			}
		}
	}
	if (has3d) {
		draw_string(font, origin + Point2(10.0f, 26.0f * s + 8.0f), "Pratinjau 3D sederhana (tanpa gedung dan jalan)", HORIZONTAL_ALIGNMENT_LEFT, -1, MAX(8, (int)(22.0f * s)), Color(1, 1, 1, 0.45f));
	}
	draw_rect(Rect2(origin, canvas), Color(1, 1, 1, 0.15), false, 1.0f);
}
