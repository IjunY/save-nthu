#ifndef IMAGECENTER_H_INCLUDED
#define IMAGECENTER_H_INCLUDED

#include <map>
#include <string>
#include <allegro5/bitmap.h>

class ImageCenter
{
public:
	static ImageCenter *get_instance() {
		static ImageCenter IC;
		return &IC;
	}
	~ImageCenter();
	ALLEGRO_BITMAP *get(const std::string &path);
private:
	ImageCenter() {}
	std::map<std::string, ALLEGRO_BITMAP*> bitmaps;
};

#endif
