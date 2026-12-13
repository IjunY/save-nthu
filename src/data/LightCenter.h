#ifndef LIGHTCENTER_H_INCLUDED
#define LIGHTCENTER_H_INCLUDED

#include <vector>
#include <allegro5/allegro.h>
#include "../shapes/Point.h"

struct Light {
	Point pos;
	double radius;
	ALLEGRO_COLOR color;
};

class LightCenter
{
public:
	static LightCenter *get_instance() {
		static LightCenter LC;
		return &LC;
	}
	void init();
	void destroy();
	bool is_lit(const Point &p) const;
	void draw();
private:
	LightCenter() : light_map{nullptr} {}
	std::vector<Light> world_lights() const;
	void draw_light(const Light &light) const;
	ALLEGRO_BITMAP *light_map;
};

#endif
