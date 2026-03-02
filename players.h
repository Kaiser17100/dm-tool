#pragma once
#include <string>

class player
{
public:
	std::string playerName;
	std::string charName;
	std::string level;
	int str;
	int dex;
	int _const;
	int _int;
	int wis;
	int cha;
	std::string notes;

	player(std::string pName = "", std::string cName = "", int l = 1, int s = 1, int d = 1, int c = 1, int i = 1, int w = 1, int ch = 1, std::string n = "");
};

