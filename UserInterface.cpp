#include "UserInterface.h"
#include "HexUtils.h"
#include <iostream>
#include <limits>

using namespace std;

int ConsoleUI::showMenu() {
    int choice;
    cout << "\n1. Load Program\n2. Overwrite Value\n3. Run\n4. Exit\nChoice: ";
    cin >> choice;
    return choice;
}

string ConsoleUI::askFileName() {
    string name;
    cout << "Enter file name: ";
    cin >> name;
    return name;
}

int ConsoleUI::askAddress() {
    string hexStr;
    cout << "Enter address in Hex (e.g., 00): ";
    cin >> hexStr;
    return HexUtils::hexToByte(hexStr);
}

int ConsoleUI::askValue() {
    string hexStr;
    cout << "Enter value in Hex: ";
    cin >> hexStr;
    return HexUtils::hexToByte(hexStr);
}

int ConsoleUI::askRunMode() {
    int mode;
    cout << "1. Run all at once\n2. Step-by-step\nChoice: ";
    cin >> mode;
    return mode;
}

bool ConsoleUI::askExitOrLoad() {
    int choice;
    cout << "1. Load another file\n2. Exit\nChoice: ";
    cin >> choice;
    return (choice == 1);
}

void ConsoleUI::waitForEnter() {
    cout << "Press Enter...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void ConsoleUI::showMessage(const string& text) {
    cout << "-> " << text << "\n";
}

void ConsoleUI::displayState(const Memory& mem, const CPU& cpu, const Screen& scr) {
    cout << "\n--- CPU ---\n";
    cout << "PC: " << HexUtils::byteToHex(cpu.getPC()) << " | ";
    cout << "IR: " << cpu.getIR().toString() << "\n";

    for (int i = 0; i < 16; i++) {
        cout << "R" << HexUtils::IntToHexChar(i) << ":" << HexUtils::byteToHex(cpu.getRegister(i)) << " ";
        if ((i + 1) % 4 == 0) cout << "\n";
    }

    cout << "\n--- Memory ---\n";
    for (int i = 0; i < 256; i++) {
        cout << HexUtils::byteToHex(mem.readCell(i)) << " ";
        if ((i + 1) % 16 == 0) cout << "\n";
    }

    cout << "\n--- Screen ---\n";
    cout << scr.getOutput() << "\n";
}