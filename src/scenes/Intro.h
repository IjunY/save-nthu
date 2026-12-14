#ifndef INTRO_H_INCLUDED
#define INTRO_H_INCLUDED

#include <cstddef>

// The story of the zone, typed out line by line over the dimmed level before the fight.
// Enter or a left click finishes the current line or shows the next one; Esc skips the rest.
class Intro
{
public:
	// Returns true when the fight can start.
	bool update();
	void draw() const;
private:
	bool line_done() const;
	size_t line = 0;   // the line being typed
	double typed = 0;  // characters of that line shown so far
	double time = 0;
	bool done = false;
};

#endif
