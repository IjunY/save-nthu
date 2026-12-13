#include "Shape.h"
#include "Point.h"
#include "Rectangle.h"
#include "Circle.h"
#include "../Utils.h"
#include <algorithm>

using namespace std;

static bool check_overlap(const Point &p1, const Point &p2) {
	return (p1.x == p2.x) && (p1.y == p2.y);
}

static bool check_overlap(const Point &p, const Rectangle &r) {
	return (r.x1 <= p.x && p.x <= r.x2) && (r.y1 <= p.y && p.y <= r.y2);
}

// The template has this comparison reversed (true when the point is outside the circle).
static bool check_overlap(const Point &p, const Circle &c) {
	return (c.r * c.r) >= Point::dist2(p, Point(c.x, c.y));
}

static bool check_overlap(const Rectangle &r1, const Rectangle &r2) {
	return !(r1.x2 < r2.x1 || r2.x2 < r1.x1 || r1.y2 < r2.y1 || r2.y2 < r1.y1);
}

static bool check_overlap(const Rectangle &r, const Circle &c) {
	double x = max(r.x1, min(c.x, r.x2));
	double y = max(r.y1, min(c.y, r.y2));
	return (c.r * c.r) >= Point::dist2(Point(c.x, c.y), Point(x, y));
}

static bool check_overlap(const Circle &c1, const Circle &c2) {
	double d = c1.r + c2.r;
	return (d * d) >= Point::dist2(Point(c1.x, c1.y), Point(c2.x, c2.y));
}

bool
Point::overlap(const Shape &s) const {
	switch(s.getType()) {
		case ShapeType::POINT: return check_overlap(*this, static_cast<const Point&>(s));
		case ShapeType::RECTANGLE: return check_overlap(*this, static_cast<const Rectangle&>(s));
		case ShapeType::CIRCLE: return check_overlap(*this, static_cast<const Circle&>(s));
	}
	GAME_ASSERT(false, "unknown ShapeType.");
}

bool
Rectangle::overlap(const Shape &s) const {
	switch(s.getType()) {
		case ShapeType::POINT: return check_overlap(static_cast<const Point&>(s), *this);
		case ShapeType::RECTANGLE: return check_overlap(*this, static_cast<const Rectangle&>(s));
		case ShapeType::CIRCLE: return check_overlap(*this, static_cast<const Circle&>(s));
	}
	GAME_ASSERT(false, "unknown ShapeType.");
}

bool
Circle::overlap(const Shape &s) const {
	switch(s.getType()) {
		case ShapeType::POINT: return check_overlap(static_cast<const Point&>(s), *this);
		case ShapeType::RECTANGLE: return check_overlap(static_cast<const Rectangle&>(s), *this);
		case ShapeType::CIRCLE: return check_overlap(*this, static_cast<const Circle&>(s));
	}
	GAME_ASSERT(false, "unknown ShapeType.");
}
