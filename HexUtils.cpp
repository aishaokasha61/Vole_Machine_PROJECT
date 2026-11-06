#include"HexUtils.h"
bool HexUtils::isHexDigit(char c) {
	return (c >= '0' && c <= '9') ||
		(c >= 'A' && c <= 'F') ||
		(c >= 'a' && c <= 'f'); 
}
int HexUtils::HexCharToInt(char c) {
	if (c >= '0' && c <= '9') return c - '0';
	if (c >= 'A' && c <= 'F')return c - 'A' + 10;
	if (c >= 'a' && c <= 'f')return c - 'a' + 10;
	return -1;// if not hex;

}
char HexUtils::IntToHexChar(int v) {
	const char* digits = "0123456789ABCDEF";//char array;
	return digits[v & 0xF];//return char in index v//to print in string;

}
bool HexUtils::IsValidHex(const std::string& s) {
	if (s.empty()) {
		return false;
	}
	for (char c : s) {
		if (!isHexDigit(c)) {
			return false;
		}
	}
	return true;
}
uint8_t HexUtils::hexToByte(const std::string& s) {
	int value = 0;
	for (char c : s) {
		value = value * 16 + HexCharToInt(c);
	}
	return static_cast<uint8_t>(value);// Explicitly cast from 4byte int to 1byte uint8_t 0->255 to match return type and avoid compiler warning
}
std::string HexUtils::byteToHex(uint8_t v) {
	std::string result;// Create  empty string to store two hex characters
	result += IntToHexChar(v >> 4);// Extract top 4 bits by shifting right, then convert to its hex character ('0'-'F')
	result += IntToHexChar(v & 0xF);// Extract bottom 4 bits using bitwise AND  convert to its hex character ('0'-'F')
	return result;	// Return the resulting 2 character hexadecimal string 26->"1A"
}


