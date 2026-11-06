#pragma once
#include<string>
#include<cstdint>
class HexUtils {
public:
	static bool isHexDigit(char c);
	static int HexCharToInt(char c);
	static char IntToHexChar(int v);
	static bool IsValidHex(const std::string& s);//const read only not change in it;
	static uint8_t hexToByte(const std::string& s);//unit8_t return number 0---->255;
	static std::string byteToHex(uint8_t v);//255->FF;
};
