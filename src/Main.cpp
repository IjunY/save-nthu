#define ALLEGRO_NO_MAGIC_MAIN
#include "Game.h"
#include <string>

// "./game --test" only checks that every level file loads, without opening a window.
int real_main(int argc, char **argv) {
	bool test_mode = argc > 1 && std::string(argv[1]) == "--test";
	Game game(test_mode);
	if(test_mode) game.test_levels();
	else game.execute();
	return 0;
}

int main(int argc, char **argv) {
	return al_run_main(argc, argv, real_main);
}
