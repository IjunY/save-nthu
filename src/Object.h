#ifndef OBJECT_H_INCLUDED
#define OBJECT_H_INCLUDED

#include "shapes/Shape.h"
#include "shapes/Point.h"
#include <memory>

class Object
{
public:
	virtual ~Object() {}
	virtual void draw() = 0;
	Point center() const { return Point{shape->center_x(), shape->center_y()}; }
	void set_center(const Point &p) {
		shape->update_center_x(p.x);
		shape->update_center_y(p.y);
	}
public:
	std::unique_ptr<Shape> shape;
	// Objects never delete themselves: they clear this flag and OperationCenter removes them.
	bool alive = true;
};

#endif
