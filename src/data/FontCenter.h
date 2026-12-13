#ifndef FONTCENTER_H_INCLUDED
#define FONTCENTER_H_INCLUDED

#include <array>
#include <map>
#include <string>
#include <allegro5/allegro_font.h>

// Cubic 11 is drawn on a 12 pixel grid: any size that is not a multiple of 12 looks broken.
namespace FontSize
{
	static constexpr int MEDIUM = 24, LARGE = 36, TITLE = 72;
	static constexpr std::array<int, 3> list({MEDIUM, LARGE, TITLE});
};

class FontCenter
{
public:
	static FontCenter *get_instance() {
		static FontCenter FC;
		return &FC;
	}
	~FontCenter();
	void init();
	// For text on top of the battle, where the background can be bright or dark.
	void draw_outlined(int size, ALLEGRO_COLOR color, double x, double y, int align, const std::string &text) const;
	// Supports English and Traditional Chinese.
	std::map<int, ALLEGRO_FONT*> cubic;
private:
	FontCenter() {}
};

#endif
