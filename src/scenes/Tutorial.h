#ifndef TUTORIAL_H_INCLUDED
#define TUTORIAL_H_INCLUDED

#include <cstddef>

// Shows one hint at a time in the first zone and moves on when the player does it.
class Tutorial
{
public:
	void update();
	void draw() const;
private:
	size_t step = 0;
};

#endif
