#include "defs.h"
#include "iostream"

void DBG::exit(const char* str) {
	std::cerr << "DEBUG EXIT: " << str << std::endl;
	exit(0);
}

void DBG::say(const char* str) {
	std::cerr << "DEBUG: " << str << std::endl;
}
