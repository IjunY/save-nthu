#ifndef SOUNDCENTER_H_INCLUDED
#define SOUNDCENTER_H_INCLUDED

#include <map>
#include <string>
#include <utility>
#include <vector>
#include <allegro5/allegro_audio.h>

class SoundCenter
{
public:
	static SoundCenter *get_instance() {
		static SoundCenter SC;
		return &SC;
	}
	~SoundCenter();
	bool init();
	void update();
	void play(const std::string &path);
	void play_music(const std::string &path);
private:
	SoundCenter() : music{nullptr} {}
	ALLEGRO_SAMPLE_INSTANCE *create_instance(const std::string &path, ALLEGRO_PLAYMODE mode, double volume);
	std::map<std::string, std::pair<ALLEGRO_SAMPLE*, std::vector<ALLEGRO_SAMPLE_INSTANCE*>>> samples;
	ALLEGRO_SAMPLE_INSTANCE *music;
};

#endif
