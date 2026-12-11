#ifndef CVD_h
#define CVD_h

#include <iostream>
#include <vector>
#include <string>

using namespace std;

//Validates hexadecimal color codes
class HEX{
    
    private:
        string hexadecimal; // Stores the hex color string

    public:
        
        // Default constructor and Constructor with parameters
        HEX() = default; 
        HEX(string hex);
        
        // Checks if a given string is a valid hexadecimal
        bool ValidHex(string hex);

        // Converts a hex color code into an RGB color code
        void HextoRGB(string hex, int& r, int& g, int& b);

};
#endif