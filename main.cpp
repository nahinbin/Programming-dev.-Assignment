// *********************************************************
// Program: main.cpp
// Course: CCP6114 Programming Fundamentals
// Lecture Class: TC1L
// Tutorial Class: TT3L
// Trimester: 2630
// Member_1: 262UC2647L | Vienessh A/L Moorthy | VIENESSH.MOORTHY@student.mmu.edu.my  | 0182561387
// Member_2: 263UC245H1 | NAHIN BIN MONIR | MONIR.NAHIN1@STUDENT.MMU.EDU.MY | 0182865985
// Member_3: 253UC256R5 | MUHAMMAD ZHAHIN IELYAS | muhammad.zhahin.ielyas@student.mmu.edu.my | 0177159242
// Member_4: 262UC251KD | Sasmithamalar A/P Gunalan  | sasmithamalar.gunalan1@student.mmu.edu.my | 01110280907
// *********************************************************
// Task Distribution
// Member_1: Designed the marksheet data structure using structs
//           and vectors. Implemented CREATE MARKSHEET,
//           MARKSHEETS and column data type validation.
//
// Member_2: Implemented command interpretation, input file
//           reading, INSERT INTO and student record validation.
//
// Member_3: Implemented CREATE FILE, MARKBOOKS, PRINT and
//           CSV-formatted output for both screen and file.
//
// Member_4: Prepared the input file, integrated program files,
//           tested functionality, verified outputs and
//           prepared screenshots and documentation.
// *********************************************************

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "TableBuilder.h"
#include "Interpreter.h"

using namespace std;

int main() {

    string filename = "fileInput.ms";
    ifstream inputFile(filename.c_str());
    ofstream outputFile;

    Marksheet sheet;
    string command;

    // Check whether the input file exists
    if (!inputFile.is_open()) {
        cout << "Unable to open input file.\n";
        return 1;
    }

    // Read commands until a semicolon
    while (getline(inputFile, command, ';')) {

        command = trim(command);

        if (command.empty()) {
            continue;
        }

        stringstream ss(command);
        string first, second;

        ss >> first >> second;

        // CREATE FILE
        if (first == "CREATE" && second == "FILE") {

            string outputName;
            ss >> outputName;

            if (!createFile(outputName, outputFile)) {
                cout << "Unable to create output file.\n";
                return 1;
            }
        }

        // Display the executed command
        cout << "> " << command << ";\n";

        if (outputFile.is_open()) {
            outputFile << "> " << command << ";\n";
        }

        if (first == "CREATE" && second == "FILE") {
            continue;
        }

        // MARKBOOKS
        else if (first == "MARKBOOKS") {

            cout << markbooks(filename) << "\n";
            outputFile << markbooks(filename) << "\n";
        }

        // CREATE MARKSHEET
        else if (first == "CREATE" &&
                 second == "MARKSHEET") {

            string name;
            ss >> name;

            name = name.substr(0, name.find('('));

            vector<string> names;
            vector<string> types;

            size_t start = command.find('{');
            size_t end = command.find('}');

            if (start == string::npos ||
                end == string::npos || end <= start) {
                cout << "Invalid marksheet format.\n";
                continue;
            }

            string columns = command.substr(
                start + 1, end - start - 1
            );

            stringstream columnData(columns);
            string column;

            while (getline(columnData, column, ',')) {

                column = trim(column);

                if (column.empty()) {
                    continue;
                }

                size_t colon = column.find(':');

                if (colon == string::npos) {
                    continue;
                }

                string columnName =
                    trim(column.substr(0, colon));

                string columnType =
                    trim(column.substr(colon + 1));

                if (columnName.size() < 2 ||
                    columnType.size() < 2) {
                    continue;
                }

                // Remove quotation marks
                columnName = columnName.substr(
                    1, columnName.size() - 2
                );

                columnType = columnType.substr(
                    1, columnType.size() - 2
                );

                names.push_back(columnName);
                types.push_back(columnType);
            }

            if (!createMarksheet(sheet, name, names, types)) {
                cout << "Unable to create marksheet.\n";
            }
        }

        // MARKSHEETS
        else if (first == "MARKSHEETS") {

            cout << marksheets(sheet) << "\n";
            outputFile << marksheets(sheet) << "\n";
        }

        // INSERT INTO
        else if (first == "INSERT" && second == "INTO") {

            string name, loc, word;
            int location;

            if (!(ss >> name >> loc >> location >> word) ||
                name != sheet.name || loc != "LOC" ||
                word != "SET") {

                cout << "Invalid insert command.\n";
                continue;
            }

            size_t start = command.find('[');
            size_t end = command.find(']');

            if (start == string::npos ||
                end == string::npos || end <= start) {
                cout << "Invalid student data.\n";
                continue;
            }

            string data = command.substr(
                start + 1, end - start - 1
            );

            if (!insertStudent(sheet, location, data)) {
                cout << "Unable to insert student.\n";
            }
        }

        // PRINT
        else if (first == "PRINT") {

            if (second == sheet.name && !sheet.name.empty()) {
                printMarksheet(sheet, outputFile);
            }
            else {
                cout << "Marksheet not found.\n";
            }
        }

        else {
            cout << "Invalid command.\n";
        }
    }

    inputFile.close();
    outputFile.close();

    return 0;
}