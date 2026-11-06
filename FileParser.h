#pragma once
#include <string>
#include <vector>
#include <cstdint>
class FileParser {
public:
	static bool parseFile(const std::string& fileName,std::vector<uint8_t>& bytes);
};
