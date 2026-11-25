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
        size_t start = line.find_first_not_of(" \t\r\n");

       if (start == std::string::npos || line[start] == ';') {
            continue;
        }

       if (start + 4 > line.length()) {
            return false;
        }

       std::string hexCode = line.substr(start, 4);

        for (char c : hexCode) {
            if (!HexUtils::isHexDigit(c)) {
                return false;
            }
        }

        bytes.push_back(HexUtils::hexToByte(hexCode.substr(0, 2)));
        bytes.push_back(HexUtils::hexToByte(hexCode.substr(2, 2)));
    }
    return true;
}