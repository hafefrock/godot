#include "video_preview.h"

#include "core/config/project_settings.h"
#include "core/io/image.h"
#include "scene/resources/font.h"
#include "scene/resources/image_texture.h"
#include "video_tab_plugin.h"

VideoPreview::VideoPreview() {
	set_clip_contents(true);
	set_custom_minimum_size(Size2(0, 240));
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

	draw_rect(Rect2(Point2(), avail), Color(0.05, 0.05, 0.06));
	draw_rect(Rect2(origin, canvas), dock->get_background());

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

		// Kamera, lampu, ruangan, benda, dan model 3D belum digambar di pratinjau sementara ini.
		if (kind == "camera3d" || kind == "light3d" || kind == "box3d" || kind == "model3d" || kind == "room3d") {
			continue;
		}

		// Karakter: boneka sederhana di posisinya (belum 3D).
		if (kind == "char3d") {
			const float ca = it.has("start") ? a : 1.0f;
			Array pa = it.get("pos", Array());
			const double px = pa.size() > 0 ? (double)pa[0] : 0.0;
			Variant sv = it.get("scale", 1.0);
			const double sc = sv.get_type() == Variant::ARRAY ? 1.0 : (double)sv;
			const float cx = origin.x + (float)(640.0 + px * 170.0) * s;
			const float feet = origin.y + 540.0f * s;
			const float ch = (float)(330.0 * sc) * s;
			const float bw = ch * 0.30f;
			const float head_r = ch * 0.11f;
			const Point2 head_c(cx, feet - ch + head_r);
			const float torso_top = head_c.y + head_r;
			const float torso_h = ch * 0.38f;
			Color skin = Color::html(String(it.get("skin", "#F1C27D")));
			Color hair = Color::html(String(it.get("hair", "#1A1208")));
			Color outfit = Color::html(String(it.get("outfit", "#5BB8F0")));
			Color pants = Color::html(String(it.get("pants", "#2B3A5A")));
			skin.a *= ca;
			hair.a *= ca;
			outfit.a *= ca;
			pants.a *= ca;
			draw_rect(Rect2(cx - bw * 0.45f, torso_top + torso_h, bw * 0.9f, feet - (torso_top + torso_h)), pants);
			draw_rect(Rect2(cx - bw * 0.55f, torso_top, bw * 1.1f, torso_h), outfit);
			draw_circle(head_c, head_r, hair);
			draw_circle(head_c + Vector2(0, head_r * 0.18f), head_r * 0.9f, skin);
			const String cname = it.get("name", "");
			if (!speaker.is_empty() && cname == speaker) {
				const float ring_top = head_c.y - head_r * 1.4f;
				draw_rect(Rect2(cx - bw * 0.85f, ring_top, bw * 1.7f, feet - ring_top + 6.0f), Color(1, 0.83f, 0, ca), false, 3.0f);
			}
			draw_string(font, Point2(cx - 100.0f * s, feet + 30.0f * s), cname, HORIZONTAL_ALIGNMENT_CENTER, 200.0f * s, MAX(8, (int)(24.0f * s)), Color(1, 1, 1, 0.9f * ca));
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
		draw_string(font, origin + Point2(10.0f, 26.0f * s + 8.0f), "Pratinjau sementara (belum 3D)", HORIZONTAL_ALIGNMENT_LEFT, -1, MAX(8, (int)(22.0f * s)), Color(1, 1, 1, 0.45f));
	}
	draw_rect(Rect2(origin, canvas), Color(1, 1, 1, 0.15), false, 1.0f);
}
