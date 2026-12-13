#ifndef CIRCLE_H_INCLUDED
#define CIRCLE_H_INCLUDED

#include "Shape.h"

class Circle : public Shape
{
public:
	bool overlap(const Shape &s) const override;
	double center_x() const override { return x; }
	double center_y() const override { return y; }
	void update_center_x(const double &x) override { this->x = x; }
	void update_center_y(const double &y) override { this->y = y; }
	ShapeType getType() const override { return ShapeType::CIRCLE; }
public:
	Circle() : x{0}, y{0}, r{0} {}
	Circle(double x, double y, double r) : x{x}, y{y}, r{r} {}
	double x, y, r;
};

#endif
