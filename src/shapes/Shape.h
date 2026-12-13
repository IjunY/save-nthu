#ifndef SHAPE_H_INCLUDED
#define SHAPE_H_INCLUDED

enum class ShapeType {
	POINT, RECTANGLE, CIRCLE
};

class Shape
{
public:
	virtual bool overlap(const Shape &s) const = 0;
	virtual double center_x() const = 0;
	virtual double center_y() const = 0;
	virtual void update_center_x(const double &x) = 0;
	virtual void update_center_y(const double &y) = 0;
	virtual ShapeType getType() const = 0;
	virtual ~Shape() {}
};

#endif
