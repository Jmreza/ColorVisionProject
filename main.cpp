#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <fstream>
#include <cmath>
#include "CVD.h"


using namespace std;

struct RGB { // Handles all RGB values
    int r = 0;
    int g = 0;
    int b = 0;
};

bool valid_Analyze(RGB c, string& result); // Returns true if RGB value is valid and changes the value of result 
void resultList(const vector <string>& pastInfo); // Displays results in a numbered list
void compareColors(RGB c1, RGB c2, string& feedback); // Compares 2 colors and gives 'feedback' potential CVD risks
bool colorPair(string base1, string base2, string a, string b); // Helper function to check 2 colors regardless of their order
string getBaseColorName(RGB c); // Derives the base color of the RGB value
bool isGrayscale(string base); // Helper function to check if a base color is Gray, White, or Black

int main(){
    string username;
    string result = " ";
    string input; // Used to track user input for main function
    string inputC; // Used to track input for 'Compare' block
    vector <string> pastInfo; // Stores all RGB and HEX results 
    string feedback;
    vector <string> pastFeedback; // Stores all color comparisons results
    char understandRGB;
    char understandHex;
    RGB rgb; // Tracks RGB in 'RGB' block
    HEX hex; // Class that filters HEXADECIMAL
    string hexColor;  // Tracks HEX in 'HEX' block

    // 1. Introduction: Prompts user for name and introduces them to the program
    cout << "Please enter your name: "; 
    getline(cin, username);
    cout << "========================================\n";

    cout << "Hello " << username << "! Let's analyze some color combinations using RGB and hexadecimal values!\n";

    // 2. Understanding: Check of understanding for RGB color values
    do{
        cout << "Do you understand the format of an RGB(R/G/B) value(Y/N)?\n";
        cin >> understandRGB;
        cout << "========================================\n";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'

         // 2.1. Understanding: Will provide a description of an RGB value if user answers 'N' or 'n'
        switch (understandRGB){
            case 'Y':
            case 'y':   
                cout << "Great! Let's move on.\n";
                cout << "========================================\n";
                break;
            case 'N':
            case 'n':
                cout << " - An RGB value consists of 3 different numbers that are between 0 and 255.\n";
                cout << " - Each number correlates to a letter of the word RGB that make up the 3 primary colors.\n";
                cout << " - The first number of an RGB value correlates to Red(R), then the second is Green(G), and lastly is Blue(B).\n";
                cout << " - For each letter that contains a high value, it means that your color contains a lot of that primary color.\n";
                cout << " - Likewise, each letter that contains a low value, it means that your color contains few amounts of that primary color.\n";
                cout << "========================================\n";
                break;
            default: // Checks for invalid input
                cout << "Invalid input. Please enter either yes(Y) or no(N).\n";
                cout << "========================================\n";
        }
    }while(understandRGB != 'Y' && understandRGB != 'y' && understandRGB != 'N' && understandRGB != 'n'); // End the loop when user inputs a valid input

    // 3. Understanding: Check of understanding for HEX color values
    do{
        cout << "Do you understand the format of a Hexadecimal color value(Y/N)?\n"; 
        cin >> understandHex;
        cout << "========================================\n";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'

        // 3.1. Understanding: Will provide a description of an HEX value if user answers 'N' or 'n'
        switch(understandHex){
            case 'Y':
            case 'y':   
                cout << "Great! Let's get started.\n";
                cout << "========================================\n"; 
                break;
            case 'N':
            case 'n':
                cout << "Hexadecimal is a base 16 number system 0-f which represent 0-15 in base 10.";
                cout << "A hexadecimal color value consists of a hash '#' followed by 6 hexadecimal digits '#XXXXXX'.\n";
                cout << "Hex color values are broken up into three parts, Red, Green, and Blue in order to create a color code(#RRGGBB).\n";
                cout << "FF would be the equivalent to 255 like in RGB and so, '#FFFFFF' would be equal to '255 255 255' in RGB.\n";
                cout << "========================================\n";
                break;
            default: // Checks for invalid input
                cout << "Invalid input. Please enter either yes(Y) or no(N).\n";
                cout << "========================================\n";
        }
    }while(understandHex != 'Y' && understandHex != 'y' && understandHex != 'N' && understandHex != 'n');

    // 4. Main Function: Prompts user with options to access all uses of the program
    while(true){
    
        cout << "To proceed, choose what you would like to do next by typing 'compare', 'HEX', 'RGB', 'results', 'file', or 'quit'.\n"; // Promts user for main interaction of program
        cin >> input;
        cout << "========================================\n";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'

        // 5. Quit: Will display results on the terminal and write into 'color_analysis_report.txt' file if there are results 
        if(input == "Quit" || input == "quit"){ // Checks user input
            cout << "You have quit the program, thank you for your time!\n";

            if (!pastInfo.empty() || !pastFeedback.empty()){

                // Accesses file and writes into 'color_analysis_report.txt' file
                ofstream writer("color_analysis_report.txt"); // Opens file 
                if (writer.is_open()){ 
                    writer << "========================================\n";
                    writer << "Color Analysis Report for User: " << username << "\n";
                    writer << "========================================\n";
                    writer << "RGB/HEX Results: \n";
                    for (size_t i = 0; i < pastInfo.size(); i++) { // Writes into opened file with data from 'pastInfo' vector 
                        writer << i + 1 << ". " << pastInfo.at(i) << "\n";
                    }
                    writer << "========================================\n";
                    writer << "RGB & HEX Comparison Results: \n";
                    for (size_t i = 0; i < pastFeedback.size(); i++) { // Writes into opened file with data from 'pastFeedback' vector 
                        writer << i + 1 << ". " << pastFeedback.at(i) << "\n";
                    }
                    writer << "========================================\n";
                    writer.close(); // Closes file
                    
                    // Displays results to the terminal
                    cout << "Your final results successfully saved to 'color_analysis_report.txt'!\n";
                    cout << "Here are your final results! \n";
                    if(!pastInfo.empty()){
                        cout << "========================================\n";
                        resultList(pastInfo); // Calls 'resultList' function using 'pastInfo' vector
                        cout << "========================================\n";
                    }
                    if(!pastFeedback.empty()){
                        resultList(pastFeedback); // Calls 'resultList' function using 'pastFeedback' vector
                        cout << "========================================\n";
                    }
                }
            }
            else{ // Displays if there are no results
                cout << "Hopefully you find use for the program next time!\n";
                cout << "========================================\n";
            }
            return 0; // Ends program after writing results into file and user entered 'Quit'/'quit'
        }

        // 6. File: Promts user for a file they would like the program to read and which color value is in the file.
        // Uses 'valid_Analyze' function to check the validity of RGB values.  
        else if(input == "File" || input == "file"){ 
            string fileName;
            string fileChoice;
            string fileHex;
            RGB fileRGB;
            int successfulReads = 0; // Counts how many lines have given back a result
            int lineCount = 0; // Counts how many lines have been read
            
            cout << "This segment reads into files that contain either RGB or HEX color values.\n";
            cout << "Each color value must be by itself, and on a new line.\n";
            cout << "Which color code does your file contain? -- 'RGB' -- or -- 'HEX' --\n";
            cin >> fileChoice;
            cout << "========================================\n";

            if(cin.fail()){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'
                cout << "Please enter 'HEX' or 'RGB'!\n";
                cout << "========================================\n";
                continue;
            }

            // 6.1. File RGB: Extracts RGB values from the file, checks their format, and stores their color in 'pastInfo'
            else if(fileChoice == "RGB" || fileChoice == "rgb" || fileChoice == "Rgb"){
                cout << "Enter the file name: \n";
                cin >> fileName;
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'
                
                ifstream reader(fileName); // Opens given file name

                if(!reader.is_open()){ // Error message if file cannot open
                    cout << "Could not open file '" << fileName << "'. Please check the name and try again!\n";
                    cout << "========================================\n";
                } 
                else{ 
                    while (reader >> fileRGB.r >> fileRGB.g >> fileRGB.b){ // Reads into file for RGB values
                        
                        lineCount++; 
                        if (valid_Analyze(fileRGB, result)){ // Checks if RGB value is valid
                            pastInfo.push_back(result); // Pushes a result from RGB value into 'pastInfo'
                            successfulReads++; 
                        } 
                        else{ 
                            cout << "Line '" << lineCount << "' was skipped. Values out of range (0-255)!\n"; // Helps user find RGB value errors in their file
                            cout << "========================================\n";
                        }
                    } 
                    if(!reader.eof() && reader.fail()) { 
                        lineCount++;
                        cout << "Line '" << lineCount << "' was skipped due to a formatting error (letters/symbols found).\n"; // Helps user find formatting errors within their file
                        cout << "========================================\n";
                        reader.clear(); 
                        reader.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'
                    }
                    cout << "Successfully processed '" << successfulReads << "' color combination(s) from the file!\n"; // Signifies end file
                    cout << "========================================\n";
                    reader.close(); // Closes file
                }
            }
            // 6.2. File Hex: Extracts HEX color values, converts them to RGB, checks their format, and stores the color in 'pastInfo'
            else if(fileChoice == "HEX" || fileChoice == "hex" || fileChoice == "Hex"){
                cout << "Enter the file name: \n";
                cin >> fileName;
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'
                
                ifstream reader(fileName); // Opens given file name

                if(!reader.is_open()){ // Error message if file cannot open
                    cout << "Could not open file '" << fileName << "'. Please check the name and try again!\n";
                    cout << "========================================\n";
                } 
                else{ 
                    while(reader >> fileHex){ // Reads into file for HEX values
                        
                        lineCount++; 
                        if(hex.ValidHex(fileHex)){ // Checks if HEX is valid
                            hex.HextoRGB(fileHex, fileRGB.r, fileRGB.g, fileRGB.b); // Converts HEX to RGB
                            if(valid_Analyze(fileRGB, result)){ // Checks if RGB value is valid
                                pastInfo.push_back(result); // Pushes a result from RGB value into 'pastInfo'
                                successfulReads++;
                            }
                        } 
                        else{ 
                            cout << "Line '" << lineCount << "' was skipped. Invalid format!\n"; // Helps user find HEX value errors in their file
                            cout << "========================================\n";
                        }
                    } 
                    if(!reader.eof() && reader.fail()) { 
                        lineCount++;
                        cout << "Line '" << lineCount << "' was skipped due to a formatting error (letters/symbols found).\n"; // Helps user find formatting errors within their file
                        cout << "========================================\n";
                        reader.clear(); 
                        reader.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'
                    }   
                    cout << "Successfully processed '" << successfulReads << "' color combination(s) from the file!\n"; // Signifies end file
                    cout << "========================================\n";
                    reader.close(); // Closes file
                } 
            }
            else{ // Error message for invalid 'RGB' or 'HEX' input
                cout << "Invalid input, please try again.\n";
                cout << "========================================\n";
            }
        } 
        // 7. Comparison: Prompts the user for 'HEX' or 'RGB' and compares 2 of those values. The program responds with feedback to help people with CVDs
        else if(input == "Compare" || input == "compare"){
            string c1, c2;
            RGB C1, C2;
            
            cout << "Are you comparing 'RGB' or 'HEX'?\n";
            cin >> inputC;
            cout << "========================================\n";             

            if(cin.fail()){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'
                cout << "Please enter 'RGB' or 'HEX'!\n";
                continue;
            }
            // 7.1 Comparing Hex: Prompts the user for 2 HEX color values and checks their validity.
            // Converts them to RGB values, compares the values with 'compareColors' function, and stores feedback in 'pastFeedback'
            else if(inputC == "HEX" || inputC == "hex" || inputC == "Hex"){   
                cout << "========================================\n";             
                cout << "Please enter the first hexadecimal color value: \n";
                cin >> c1;
                cout << "Please enter the second hexadecimal color value: \n";
                cin >> c2;
                cout << "========================================\n";

                if(cin.fail()){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'
                    cout << "Invalid input, please try again.\n";
                    cout << "========================================\n";
                    continue;
                }
                else if(hex.ValidHex(c1) && hex.ValidHex(c2)){ // Checks validity of HEX, converts HEX to RGB, compares colors, and pushes feedback into 'pastFeeback'
                    hex.HextoRGB(c1, C1.r, C1.g, C1.b);
                    hex.HextoRGB(c2, C2.r, C2.g, C2.b);
                    compareColors(C1, C2, feedback);
                    cout << "Here are your results: " << feedback << endl; 
                    pastFeedback.push_back(feedback); 
                    cout << "========================================\n";
                }
                else{ // Error message for invalid HEX input
                    cout << "Invalid input, please try again.\n";
                    cout << "========================================\n";
                }
                
            }

            // 7.2. Comparing RGB: Prompts user for 2 seperate RGB values and checks the RGB values validity.
            // Compares the RGB values with 'compareColors', and stores feedback in 'pastFeedback'
            else if(inputC == "RGB" || inputC == "rgb" || inputC == "Rgb"){ 
                cout << "Enter first Red value (0-255): \n"; 
                cin >> C1.r;
                cout << "Enter first Green value (0-255): \n"; 
                cin >> C1.g;
                cout << "Enter first Blue value (0-255): \n"; 
                cin >> C1.b;
                cout << "========================================\n";

                cout << "Enter second Red value (0-255): \n"; 
                cin >> C2.r;
                cout << "Enter second Green value (0-255): \n";
                cin >> C2.g;
                cout << "Enter second Blue value (0-255): \n";
                cin >> C2.b;
                cout << "========================================\n";

                if(cin.fail()){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'
                    cout << "Please enter a correctly formatted RGB value!\n";
                    cout << "========================================\n";
                    continue;
                }
                else if(valid_Analyze(C1, result) && valid_Analyze(C2, result)){ // Checks RGB validity, compares colors, and pushes results into 'pastFeedback'
                    compareColors(C1, C2, feedback);
                    cout << "Here are your results: " << feedback << endl;
                    pastFeedback.push_back(feedback);
                    cout << "========================================\n";
                }
                else{ // Error message for invalid RGB input
                    cout << "Invalid RGB values, please try again.\n";
                    cout << "========================================\n";
                }
            }
            else{ // Error message for invalid 'RGB' or 'HEX'
                cout << "Please enter 'RGB' or 'HEX'!\n";
                cout << "========================================\n";
            }
        }
        // 8. Hex: Promts the user for HEX color value, converts HEX to RGB, sources results with RGB value, and pushes results into 'pastInfo'
        else if(input == "HEX" || input == "hex" || input == "Hex"){
            
            cout << "Enter a hexadecimal value: \n";
            cin >> hexColor; 
            cout << "========================================\n";             

            if(cin.fail()){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'
                cout << "Please enter a correctly formatted HEXADECIMAL value!\n";
                cout << "========================================\n";
                continue;
            }
            else if(hex.ValidHex(hexColor)){ // Checks validity of HEX color value, converts HEX to RGB, sources results, and pushes results into 'pastInfo' 
                hex.HextoRGB(hexColor, rgb.r, rgb.g, rgb.b);
                if(valid_Analyze(rgb, result)){
                    cout << "Here are your results: " << result << endl;
                    pastInfo.push_back(result);
                    cout << "========================================\n";
                }
            }
            else{ // Error message for invalid HEX input
                cout << "Invalid HEXADECIMAL value, please try again.\n";
                cout << "========================================\n";
            }
        }
        // 9. RGB: Promts user for Red, Green, and Blue RGB values, checks validity, sources results, and pushes results into 'pastInfo'
        else if(input == "RGB" || input == "rgb" || input == "Rgb"){ 

            cout << "Enter Red value (0-255): \n";
            cin >> rgb.r;
            cout << "Enter Green value (0-255): \n"; 
            cin >> rgb.g;
            cout << "Enter Blue value (0-255): \n"; 
            cin >> rgb.b;
            cout << "========================================\n";

            if (cin.fail()){ // Checks for cin error
                cout << "Please enter numbers only, not letters or symbols.\n";
                cout << "========================================\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clears past input until a new line '\n'
                continue;
            }
            if (valid_Analyze(rgb, result)){ // Checks validity of RGB value, sources results, and pushes results into 'pastInfo'
                cout << "Here are your results: " << result << endl; 
                pastInfo.push_back(result); 
                cout << "========================================\n";
            }
            else{ // Error message for invalid RGB input
                cout << "Invalid RGB values, please try again.\n"; 
                cout << "========================================\n";
            }
        }
        // 10. Results: Prints results from 'pastInfo' and 'pastFeedback' into the terminal with the use of the 'resultList' function
        else if(input == "Results" || input == "results"){ 
            if(!pastInfo.empty() || !pastFeedback.empty()){ 
                cout << "Here are your current results! \n";
                cout << "========================================\n";
                if(!pastInfo.empty()){  // Calls 'resultList' function using 'pastInfo' vector
                    resultList(pastInfo);
                    cout << "========================================\n";
                }
                if(!pastFeedback.empty()){  // Calls 'resultList' function using 'pastFeedback' vector
                    resultList(pastFeedback);
                    cout << "========================================\n";
                }
            }
            else{ // Message when 'pastInfo' and 'pastFeedback' are empty
                cout << "You have no information stored. Please try again!\n"; 
                cout << "========================================\n";
            }
        }
        else{ // Error message for invalid input
            cout << "Unexpected output. Please enter a correct input.\n";
            cout << "========================================\n";
        }
    }
}
bool valid_Analyze(RGB c, string& result){ // Returns true if RGB values are within 0 - 255 and stores results in 'result'
    if (c.r < 0 || c.r > 255 || c.g < 0 || c.g > 255 || c.b < 0 || c.b > 255){ // Checks if RGB values are within range of 0 - 255
        return false;
    }

    int maxVal = max({c.r, c.g, c.b}); // Finds the largest RGB value
    int minVal = min({c.r, c.g, c.b}); // Finds the smallest RGB value
    int delta = maxVal - minVal; // Difference between the largest and smallest RGB value
    float brightness = (c.r + c.g + c.b) / 3.0f; // Average brightness of the 3 RGB values

    // 1. Grayscale (Black, White, and Greys)
    if (delta < 25) {
        if (maxVal < 30) {
            result = "Black";
        } else if (maxVal < 95) {
            result = "Dark Grey";
        } else if (minVal > 225) {
            result = "White";
        } else if (maxVal > 180) {
            result = "Light Grey";
        } else {
            result = "Grey";
        }
        result += " (" + to_string(c.r) + " " + to_string(c.g) + " " + to_string(c.b) + ")";
        return true;
    }

    // 2. Determine the shade of the RGB value ("Pastel ", "Dark ", or "Light ")
    string shade = "";
    if (brightness > 170 && delta < 100) {
        shade = "Pastel ";
    } else if (maxVal < 110) {
        shade = "Dark ";
    } else if (minVal > 130) {
        shade = "Light ";
    }

    // 3. Extract the base color with the 'getBaseColorName' function and create string of results with 'shade', 'color', and the RGB value
    string color = "";
    color = getBaseColorName(c); // Extracts the base color using the RGB variable 'c'

    result = shade + color + " (" + to_string(c.r) + " " + to_string(c.g) + " " + to_string(c.b) + ")";
    return true;
}
void resultList(const vector <string>& pastInfo){ // Uses a vector and pass by references to change the vector 
    for(size_t i = 0; i < pastInfo.size(); i++){ // Returns a numbered list of all stored info in the vector
        cout << i + 1 << ". " << pastInfo.at(i) << endl;
    }
}
string getBaseColorName(RGB c){ // Derives the base color of the RGB
    int maxVal = max({c.r, c.g, c.b}); // Extracts the largest RGB value
    int minVal = min({c.r, c.g, c.b}); // Extracts the smallest RGB value
    int delta = maxVal - minVal; // Finds the difference between the largest and smallest RGB value
    float brightness = (c.r + c.g + c.b) / 3.0f; // Brightness is the average between the 3 RGB values

    // 1. Grayscale (Black, White, and Greys)
    if(delta < 25){
        if(brightness < 45){
            return "Black";
        } 
        else if(brightness > 210){
            return "White";
        }
        else{
            return "Gray";
        }
        
    }
    string color = "";
    int tolerance = 35; // How close two channels must be to blend into a secondary color

    // 2. Sources Red dominant colors
    if (c.r >= c.g && c.r >= c.b) { // Red is highest
        if(c.g >= c.b && (c.r - c.g) <= tolerance){ // Green is second highest and less than tolerance
            if(c.g > c.r * 0.75){ // 
                return "Yellow";
            }
            else{
                return "Orange";
            }
        }
        else if(c.b > c.g && (c.r - c.b) <= tolerance){ // Blue is second highest and less than tolerance
            return "Magenta";
        } 
        else{ // Red is the most dominant color
            if (brightness > 170 && delta < 100){ // Red is highest with high brightness
                return "Pink";
            } 
            else{
                return "Red";
            }
        }
    } 

    // 3. Sources Green dominant colors
    else if(c.g >= c.r && c.g >= c.b){ // Green is highest 
        if(c.r >= c.b && (c.g - c.r) <= tolerance){ // Red is second highest and less than tolerance
            return "Yellow";
        } 
        else if(c.b > c.r && (c.g - c.b) <= tolerance){ // Blue is second highest and less than tolerance
            return "Cyan";
        } 
        else{ // Green is the most dominant color
            return "Green";
        }
    } 
    else{ // Blue is highest
        if(c.r >= c.g && (c.b - c.r) <= tolerance){ // Red is second highest and less than tolerance
            return "Purple";
        }
        else if(c.g > c.r && (c.b - c.g) <= tolerance){ // Green is second highest and less than tolerance
            return "Cyan";
        }
        else{ // Blue is the most dominant color
            return "Blue";
        }
    }
}
void compareColors(RGB c1, RGB c2, string& feedback){ // Compares two RGB colors for contrast and CVD confusion risks
    string base1 = getBaseColorName(c1);
    string base2 = getBaseColorName(c2);

    // 1. Creates the perceived brightness
    float luma1 = 0.299f * c1.r + 0.587f * c1.g + 0.114f * c1.b;
    float luma2 = 0.299f * c2.r + 0.587f * c2.g + 0.114f * c2.b;
    float brightnessDiff = abs(luma1 - luma2);
    
    // Assigns contrast a value based on value of 'brightnessDiff'
    string contrast;
    if(brightnessDiff >= 125.0f){
        contrast = "High Contrast (Very easy to distinguish by brightness alone)";
    }
    else if (brightnessDiff >= 60.0f){
       contrast = "Moderate Contrast (Distinguishable, though not ideal for small text)";
    }
    else{
        contrast = "Low Contrast WARNING (Similar brightness, hard to tell apart if hues blend)";
    }

    string confusionWarning = "None — These hues remain distinct across most CVD types.";

    // 2. Checks 'base1' and 'base2' for potential CVD risks with the helper function 'colorPair'
    // Uses the 'isgrayScale' function to go through all possible colors of gray scale
    if(base1 == base2 && !isGrayscale(base1)){
        confusionWarning = "HIGH RISK — Both are shades of " + base1 + ", rely on brightness contrast to tell them apart.";
    }
    else if(colorPair(base1, base2, "Red", "Green") || colorPair(base1, base2, "Green", "Orange") || colorPair(base1, base2, "Red", "Orange")){
        confusionWarning = "HIGH RISK (Protanopia/Deuteranopia) — Red, Green, and Orange often blend into muddy yellow/brown.";
    }
    else if(colorPair(base1, base2, "Blue", "Purple") || colorPair(base1, base2, "Cyan", "Purple")){
        confusionWarning = "HIGH RISK (Protanopia/Deuteranopia) — Purple loses its red component and looks nearly identical to Blue.";
    }
    else if(((base1 == "Pink" || base1 == "Green") && isGrayscale(base2)) ||
            ((base2 == "Pink" || base2 == "Green") && isGrayscale(base1)) ||
            colorPair(base1, base2, "Pink", "Cyan")){
        confusionWarning = "MODERATE RISK (Protanopia/Deuteranopia) — Muted pinks/greens can appear neutral grey.";
    }
    else if(colorPair(base1, base2, "Blue", "Green") || colorPair(base1, base2, "Yellow", "Pink")){
        confusionWarning = "MODERATE RISK (Tritanopia) — Blue/Green and Yellow/Pink can be confused in Blue and Yellow CVD.";
    }

    // 3. Builds formatted feedback string with base colors, RGB values, contrast, and confusion risks
    feedback = "Comparison: [" + base1 + "] vs. [" + base2 + "] || [" + 
        to_string(c1.r) + " " + to_string(c1.g) + " " + to_string(c1.b) + "] vs. [" + 
        to_string(c2.r) + " " + to_string(c2.g) + " " + to_string(c2.b) + "] \n"
             + "   - Contrast: " + contrast + "\n"
             + "   - CVD Risk: " + confusionWarning;
}
bool colorPair(string base1, string base2, string a, string b){ // Helper function to check 2 colors regarldess of their order
    return (base1 == a && base2 == b) || (base1 == b && base2 == a);
}
bool isGrayscale(string base) { // Helper function to check if a base color is Gray, White, or Black
    return (base == "Black" || base == "White" || base == "Gray");
}