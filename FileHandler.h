#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <fstream>
#include <sstream>
#include <vector>
#include <iostream>
#include <cstdlib>
#include "Exceptions.h"

using namespace std;

// Utility to get the base path for file storage
inline string getReportsPath() {
	string path = string(getenv("USERPROFILE")) + "\\Downloads\\BloodBankReports\\";
	return path;
}

// Utility to create directories using system command
inline void createDirectories() {
	try {
		string basePath = getReportsPath();
		
		system(("mkdir \"" + basePath + "Donors\" 2>nul").c_str());
		system(("mkdir \"" + basePath + "Patients\" 2>nul").c_str());
		system(("mkdir \"" + basePath + "Photos\" 2>nul").c_str());
		system(("mkdir \"" + basePath + "Logs\" 2>nul").c_str());
		system(("mkdir \"" + basePath + "Reports\" 2>nul").c_str());
	} catch (...) {
		throw FileException(getReportsPath(), "create directories for");
	}
}

// Template class for file handling
template<typename T>
class FileHandler {
private:
	string fileName;
	string folderPath;
	string basePath;

public:
	FileHandler(string name, string folder = "Reports") {
		fileName = name;
		basePath = getReportsPath();
		
		if (folder == "Donors") folderPath = basePath + "Donors\\";
		else if (folder == "Patients") folderPath = basePath + "Patients\\";
		else if (folder == "Photos") folderPath = basePath + "Photos\\";
		else if (folder == "Logs") folderPath = basePath + "Logs\\";
		else folderPath = basePath + "Reports\\";
		
		createDirectories();
	}

	// Generic write content to file
	void writeContent(const string& content, const string& format = "txt") {
		string fullPath = folderPath + fileName + "." + format;
		ofstream file(fullPath);
		
		if (!file.is_open()) {
			throw FileWriteException(fullPath);
		}
		
		file << content;
		file.close();
	}

	// Append line to file
	void appendLine(const string& line, const string& format = "txt") {
		string fullPath = folderPath + fileName + "." + format;
		ofstream file(fullPath, ios::app);
		
		if (!file.is_open()) {
			throw FileWriteException(fullPath);
		}
		
		file << line << "\n";
		file.close();
	}

	// Read entire file content
	string readContent(const string& format = "txt") {
		string fullPath = folderPath + fileName + "." + format;
		ifstream file(fullPath);
		
		if (!file.is_open()) {
			throw FileNotFound(fullPath);
		}
		
		stringstream buffer;
		buffer << file.rdbuf();
		file.close();
		
		return buffer.str();
	}

	string getFullPath(const string& format = "txt") {
		return folderPath + fileName + "." + format;
	}
};

// Function template for saving data to file with custom formatting
template<typename T>
void saveDataToFile(const string& content, const string& filename, const string& folder = "Reports") {
	try {
		FileHandler<T> handler(filename, folder);
		handler.writeContent(content);
	} catch (const FileException& e) {
		cerr << e.what() << endl;
	}
}

#endif
