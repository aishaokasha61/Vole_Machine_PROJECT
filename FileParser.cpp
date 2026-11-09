#include "FileParser.h"
#include "HexUtils.h"
#include <fstream>
#include <string>
#include <vector>

bool FileParser::parseFile(const std::string& fileName, std::vector<uint8_t>& bytes) {
    std::ifstream file(fileName);
    if (!file.is_open()) {
        return false;
    }

    bytes.clear();
    std::string line;

    while (std::getline(file, line)) {
        // 1. Find where the first non-space character is
        size_t start = line.find_first_not_of(" \t\r\n");

        // 2. If the line is empty or starts with ';' -> continue (skip it)
        if (start == std::string::npos || line[start] == ';') {
            continue;
        }

        // 3. Check if there are at least 4 characters starting from 'start'
        if (start + 4 > line.length()) {
            return false;
        }

        // 4. Extract exactly the 4 characters
        std::string hexCode = line.substr(start, 4);

        // 5. Validate that ALL 4 characters are valid hex digits
        for (char c : hexCode) {
            if (!HexUtils::isHexDigit(c)) {
                return false;
            }
        }

        // 6. Convert chars 0-1 to a byte, and chars 2-3 to a byte
        bytes.push_back(HexUtils::hexToByte(hexCode.substr(0, 2)));
        bytes.push_back(HexUtils::hexToByte(hexCode.substr(2, 2)));
    }
    return true; // Successfully parsed all lines
}