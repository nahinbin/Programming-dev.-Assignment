#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "TableBuilder.h"
#include <sstream>

// Removes spaces from the beginning and end
inline std::string trim(std::string text) {
    std::size_t start = text.find_first_not_of(" \t\n\r");

    if (start == std::string::npos) {
        return "";
    }

    std::size_t end = text.find_last_not_of(" \t\n\r");

    return text.substr(start, end - start + 1);
}

// Checks whether a value is an integer
inline bool isInteger(std::string value) {
    if (value.empty()) {
        return false;
    }

    std::size_t i = 0;

    if (value[0] == '-' || value[0] == '+') {
        i++;
    }

    if (i == value.size()) {
        return false;
    }

    for (; i < value.size(); i++) {
        if (value[i] < '0' || value[i] > '9') {
            return false;
        }
    }

    return true;
}

// Inserts a student into the marksheet
inline bool insertStudent(Marksheet& sheet,
                          int location,
                          std::string data) {

    std::vector<std::string> student;
    std::stringstream input(data);
    std::string value;

    while (std::getline(input, value, ',')) {
        value = trim(value);

        std::size_t i = student.size();

        if (i >= sheet.columnTypes.size()) {
            return false;
        }

        if (sheet.columnTypes[i] == "str") {
            if (value.size() < 2 ||
                value.front() != '"' ||
                value.back() != '"') {
                return false;
            }

            value = value.substr(1, value.size() - 2);
        }
        else if (!isInteger(value)) {
            return false;
        }

        student.push_back(value);
    }

    if (student.size() != sheet.columnNames.size()) {
        return false;
    }

    if (location < 1 ||
        location > static_cast<int>(sheet.rows.size()) + 1) {
        return false;
    }

    sheet.rows.insert(sheet.rows.begin() + location - 1,
                      student);

    return true;
}

// Displays the marksheet on screen and in the file
inline void printMarksheet(const Marksheet& sheet,
                           std::ofstream& outputFile) {

    // Print column letters on screen
    std::cout << "-";

    for (std::size_t i = 0; i < sheet.columnNames.size(); i++) {
        std::cout << "," << char('A' + i);
    }

    std::cout << "\n";

    // Print column names
    std::cout << "0";

    for (std::size_t i = 0; i < sheet.columnNames.size(); i++) {
        std::cout << "," << sheet.columnNames[i];

        if (i > 0) {
            outputFile << ",";
        }

        outputFile << sheet.columnNames[i];
    }

    std::cout << "\n";
    outputFile << "\n";

    // Print student records
    for (std::size_t i = 0; i < sheet.rows.size(); i++) {
        std::cout << i + 1;

        for (std::size_t j = 0; j < sheet.rows[i].size(); j++) {
            std::cout << "," << sheet.rows[i][j];

            if (j > 0) {
                outputFile << ",";
            }

            outputFile << sheet.rows[i][j];
        }

        std::cout << "\n";
        outputFile << "\n";
    }
}

#endif