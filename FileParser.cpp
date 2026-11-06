#include "FileParser.h"
#include "HexUtils.h"
#include <fstream>
bool FileParser::parseFile(const std::string& fileName,std::vector<uint8_t>& bytes) {
	std::ifstream file(fileName);//to read file;
	if (!file.is_open()) {
		return false;
	}
	bytes.clear();
	std::string digits;
	char c;
	while (file.get(c)) {//to read character character in file;
		if (c == ' ' || c == '\n' || c == '\r' || c == '\t')
			continue;                     //to goback to the start of the line   
		if (!HexUtils::isHexDigit(c)) {

			return false;
		}
		digits += c;

	}
	if (digits.size() % 2 != 0) {
		return false;
	}
	for (size_t i = 0; i < digits.size(); i += 2) {// Using size_t instead of int to avoid compiler warnings and s handle large string sizes (unsigned, architecture-dependent)
		std::string pair = digits.substr(i, 2);
		bytes.push_back(HexUtils::hexToByte(pair));
	}
	return true;
}