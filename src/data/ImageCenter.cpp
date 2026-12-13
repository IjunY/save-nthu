#include "ImageCenter.h"
#include <allegro5/bitmap_io.h>
#include "../Utils.h"

ImageCenter::~ImageCenter() {
	for(auto &[path, bitmap] : bitmaps)
		al_destroy_bitmap(bitmap);
}

ALLEGRO_BITMAP*
ImageCenter::get(const std::string &path) {
	auto it = bitmaps.find(path);
	if(it != bitmaps.end()) return it->second;
	ALLEGRO_BITMAP *bitmap = al_load_bitmap(path.c_str());
	GAME_ASSERT(bitmap != nullptr, "cannot find image: %s.", path.c_str());
	bitmaps[path] = bitmap;
	return bitmap;
}
