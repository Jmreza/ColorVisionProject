#include "CVD.h"
#include <cctype>

using namespace std;

// Default constructor and Constructor with parameters
HEX::HEX(string hex){
    hexadecimal = hex;
}

// Checks if a given string is a valid hexadecimal
bool HEX::ValidHex(string hex){
    if (hex.size() != 7 || hex.at(0) != '#') {
        return false;
    }
    for (size_t i=1; i < hex.size(); i++) {
        if ( !isxdigit(hex.at(i))) {
        return false;
        }
    }
    return true;
}

// Converts a hex color code into an RGB color code
void HEX::HextoRGB(string hex, int& r, int& g, int& b){
    if (!ValidHex(hex)){
        return;
    }

    string hexDigits = hex.substr(1);
    
    r = stoi(hexDigits.substr(0, 2), nullptr, 16);
    g = stoi(hexDigits.substr(2, 2), nullptr, 16);
    b = stoi(hexDigits.substr(4, 2), nullptr, 16);
}