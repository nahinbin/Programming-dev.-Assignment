#ifndef TABLEBUILDER_H
#define TABLEBUILDER_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

struct Marksheet {
    std::string name;
    std::vector<std::string> columnNames;
    std::vector<std::string> columnTypes;
    std::vector<std::vector<std::string>> rows;
};

// Creates the output file
inline bool createFile(const std::string& filename,
                       std::ofstream& outputFile) {
    if (outputFile.is_open()) {
        return false;
    }

    outputFile.open(filename.c_str());

    return outputFile.is_open();
}

// Returns the markbook path
inline std::string markbooks(const std::string& inputPath) {
    return inputPath;
}

// Creates a new marksheet
inline bool createMarksheet(
    Marksheet& sheet,
    const std::string& name,
    const std::vector<std::string>& names,
    const std::vector<std::string>& types) {

    if (sheet.name != "" || name == "") {
        return false;
    }

    if (names.size() == 0 || names.size() > 10) {
        return false;
    }

    if (names.size() != types.size()) {
        return false;
    }

    // Check column names and data types
    for (std::size_t i = 0; i < types.size(); i++) {
        if (names[i] == "") {
            return false;
        }

        if (types[i] != "str" && types[i] != "int") {
            return false;
        }

        for (std::size_t j = 0; j < i; j++) {
            if (names[i] == names[j]) {
                return false;
            }
        }
    }

    sheet.name = name;
    sheet.columnNames = names;
    sheet.columnTypes = types;
    sheet.rows.clear();

    return true;
}

// Returns the marksheet name
inline std::string marksheets(const Marksheet& sheet) {
    return sheet.name;
}

#endif