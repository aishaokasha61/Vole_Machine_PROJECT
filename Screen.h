#pragma once
#include <cstdint>
#include <string>
class Screen {
private:
	std::string output;
public:
	void show(uint8_t value);
	void clear();
	const std::string& getOutput() const;//1st const returned text read only but 2nd const function does not modify Screen read only

};