#ifndef OILPUDDLE_H_INCLUDED
#define OILPUDDLE_H_INCLUDED

#include "../Object.h"

// Left behind by CafeteriaLady. Player checks these for slipping and damage.
class OilPuddle : public Object
{
public:
	OilPuddle(const Point &p);
	void update();
	void draw() override;
private:
	double life;
};

#endif
