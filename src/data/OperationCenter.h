#ifndef OPERATIONCENTER_H_INCLUDED
#define OPERATIONCENTER_H_INCLUDED

class OperationCenter
{
public:
	static OperationCenter *get_instance() {
		static OperationCenter OC;
		return &OC;
	}
	void update();
	// Objects affected by darkness.
	void draw();
	// Objects drawn above the darkness: bullets, warnings and prompts.
	void draw_overlay();
private:
	OperationCenter() {}
	void _update_enemies();
	void _update_bullets();
	void _update_bullet_hits();
	void _update_hazards();
	void _remove_dead();
};

#endif
