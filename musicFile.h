#pragma once
#include <string>


class musicF
{
public:
	std::string mood;
	std::string name;
	std::string url;
	std::string _notes;

	musicF(std::string m = "", std::string n = "", std::string u = "", std::string notes = "");
	void playMusic();
};

