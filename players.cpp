#include "players.h"
#include <iostream>

player::player(std::string pName, std::string cName, int l, int s, int d, int c, int i, int w, int ch, std::string n)
{
	playerName = pName;
	charName = cName;
	level = l;
	str = s;
	dex = d;
	_const = c;
	_int = i;
	wis = w;
	cha = ch;
	notes = n;
}