#ifndef POINT_H_INCLUDED
#define POINT_H_INCLUDED

#include "Shape.h"
#include <cmath>

class Point : public Shape
{
public:
	static double dist2(const Point &p1, const Point &p2) {
		return (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y);
	}
	static double dist(const Point &p1, const Point &p2) {
		return std::sqrt(dist2(p1, p2));
	}
	static double angle(const Point &from, const Point &to) {
		return std::atan2(to.y - from.y, to.x - from.x);
	}
	Point moved(double angle, double length) const {
		return Point{x + std::cos(angle) * length, y + std::sin(angle) * length};
	}
public:
	bool overlap(const Shape &s) const override;
	double center_x() const override { return x; }
	double center_y() const override { return y; }
	void update_center_x(const double &x) override { this->x = x; }
	void update_center_y(const double &y) override { this->y = y; }
	ShapeType getType() const override { return ShapeType::POINT; }
public:
	Point() : x{0}, y{0} {}
	Point(double x, double y) : x{x}, y{y} {}
	double x, y;
};

#endif
