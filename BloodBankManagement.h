#ifndef BLOODBANKMANAGEMENT_H
#define BLOODBANKMANAGEMENT_H

#include "Donor.h"
#include "Patient.h"
#include "Staff.h"
#include "BloodComponent.h"
#include "TestedBlood.h"
#include "DonationRecord.h"
#include "HospitalRequest.h"
#include "Exceptions.h"
#include "FileHandler.h"
#include <vector>
#include <fstream>
#include <sstream>

class BloodBankManagement {
private:
    vector<Donor> donors;
    vector<Patient> patients;
    vector<Staff> staffList;
    vector<BloodComponent> inventory;
    vector<TestedBlood> testRecords;
    vector<DonationRecord> donationRecords;
    vector<HospitalRequest> hospitalRequests;

    int nextDonorID;
    int nextPatientID;
    int nextStaffID;
    int nextTestID;
    int nextRecordID;
    int nextRequestID;

    // File handling methods
    void saveDonorReport(const Donor& donor);
    void savePatientReport(const Patient& patient);
    void logPhotoRegistration(int donorID, string filename);
    void generateAllDonorsReport();
    void generateAllPatientsReport();
    void generateInventoryReport();
    string generateDonorDetailReport(int donorID);

    // Input validation methods
    void validateAge(int age);
    void validateWeight(float weight);
    void validateBloodGroup(string bg);
    void validateName(string name);

public:
    BloodBankManagement();

    // Donor operations
    void registerDonor();
    void verifyDonorFace();
    void displayAllDonors();
    void searchDonorByBloodGroup();

    // Patient operations
    void registerPatient();
    void displayAllPatients();

    // Staff operations
    void addStaff();
    void displayAllStaff();

    // Blood inventory operations
    void addBloodStock();
    void displayInventory();
    void checkCompatibility();

    // Blood testing
    void recordBloodTest();
    void displayTestRecords();

    // Donation records
    void recordDonation();
    void displayDonationHistory();

    // Hospital requests
    void addHospitalRequest();
    void processHospitalRequests();
    void displayAllRequests();

    // Reports
    void generateReports();

    // Menu
    void mainMenu();
    void donorMenu();
    void patientMenu();
    void inventoryMenu();
    void requestMenu();
};

#endif
