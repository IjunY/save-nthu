#ifndef LAMP_H_INCLUDED
#define LAMP_H_INCLUDED

#include <allegro5/color.h>
#include "../Object.h"

// Purple ghost fire. It becomes a warm white campus light once the zone's power is restored.
class Lamp : public Object
{
public:
	Lamp(const Point &p, double radius, bool flickering);
	void update();
	void draw() override;
	// seconds = 0 keeps the lamp off until something relights it.
	void extinguish(double seconds = 0);
	void relight();
	void force_on(double seconds) { force_timer = seconds; }
	void restore() { restored = true; }
	bool is_on() const { return restored || force_timer > 0 || (lit && !flicker_off); }
	bool needs_relight() const { return !lit && !restored; }
	bool is_restored() const { return restored; }
	ALLEGRO_COLOR color() const;
	const double radius;
private:
	const bool flickering;
	bool lit = true;
	bool restored = false;
	bool flicker_off = false;
	double time = 0;
	double off_timer = 0;
	double force_timer = 0;
	double flicker_timer = 0;
};

#endif
