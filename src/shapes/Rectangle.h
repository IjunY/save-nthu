#ifndef RECTANGLE_H_INCLUDED
#define RECTANGLE_H_INCLUDED

#include "Shape.h"

class Rectangle : public Shape
{
public:
	bool overlap(const Shape &s) const override;
	double center_x() const override { return (x1 + x2) / 2; }
	double center_y() const override { return (y1 + y2) / 2; }
	void update_center_x(const double &x) override {
		double dx = x - center_x();
		x1 += dx, x2 += dx;
	}
	void update_center_y(const double &y) override {
		double dy = y - center_y();
		y1 += dy, y2 += dy;
	}
	ShapeType getType() const override { return ShapeType::RECTANGLE; }
public:
	Rectangle() : x1{0}, y1{0}, x2{0}, y2{0} {}
	Rectangle(double x1, double y1, double x2, double y2) : x1{x1}, y1{y1}, x2{x2}, y2{y2} {}
	double x1, y1, x2, y2;
};

#endif
