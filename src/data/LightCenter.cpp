#include "LightCenter.h"
#include "DataCenter.h"
#include "PixelCanvas.h"
#include "../Player.h"
#include "../Utils.h"
#include "../enemies/Enemy.h"
#include "../world/Lamp.h"
#include "../world/Level.h"
#include <algorithm>
#include <allegro5/allegro_primitives.h>

namespace LightSetting {
	constexpr float ambient = 0.25;
	// Multiplying alone tints light by the floor colour (purple turns green on grass), so a bit of
	// the light is also added on top.
	constexpr float glow = 0.18;
	constexpr int rays = 360;
	// Flat rings instead of a gradient. Each one adds its strength on top of the larger ones.
	// The outermost ring marks the exact area where the player is visible, so keep it easy to see.
	struct Band {
		double reach; // fraction of the light radius
		float strength;
	};
	constexpr Band bands[] = {{1, 0.3}, {0.75, 0.2}, {0.5, 0.2}, {0.25, 0.15}};
}

void
LightCenter::init() {
	light_map = PixelCanvas::get_instance()->create_layer();
}

void
LightCenter::destroy() {
	if(light_map) al_destroy_bitmap(light_map);
	light_map = nullptr;
}

std::vector<Light>
LightCenter::world_lights() const {
	DataCenter *DC = DataCenter::get_instance();
	std::vector<Light> lights;
	for(auto &lamp : DC->level->lamps)
		if(lamp->is_on())
			lights.push_back({lamp->center(), lamp->radius, lamp->color()});
	for(auto &enemy : DC->enemies)
		if(enemy->light_radius() > 0)
			lights.push_back({enemy->center(), enemy->light_radius(), al_map_rgb(150, 190, 255)});
	return lights;
}

// Core stealth rule: lit means inside the radius of any light with no wall or cover in between.
bool
LightCenter::is_lit(const Point &p) const {
	Level *level = DataCenter::get_instance()->level.get();
	for(const Light &light : world_lights()) {
		double d = Point::dist(light.pos, p);
		if(d <= light.radius && level->cast_ray(light.pos, Point::angle(light.pos, p), d) >= d)
			return true;
	}
	return false;
}

// Adds up every light on a separate bitmap, then multiplies the pixel canvas by (ambient + light).
// Must be called between PixelCanvas::begin() and PixelCanvas::end().
void
LightCenter::draw() {
	DataCenter *DC = DataCenter::get_instance();
	ALLEGRO_BITMAP *canvas = al_get_target_bitmap();
	ALLEGRO_TRANSFORM view, identity;
	al_copy_transform(&view, al_get_current_transform());
	al_identity_transform(&identity);

	al_set_target_bitmap(light_map);
	al_use_transform(&view);
	al_clear_to_color(al_map_rgb(0, 0, 0));
	// Screen blending: overlapping lights get brighter without quickly turning white.
	al_set_blender(ALLEGRO_ADD, ALLEGRO_ONE, ALLEGRO_INVERSE_SRC_COLOR);
	for(const Light &light : world_lights())
		draw_light(light);
	if(DC->player->glow_timer > 0)
		draw_light({DC->player->center(), DC->player->glow_radius, al_map_rgb(255, 220, 130)});

	al_set_target_bitmap(canvas);
	al_use_transform(&identity);
	al_set_blend_color(al_map_rgb_f(LightSetting::ambient, LightSetting::ambient, LightSetting::ambient));
	al_set_blender(ALLEGRO_ADD, ALLEGRO_DEST_COLOR, ALLEGRO_CONST_COLOR);
	al_draw_bitmap(light_map, 0, 0, 0);
	al_set_blender(ALLEGRO_ADD, ALLEGRO_ONE, ALLEGRO_ONE);
	al_draw_tinted_bitmap(light_map, al_map_rgb_f(LightSetting::glow, LightSetting::glow, LightSetting::glow), 0, 0, 0);
	al_set_blender(ALLEGRO_ADD, ALLEGRO_ONE, ALLEGRO_INVERSE_ALPHA);
	al_use_transform(&view);
}

// Rays stop at walls and covers, so the drawn shadows are the same shadows is_lit() uses.
void
LightCenter::draw_light(const Light &light) const {
	using namespace LightSetting;
	DataCenter *DC = DataCenter::get_instance();
	double sx = light.pos.x - DC->camera.x, sy = light.pos.y - DC->camera.y;
	if(sx < -light.radius || sx > DC->window_width + light.radius) return;
	if(sy < -light.radius || sy > DC->window_height + light.radius) return;

	double length[rays + 1];
	for(int i = 0; i <= rays; ++i)
		length[i] = DC->level->cast_ray(light.pos, 2 * PI * i / rays, light.radius, Level::TILE);

	float r, g, b;
	al_unmap_rgb_f(light.color, &r, &g, &b);
	for(const Band &band : bands) {
		ALLEGRO_COLOR color = al_map_rgb_f(r * band.strength, g * band.strength, b * band.strength);
		ALLEGRO_VERTEX v[rays + 2];
		for(int i = 0; i < rays + 2; ++i) {
			Point p = light.pos;
			if(i > 0) p = p.moved(2 * PI * (i - 1) / rays, std::min(length[i - 1], light.radius * band.reach));
			v[i].x = p.x, v[i].y = p.y, v[i].z = 0;
			v[i].u = 0, v[i].v = 0;
			v[i].color = color;
		}
		al_draw_prim(v, nullptr, nullptr, 0, rays + 2, ALLEGRO_PRIM_TRIANGLE_FAN);
	}
}
