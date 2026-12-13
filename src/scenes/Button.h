#ifndef BUTTON_H_INCLUDED
#define BUTTON_H_INCLUDED

#include <string>
#include "../shapes/Rectangle.h"

class Button
{
public:
	Button(double cx, double cy, double w, double h, const std::string &label);
	bool is_hovered() const;
	bool is_clicked() const;
	void draw() const;
	std::string label;
private:
	Rectangle region;
};

#endif
