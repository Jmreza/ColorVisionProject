**Version 1.0**

# Simple CVD (Color Vision Deficiency) Diagnosis

## Through this program when the user inputs their the colors they struggle viewing, the severity, and colors they struggle viewing the most in order to give the user a diganosis of their CVD.

**Version 2.0**

# RGB Color Palette Analyzer 

## The pervious version had errors with improperely formatted inputs, and would get stuck in loops. This version fixes all those logical errors and focuses on RGB values instead of CVD diagnosis.
## Through this new program you can gain a simple understanding of the RGB value formats, differentiate between color palletes using RGB values, and store the users results.
## Given a file thats formatted correctly, it can be extract the RGB values and add the results into a compiled list of all your results since the program started.
## When the program is done it displays your results. In addition, it writes all the compiled results into a file called 'color_analysis_report'.

**Version 3.0**

# CDV Color Analysis 

## I added a new feature of reading hexadecimal color codes as single codes, in files, and using them in color comparisons to receieve feedback of potential CVD risks.  
## The addition of hexadecimal was so that the user could use all features of the program in tandem with RGB color codes. 
## Color comparisons are meant to help the user identify any potentially harmful color combinations they might not know they're experiencing.
## With this, the overall program has been made easier to read as well as the displayed results. The results function can display all results and feedback in a list format in order to easily understand the information.

Replace with a description of *what* your program does (not *how* it works)


## Joshua Reza

Replace with your name

## 1: Josh
## 2: Y
## 3. n
## 3: compare
## 4: RGB
## 5: 223
## 6: 102
## 7: 019
## 8: 012
## 9: 217
## 10: 148
## 11: hex
## 12: #74dfe0
## 13: RGB
## 14: 231
## 15: 012
## 16: 159
## 17: results
## 18: file
## 19: RGB
## 20: colors.txt
## 21: quit

To run the program, give the following commands:

```
g++ --std=c++11 *.cpp -o cvp
./cvp
```

Here is an example of the program running:

```
Please enter your name: Josh
========================================
Hello Josh! Let's analyze some color combinations using RGB and hexadecimal values!
Do you understand the format of an RGB(R/G/B) value(Y/N)?
y
========================================
Great! Let's move on.
========================================
Do you understand the format of a Hexadecimal color value(Y/N)?
n 
========================================
Hexadecimal is a base 16 number system 0-f which represent 0-15 in base 10.A hexadecimal color value consists of a hash '#' followed by 6 hexadecimal digits '#XXXXXX'.
Hex color values are broken up into three parts, Red, Green, and Blue in order to create a color code(#RRGGBB).
FF would be the equivalent to 255 like in RGB and so, '#FFFFFF' would be equal to '255 255 255' in RGB.
========================================
To proceed, choose what you would like to do next by typing 'compare', 'HEX', 'RGB', 'results', 'file', or 'quit'.
compare
========================================
Are you comparing 'RGB' or 'HEX'?
RGB
========================================
Enter first Red value (0-255): 
223
Enter first Green value (0-255): 
102
Enter first Blue value (0-255): 
019
========================================
Enter second Red value (0-255): 
012 
Enter second Green value (0-255): 
217
Enter second Blue value (0-255): 
148
========================================
Here are your results: Comparison: [Red] vs. [Green] || [223 102 19] vs. [12 217 148] 
   - Contrast: Low Contrast WARNING (Similar brightness, hard to tell apart if hues blend)
   - CVD Risk: HIGH RISK (Protanopia/Deuteranopia) — Red, Green, and Orange often blend into muddy yellow/brown.
========================================
To proceed, choose what you would like to do next by typing 'compare', 'HEX', 'RGB', 'results', 'file', or 'quit'.
hex      
========================================
Enter a hexadecimal value: 
#74dfe0
========================================
Here are your results: Cyan (116 223 224)
========================================
To proceed, choose what you would like to do next by typing 'compare', 'HEX', 'RGB', 'results', 'file', or 'quit'.
RGB
========================================
Enter Red value (0-255): 
231
Enter Green value (0-255): 
012
Enter Blue value (0-255): 
159
========================================
Here are your results: Red (231 12 159)
========================================
To proceed, choose what you would like to do next by typing 'compare', 'HEX', 'RGB', 'results', 'file', or 'quit'.
results
========================================
Here are your current results! 
========================================
1. Cyan (116 223 224)
2. Red (231 12 159)
========================================
1. Comparison: [Red] vs. [Green] || [223 102 19] vs. [12 217 148] 
   - Contrast: Low Contrast WARNING (Similar brightness, hard to tell apart if hues blend)
   - CVD Risk: HIGH RISK (Protanopia/Deuteranopia) — Red, Green, and Orange often blend into muddy yellow/brown.
========================================
To proceed, choose what you would like to do next by typing 'compare', 'HEX', 'RGB', 'results', 'file', or 'quit'.
file
========================================
This segment reads into files that contain either RGB or HEX color values.
Each color value must be by itself, and on a new line.
Which color code does your file contain? -- 'RGB' -- or -- 'HEX' --
RGB
========================================
Enter the file name: 
colors.txt
Successfully processed '20' color combination(s) from the file!
========================================
To proceed, choose what you would like to do next by typing 'compare', 'HEX', 'RGB', 'results', 'file', or 'quit'.
qiut 
========================================
Unexpected output. Please enter a correct input.
========================================
To proceed, choose what you would like to do next by typing 'compare', 'HEX', 'RGB', 'results', 'file', or 'quit'.
quit
========================================
You have quit the program, thank you for your time!
Your final results successfully saved to 'color_analysis_report.txt'!
Here are your final results! 
========================================
1. Cyan (116 223 224)
2. Red (231 12 159)
3. Red (255 0 0)
4. Green (0 255 0)
5. Blue (0 0 255)
6. White (255 255 255)
7. Black (0 0 0)
8. Yellow (255 255 0)
9. Cyan (0 255 255)
10. Magenta (255 0 255)
11. Red (255 165 0)
12. Magenta (128 0 128)
13. Pastel Pink (255 192 203)
14. Grey (128 128 128)
15. Red (165 42 42)
16. Blue (0 0 128)
17. Cyan (0 128 128)
18. Yellow (128 128 0)
19. Red (128 0 0)
20. Blue (75 0 130)
21. Red (255 127 80)
22. Cyan (64 224 208)
========================================
1. Comparison: [Red] vs. [Green] || [223 102 19] vs. [12 217 148] 
   - Contrast: Low Contrast WARNING (Similar brightness, hard to tell apart if hues blend)
   - CVD Risk: HIGH RISK (Protanopia/Deuteranopia) — Red, Green, and Orange often blend into muddy yellow/brown.
========================================

```