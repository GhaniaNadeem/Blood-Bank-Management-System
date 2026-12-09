#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <iostream>
#include <exception>
#include <string>

using namespace std;

// Base exception class
class BloodBankException : public exception {
protected:
	string message;
public:
	BloodBankException(string msg) : message(msg) {}
	virtual const char* what() const noexcept {
		return message.c_str();
	}
	virtual ~BloodBankException() {}
};

// Input validation exceptions
class InvalidInputException : public BloodBankException {
public:
	InvalidInputException(string field) 
		: BloodBankException("ERROR: Invalid " + field + " input.") {}
};

class InvalidAgeException : public BloodBankException {
public:
	InvalidAgeException() 
		: BloodBankException("ERROR: Age must be between 18 and 100.") {}
};

class InvalidWeightException : public BloodBankException {
public:
	InvalidWeightException() 
		: BloodBankException("ERROR: Weight must be greater than 0 kg.") {}
};

class InvalidBloodGroupException : public BloodBankException {
public:
	InvalidBloodGroupException(string bg) 
		: BloodBankException("ERROR: Invalid blood group '" + bg + "'. Valid groups: A+, A-, B+, B-, AB+, AB-, O+, O-.") {}
};

// Search exceptions
class DonorNotFoundException : public BloodBankException {
public:
	DonorNotFoundException(int id) 
		: BloodBankException("ERROR: Donor with ID " + to_string(id) + " not found.") {}
};

class PatientNotFoundException : public BloodBankException {
public:
	PatientNotFoundException(int id) 
		: BloodBankException("ERROR: Patient with ID " + to_string(id) + " not found.") {}
};

class EmptyCollectionException : public BloodBankException {
public:
	EmptyCollectionException(string type) 
		: BloodBankException("ERROR: No " + type + " records found.") {}
};

// File handling exceptions
class FileException : public BloodBankException {
public:
	FileException(string filename, string operation) 
		: BloodBankException("ERROR: Failed to " + operation + " file: " + filename) {}
};

class FileNotFound : public BloodBankException {
public:
	FileNotFound(string filename) 
		: BloodBankException("ERROR: File not found: " + filename) {}
};

class FileWriteException : public BloodBankException {
public:
	FileWriteException(string filename) 
		: BloodBankException("ERROR: Failed to write to file: " + filename) {}
};

// Blood compatibility exceptions
class IncompatibleBloodException : public BloodBankException {
public:
	IncompatibleBloodException(string donorBG, string patientBG) 
		: BloodBankException("ERROR: Blood group " + donorBG + " is incompatible with patient blood group " + patientBG) {}
};

class InsufficientBloodStockException : public BloodBankException {
public:
	InsufficientBloodStockException(string bg) 
		: BloodBankException("ERROR: Insufficient stock of blood group " + bg) {}
};

#endif
