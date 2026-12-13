#include "SoundCenter.h"
#include "DataCenter.h"
#include "../Utils.h"

using namespace std;

namespace SoundSetting {
	constexpr int reserved_samples = 16;
}

SoundCenter::~SoundCenter() {
	for(auto &[path, sample_pair] : samples) {
		auto &[sample, insts] = sample_pair;
		for(ALLEGRO_SAMPLE_INSTANCE *inst : insts)
			al_destroy_sample_instance(inst);
		al_destroy_sample(sample);
	}
}

bool
SoundCenter::init() {
	bool res = true;
	res &= al_restore_default_mixer();
	res &= al_reserve_samples(SoundSetting::reserved_samples);
	res &= (al_get_default_mixer() != nullptr);
	return res;
}

void
SoundCenter::update() {
	if(music) al_set_sample_instance_gain(music, DataCenter::get_instance()->music_volume);
	for(auto &[path, sample_pair] : samples) {
		auto &insts = sample_pair.second;
		for(auto it = insts.begin(); it != insts.end();) {
			if(*it == music || al_get_sample_instance_playing(*it)) ++it;
			else {
				al_destroy_sample_instance(*it);
				it = insts.erase(it);
			}
		}
	}
}

void
SoundCenter::play(const string &path) {
	create_instance(path, ALLEGRO_PLAYMODE_ONCE, DataCenter::get_instance()->sfx_volume);
}

void
SoundCenter::play_music(const string &path) {
	if(music) al_stop_sample_instance(music);
	music = create_instance(path, ALLEGRO_PLAYMODE_LOOP, DataCenter::get_instance()->music_volume);
}

ALLEGRO_SAMPLE_INSTANCE*
SoundCenter::create_instance(const string &path, ALLEGRO_PLAYMODE mode, double volume) {
	auto it = samples.find(path);
	if(it == samples.end()) {
		ALLEGRO_SAMPLE *sample = al_load_sample(path.c_str());
		GAME_ASSERT(sample != nullptr, "cannot find sample: %s.", path.c_str());
		it = samples.insert({path, {sample, {}}}).first;
	}
	auto &[sample, insts] = it->second;
	ALLEGRO_SAMPLE_INSTANCE *instance = al_create_sample_instance(sample);
	insts.emplace_back(instance);
	al_set_sample_instance_playmode(instance, mode);
	al_set_sample_instance_gain(instance, volume);
	al_attach_sample_instance_to_mixer(instance, al_get_default_mixer());
	al_play_sample_instance(instance);
	return instance;
}
