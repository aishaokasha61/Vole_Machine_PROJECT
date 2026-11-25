================================================================
Vole Machine Simulator - GUI Implementation (Part 3)
Course: CS213 - Computer Science
Professor: Dr. Mohamed El-Ramly
Faculty of Computer and Artificial Intelligence (FCAI)
================================================================

TEAM MEMBERS:
-------------
1. Name: [Jana Osama Farid]          ID: [20250151]
2. Name: [Rodaina Ahmed Ali Galal]   ID: [20250239]
3. Name: [Aisha Ismail Okasha]       ID: [20250339]
4. Name: [Rodaina Mahmoud Amin]      ID: [20251156]

Section: [S7/S8]

================================================================
YOUTUBE VIDEO LINK: https://drive.google.com/drive/folders/1g7HOcrvLaZCFwont-_KtHrXKr6XjsqUZ?usp=sharing
================================================================
[INSERT YOUR UNLISTED/PUBLIC YOUTUBE LINK HERE]
(Note: The video includes the FCAI logo, team names, and a live demo)

================================================================
HOW TO COMPILE AND RUN:
================================================================
This project is built using C++ and Qt6, managed via CMake.

Prerequisites:
- CMake (version 3.10 or higher)
- Qt6 (or Qt5) libraries installed on your system
- A C++ compiler (GCC/G++)

Steps to Run:
1. Open the project folder in CLion or Qt Creator.
2. The IDE will automatically detect the CMakeLists.txt file.
3. Click "Build" (or press Ctrl+F9) to compile the project.
4. Click "Run" (or press Shift+F10) to launch the Vole Machine Simulator GUI.

================================================================
HOW TO USE THE GUI:
================================================================
1. Load Program: 
   - Click "Load Program" and select a .txt file containing Vole machine instructions (4-digit hex codes).
   - Enter a start address (must be an even number between 0 and 254, e.g., 0).
   
2. Step: 
   - Executes exactly one instruction. The Memory Matrix and Registers will update to show the Program Counter (PC) movement.

3. Run All: 
   - Executes the program continuously until it hits the HALT instruction (C000). 
   - The Screen Output box will display any characters printed to memory address FF.

4. Edit Memory:
   - Enter a Hex Address (e.g., 0A) and a Hex Value (e.g., FF) in the bottom inputs.
   - Click "Edit Mem" to manually change a memory cell or register value.

================================================================
FEATURES IMPLEMENTED:
================================================================
- Part 1: Complete PlantUML Class Diagram and Design.
- Part 2: Console-based simulation with file parsing, memory mapping, and step-by-step execution.
- Part 3 (Bonus): Fully functional Qt GUI with Memory Matrix, Register Table, Screen Output, and interactive controls.
- Strict adherence to Vole Machine rules (even address loading, 0xFF memory-mapped I/O, opcode validation).
================================================================
