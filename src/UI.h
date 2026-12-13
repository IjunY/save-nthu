#ifndef UI_H_INCLUDED
#define UI_H_INCLUDED

// The battle HUD.
class UI
{
public:
	void draw() const;
private:
	void draw_HP() const;
	void draw_stealth() const;
	void draw_objective() const;
	void draw_weapon() const;
	void draw_boss() const;
};

#endif
