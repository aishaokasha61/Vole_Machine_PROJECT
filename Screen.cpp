#include"Screen.h"
void Screen::write(uint8_t value) {
	output += static_cast<char>(value);// Convert byte (0-255) to ASCII character and put it to the end of the screen output
}
void Screen::clear() {
	output.clear();
}
const std::string& Screen::getOutput() const {
	return output;
}