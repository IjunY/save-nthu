#ifndef UTILS_H_INCLUDED
#define UTILS_H_INCLUDED

#include <cstdio>
#include <cstdlib>
#include <random>
#include <allegro5/system.h>

#define GAME_ASSERT(condition, ...) { \
	if(!(condition)) { \
		fprintf(stderr, "Error at line %d in file %s.\n", __LINE__, __FILE__); \
		fprintf(stderr, "Error message: "); \
		fprintf(stderr, __VA_ARGS__); \
		fputs("\n", stderr); \
		al_uninstall_system(); \
		exit(1); \
	} \
}

#ifdef DEBUG
	#define debug_log(...) printf(__VA_ARGS__)
#else
	#define debug_log(...)
#endif

constexpr double PI = 3.14159265358979323846;

inline std::mt19937 &rng() {
	static std::mt19937 engine{std::random_device{}()};
	return engine;
}

inline double rand_real(double lo, double hi) {
	return std::uniform_real_distribution<double>{lo, hi}(rng());
}

// Both ends are inclusive.
inline int rand_int(int lo, int hi) {
	return std::uniform_int_distribution<int>{lo, hi}(rng());
}

#endif
