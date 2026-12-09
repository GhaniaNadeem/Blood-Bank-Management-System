#include "BloodBankManagement.h"
#include <limits>
#include <algorithm>

BloodBankManagement::BloodBankManagement()
    : nextDonorID(1), nextPatientID(1), nextStaffID(1),
      nextTestID(1), nextRecordID(1), nextRequestID(1) {
    // Create report directories on startup
    try {
        createDirectories();
    } catch (const FileException& e) {
        cerr << e.what() << endl;
    }

    // Add some sample data
    donors.push_back(Donor(nextDonorID++, "Ali Hassan", 25, "Male", "03001234567", "A+", 70.0));
    donors.push_back(Donor(nextDonorID++, "Sara Khan", 30, "Female", "03009876543", "O-", 55.0));
    donors.push_back(Donor(nextDonorID++, "Usman Malik", 22, "Male", "03111112222", "B+", 80.0));

    patients.push_back(Patient(nextPatientID++, "Fatima Noor", 45, "Female", "03211234567", "A+", "Anemia", "High", "City Hospital"));
    patients.push_back(Patient(nextPatientID++, "Ahmed Raza", 60, "Male", "03331234567", "O-", "Surgery", "Medium", "General Hospital"));

    inventory.push_back(BloodComponent("A+", "Whole Blood", 10, "2025-12-31", "2-6C"));
    inventory.push_back(BloodComponent("O-", "Whole Blood", 5, "2025-11-30", "2-6C"));
    inventory.push_back(BloodComponent("B+", "Plasma", 8, "2025-10-31", "2-6C"));
    inventory.push_back(BloodComponent("AB+", "Platelets", 3, "2025-09-30", "2-6C"));

    staffList.push_back(Staff(nextStaffID++, "Dr. Kamran", 40, "Male", "03001111111", "Lab Technician", "Morning", 50000));
    staffList.push_back(Staff(nextStaffID++, "Nadia Iqbal", 35, "Female", "03002222222", "Manager", "Evening", 70000));
}

// ============ INPUT VALIDATION METHODS ============

void BloodBankManagement::validateAge(int age) {
    if (age < 18 || age > 100) {
        throw InvalidAgeException();
    }
}

void BloodBankManagement::validateWeight(float weight) {
    if (weight <= 0) {
        throw InvalidWeightException();
    }
}

void BloodBankManagement::validateBloodGroup(string bg) {
    vector<string> validGroups = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
    if (find(validGroups.begin(), validGroups.end(), bg) == validGroups.end()) {
        throw InvalidBloodGroupException(bg);
    }
}

void BloodBankManagement::validateName(string name) {
    if (name.empty()) {
        throw InvalidInputException("name");
    }
}

// ============ FILE HANDLING METHODS ============

void BloodBankManagement::saveDonorReport(const Donor& donor) {
    try {
        stringstream ss;
        ss << "\n========== DONOR REGISTRATION REPORT ==========\n";
        ss << "Registration Date: " << __DATE__ << "\n";
        ss << "Donor ID         : " << donor.getDonorID() << "\n";
        ss << "Name             : " << donor.getName() << "\n";
        ss << "Age              : " << donor.getAge() << "\n";
        ss << "Gender           : " << donor.getGender() << "\n";
        ss << "Contact          : " << donor.getContact() << "\n";
        ss << "Blood Group      : " << donor.getBloodGroup() << "\n";
        ss << "Weight           : " << donor.getWeight() << " kg\n";
        ss << "Eligible         : " << (donor.getEligibility() ? "YES" : "NO") << "\n";
        ss << "Verified         : " << (donor.getVerified() ? "YES" : "NO") << "\n";
        ss << "Total Donations  : " << donor.getDonationCount() << "\n";
        ss << "Photo File       : donor_" << donor.getDonorID() << ".jpg\n";
        ss << "==============================================\n";

        FileHandler<Donor> handler("donor_" + to_string(donor.getDonorID()) + "_report", "Donors");
        handler.writeContent(ss.str());

        logPhotoRegistration(donor.getDonorID(), "donor_" + to_string(donor.getDonorID()) + ".jpg");
    } catch (const FileException& e) {
        cerr << e.what() << endl;
    }
}

void BloodBankManagement::savePatientReport(const Patient& patient) {
    try {
        stringstream ss;
        ss << "\n========== PATIENT REGISTRATION REPORT ==========\n";
        ss << "Registration Date: " << __DATE__ << "\n";
        ss << "Patient ID       : " << patient.getPatientID() << "\n";
        ss << "Name             : " << patient.getName() << "\n";
        ss << "Age              : " << patient.getAge() << "\n";
        ss << "Gender           : " << patient.getGender() << "\n";
        ss << "Contact          : " << patient.getContact() << "\n";
        ss << "Required Blood   : " << patient.getRequiredBloodGroup() << "\n";
        ss << "Disease          : " << patient.getDisease() << "\n";
        ss << "Urgency          : " << patient.getUrgencyLevel() << "\n";
        ss << "Hospital         : " << patient.getHospitalName() << "\n";
        ss << "==================================================\n";

        FileHandler<Patient> handler("patient_" + to_string(patient.getPatientID()) + "_report", "Patients");
        handler.writeContent(ss.str());
    } catch (const FileException& e) {
        cerr << e.what() << endl;
    }
}

void BloodBankManagement::logPhotoRegistration(int donorID, string filename) {
    try {
        stringstream ss;
        ss << "Donor ID: " << donorID << " | Photo: " << filename << " | Time: " << __TIME__ << "\n";

        FileHandler<int> handler("PhotoLog", "Logs");
        handler.appendLine(ss.str());
    } catch (const FileException& e) {
        cerr << e.what() << endl;
    }
}

void BloodBankManagement::generateAllDonorsReport() {
    try {
        stringstream ss;
        ss << "\n==================== ALL DONORS REPORT ====================\n";
        ss << "Generated on: " << __DATE__ << " " << __TIME__ << "\n";
        ss << "Total Donors: " << donors.size() << "\n";
        ss << "============================================================\n\n";

        for (const auto& d : donors) {
            ss << "[" << d.getDonorID() << "] " << d.getName() << "\n";
            ss << "  Blood Group: " << d.getBloodGroup() << "\n";
            ss << "  Donations: " << d.getDonationCount() << "\n";
            ss << "  Eligible: " << (d.getEligibility() ? "YES" : "NO") << "\n";
            ss << "  Verified: " << (d.getVerified() ? "YES" : "NO") << "\n";
            ss << "  Weight: " << d.getWeight() << " kg\n";
            ss << "  Photo: donor_" << d.getDonorID() << ".jpg\n";
            ss << "---\n";
        }

        FileHandler<Donor> handler("All_Donors_Report", "Reports");
        handler.writeContent(ss.str());

        cout << "\n✓ All Donors Report generated successfully!" << endl;
        cout << "  Location: " << handler.getFullPath() << endl;
    } catch (const FileException& e) {
        cerr << e.what() << endl;
    }
}

void BloodBankManagement::generateAllPatientsReport() {
    try {
        stringstream ss;
        ss << "\n==================== ALL PATIENTS REPORT ====================\n";
        ss << "Generated on: " << __DATE__ << " " << __TIME__ << "\n";
        ss << "Total Patients: " << patients.size() << "\n";
        ss << "=============================================================\n\n";

        for (const auto& p : patients) {
            ss << "[" << p.getPatientID() << "] " << p.getName() << "\n";
            ss << "  Required Blood: " << p.getRequiredBloodGroup() << "\n";
            ss << "  Disease: " << p.getDisease() << "\n";
            ss << "  Urgency: " << p.getUrgencyLevel() << "\n";
            ss << "  Hospital: " << p.getHospitalName() << "\n";
            ss << "---\n";
        }

        FileHandler<Patient> handler("All_Patients_Report", "Reports");
        handler.writeContent(ss.str());

        cout << "\n✓ All Patients Report generated successfully!" << endl;
        cout << "  Location: " << handler.getFullPath() << endl;
    } catch (const FileException& e) {
        cerr << e.what() << endl;
    }
}

void BloodBankManagement::generateInventoryReport() {
    try {
        stringstream ss;
        ss << "\n==================== BLOOD INVENTORY REPORT ====================\n";
        ss << "Generated on: " << __DATE__ << " " << __TIME__ << "\n";
        ss << "===================================================================\n\n";

        for (const auto& b : inventory) {
            ss << "Blood Type: " << b.getBloodType() << "\n";
            ss << "  Component: " << b.getComponent() << "\n";
            ss << "  Quantity: " << b.getQuantity() << " units\n";
            ss << "  Expiry: " << b.getExpiryDate() << "\n";
            ss << "---\n";
        }

        FileHandler<BloodComponent> handler("Blood_Inventory_Report", "Reports");
        handler.writeContent(ss.str());

        cout << "\n✓ Inventory Report generated successfully!" << endl;
        cout << "  Location: " << handler.getFullPath() << endl;
    } catch (const FileException& e) {
        cerr << e.what() << endl;
    }
}

string BloodBankManagement::generateDonorDetailReport(int donorID) {
    try {
        for (const auto& d : donors) {
            if (d.getDonorID() == donorID) {
                stringstream ss;
                ss << "\n==================== DONOR DETAIL REPORT ====================\n";
                ss << "Generated on: " << __DATE__ << " " << __TIME__ << "\n";
                ss << "==============================================================\n\n";
                ss << "Donor ID         : " << d.getDonorID() << "\n";
                ss << "Name             : " << d.getName() << "\n";
                ss << "Age              : " << d.getAge() << "\n";
                ss << "Gender           : " << d.getGender() << "\n";
                ss << "Contact          : " << d.getContact() << "\n";
                ss << "Blood Group      : " << d.getBloodGroup() << "\n";
                ss << "Weight           : " << d.getWeight() << " kg\n";
                ss << "Eligible         : " << (d.getEligibility() ? "YES" : "NO") << "\n";
                ss << "Verified         : " << (d.getVerified() ? "YES" : "NO") << "\n";
                ss << "Total Donations  : " << d.getDonationCount() << "\n";
                ss << "Associated Photo : donor_" << d.getDonorID() << ".jpg\n";
                ss << "==============================================================\n";

                FileHandler<Donor> handler("Donor_Detail_" + to_string(donorID), "Reports");
                handler.writeContent(ss.str());

                return ss.str();
            }
        }
        throw DonorNotFoundException(donorID);
    } catch (const FileException& e) {
        cerr << e.what() << endl;
        return "";
    }
}

// ==================== DONOR OPERATIONS ====================

void BloodBankManagement::registerDonor() {
    string name, gender, contact, bloodGroup;
    int age;
    float weight;

    cout << "\n=== Register New Donor ===" << endl;
    cout << "\nStep 1: Enter donor details..." << endl;

    cin.ignore();
    cout << "Name: "; getline(cin, name);

    try {
        validateName(name);
    } catch (const InvalidInputException& e) {
        cout << e.what() << endl;
        return;
    }

    cout << "Age: "; cin >> age;

    try {
        validateAge(age);
    } catch (const InvalidAgeException& e) {
        cout << e.what() << endl;
        return;
    }

    cin.ignore();
    cout << "Gender (Male/Female): "; getline(cin, gender);
    cout << "Contact: "; getline(cin, contact);
    cout << "Blood Group (A+/A-/B+/B-/AB+/AB-/O+/O-): "; getline(cin, bloodGroup);

    try {
        validateBloodGroup(bloodGroup);
    } catch (const InvalidBloodGroupException& e) {
        cout << e.what() << endl;
        return;
    }

    cout << "Weight (kg): "; cin >> weight;

    try {
        validateWeight(weight);
    } catch (const InvalidWeightException& e) {
        cout << e.what() << endl;
        return;
    }

    // Register donor first, get their ID
    int assignedID = nextDonorID;
    Donor d(nextDonorID++, name, age, gender, contact, bloodGroup, weight);
    donors.push_back(d);

    cout << "\nDonor details saved! Donor ID: " << assignedID << endl;

    if (!d.getEligibility())
        cout << "Note: Donor is NOT eligible to donate (age 18-65, weight >= 50kg)." << endl;

    cout << "\nStep 2: Taking donor photo..." << endl;
    cout << "The camera will open. Press SPACE to capture, Q to skip." << endl;
    cout << "Press Enter to open camera...";
    cin.ignore();
    cin.get();

    // Launch camera AFTER details are saved
    string exeBase = "C:\\Users\\Ghania Nadeem\\source\\repos\\DonorVerification\\x64\\Release\\DonorVerification.exe";
    string cmd = "start /wait \"\" \"" + exeBase + "\" 1 " + to_string(assignedID);
    system(cmd.c_str());

    // Check result
    ifstream resultFile("C:\\Users\\Ghania Nadeem\\source\\repos\\DonorVerification\\x64\\Release\\result.txt");
    string result = "";
    if (resultFile.is_open()) {
        getline(resultFile, result);
        resultFile.close();
    }

    cout << "\n==========================================" << endl;
    cout << "  DONOR REGISTERED SUCCESSFULLY!" << endl;
    cout << "  Donor ID : " << assignedID << endl;
    cout << "  Name     : " << name << endl;
    if (result == "REGISTERED") {
        cout << "  Photo    : Saved and linked to ID " << assignedID << endl;
    } else {
        cout << "  Photo    : NOT taken (can verify after taking photo)" << endl;
    }
    cout << "==========================================" << endl;

    // Auto-save donor report
    saveDonorReport(d);
}

void BloodBankManagement::verifyDonorFace() {
    cout << "\n=== DONOR FACE VERIFICATION ===" << endl;
    cout << "Enter Donor ID: ";
    int donorID;
    cin >> donorID;

    // Check donor exists
    bool donorFound = false;
    for (auto& d : donors) {
        if (d.getDonorID() == donorID) {
            donorFound = true;
            cout << "\nDonor found: " << d.getName()
                 << " | Blood Group: " << d.getBloodGroup() << endl;
            break;
        }
    }

    if (!donorFound) {
        try {
            throw DonorNotFoundException(donorID);
        } catch (const DonorNotFoundException& e) {
            cout << e.what() << endl;
        }
        return;
    }

    cout << "\nOpening camera for face verification..." << endl;

    string exeBase = "C:\\Users\\Ghania Nadeem\\source\\repos\\DonorVerification\\x64\\Release\\DonorVerification.exe";
    string cmd = "start /wait \"\" \"" + exeBase + "\" 2 " + to_string(donorID);
    system(cmd.c_str());

    // Read result
    ifstream resultFile("C:\\Users\\Ghania Nadeem\\source\\repos\\DonorVerification\\x64\\Release\\result.txt");
    string result = "";
    if (resultFile.is_open()) {
        getline(resultFile, result);
        resultFile.close();
    }

    if (result == "VERIFIED") {
        cout << "\n==========================================" << endl;
        cout << "   DONOR VERIFIED SUCCESSFULLY!" << endl;
        cout << "==========================================" << endl;

        for (auto& d : donors) {
            if (d.getDonorID() == donorID) {
                d.setVerified(true);
                d.displayInfo();
                break;
            }
        }

        cout << "\nPress 1 to go to Donor Menu, 0 for Main Menu: ";
        int subChoice; cin >> subChoice;
        if (subChoice == 1) donorMenu();

    } else if (result == "NO_PHOTO") {
        cout << "\nNo photo found for this donor!" << endl;
        cout << "Please re-register this donor through Donor Menu → Register Donor." << endl;
        cout << "\nPress Enter to return...";
        cin.ignore(); cin.get();
    } else {
        cout << "\n==========================================" << endl;
        cout << "   DONOR NOT DETECTED. ACCESS DENIED." << endl;
        cout << "==========================================" << endl;
        cout << "\nPress Enter to return to Main Menu...";
        cin.ignore(); cin.get();
    }
}

void BloodBankManagement::displayAllDonors() {
    try {
        if (donors.empty()) {
            throw EmptyCollectionException("donors");
        }
        cout << "\n=== All Donors ===" << endl;
        for (auto& d : donors)
            printDonorSummary(d);
    } catch (const EmptyCollectionException& e) {
        cout << e.what() << endl;
    }
}

void BloodBankManagement::searchDonorByBloodGroup() {
    string bg;
    cin.ignore();
    cout << "Enter Blood Group to search: "; getline(cin, bg);

    try {
        validateBloodGroup(bg);
    } catch (const InvalidBloodGroupException& e) {
        cout << e.what() << endl;
        return;
    }

    bool found = false;
    cout << "\n=== Donors with Blood Group: " << bg << " ===" << endl;
    for (auto& d : donors) {
        if (d.getBloodGroup() == bg) {
            d.displayInfo();
            found = true;
        }
    }
    if (!found) {
        try {
            throw EmptyCollectionException("donors with blood group " + bg);
        } catch (const EmptyCollectionException& e) {
            cout << e.what() << endl;
        }
    }
}

// ==================== PATIENT OPERATIONS ====================

void BloodBankManagement::registerPatient() {
    string name, gender, contact, bloodGroup, disease, urgency, hospital;
    int age;

    cout << "\n=== Register New Patient ===" << endl;
    cin.ignore();
    cout << "Name: "; getline(cin, name);

    try {
        validateName(name);
    } catch (const InvalidInputException& e) {
        cout << e.what() << endl;
        return;
    }

    cout << "Age: "; cin >> age;

    try {
        validateAge(age);
    } catch (const InvalidAgeException& e) {
        cout << e.what() << endl;
        return;
    }

    cin.ignore();
    cout << "Gender: "; getline(cin, gender);
    cout << "Contact: "; getline(cin, contact);
    cout << "Required Blood Group: "; getline(cin, bloodGroup);

    try {
        validateBloodGroup(bloodGroup);
    } catch (const InvalidBloodGroupException& e) {
        cout << e.what() << endl;
        return;
    }

    cout << "Disease: "; getline(cin, disease);
    cout << "Urgency (Low/Medium/High): "; getline(cin, urgency);
    cout << "Hospital Name: "; getline(cin, hospital);

    Patient p(nextPatientID++, name, age, gender, contact, bloodGroup, disease, urgency, hospital);
    patients.push_back(p);
    cout << "\nPatient registered! ID: " << (nextPatientID - 1) << endl;

    // Auto-save patient report
    savePatientReport(p);
}

void BloodBankManagement::displayAllPatients() {
    try {
        if (patients.empty()) {
            throw EmptyCollectionException("patients");
        }
        cout << "\n=== All Patients ===" << endl;
        for (auto& p : patients) p.displayInfo();
    } catch (const EmptyCollectionException& e) {
        cout << e.what() << endl;
    }
}

// ==================== STAFF OPERATIONS ====================

void BloodBankManagement::addStaff() {
    string name, gender, contact, position, shift;
    int age, salary;

    cout << "\n=== Add Staff Member ===" << endl;
    cin.ignore();
    cout << "Name: "; getline(cin, name);
    cout << "Age: "; cin >> age;
    cin.ignore();
    cout << "Gender (Male/Female): "; getline(cin, gender);
    cout << "Contact: "; getline(cin, contact);
    cout << "Position: "; getline(cin, position);
    cout << "Shift (Morning/Evening/Night): "; getline(cin, shift);
    cout << "Salary: "; cin >> salary;

    Staff s(nextStaffID++, name, age, gender, contact, position, shift, salary);
    staffList.push_back(s);
    cout << "\nStaff member added! ID: " << (nextStaffID - 1) << endl;
}

void BloodBankManagement::displayAllStaff() {
    try {
        if (staffList.empty()) {
            throw EmptyCollectionException("staff members");
        }
        cout << "\n=== All Staff ===" << endl;
        for (auto& s : staffList) s.displayInfo();
    } catch (const EmptyCollectionException& e) {
        cout << e.what() << endl;
    }
}

// ==================== BLOOD INVENTORY OPERATIONS ====================

void BloodBankManagement::addBloodStock() {
    string bloodType, component, expiry, storage;
    int quantity;

    cout << "\n=== Add Blood Stock ===" << endl;
    cin.ignore();
    cout << "Blood Type (A+/A-/B+/B-/AB+/AB-/O+/O-): "; getline(cin, bloodType);

    try {
        validateBloodGroup(bloodType);
    } catch (const InvalidBloodGroupException& e) {
        cout << e.what() << endl;
        return;
    }

    cout << "Component (Whole Blood/RBC/Plasma/Platelets): "; getline(cin, component);
    cout << "Quantity (units): "; cin >> quantity;

    try {
        if (quantity <= 0) throw InvalidInputException("quantity");
    } catch (const InvalidInputException& e) {
        cout << e.what() << endl;
        return;
    }

    cin.ignore();
    cout << "Expiry Date (YYYY-MM-DD): "; getline(cin, expiry);
    cout << "Storage Condition (2-6C/Room Temp/Frozen): "; getline(cin, storage);

    BloodComponent b(bloodType, component, quantity, expiry, storage);
    inventory.push_back(b);
    cout << "\nBlood stock added successfully!" << endl;
}

void BloodBankManagement::displayInventory() {
    try {
        if (inventory.empty()) {
            throw EmptyCollectionException("blood inventory");
        }
        cout << "\n=== Blood Inventory ===" << endl;
        for (auto& b : inventory) b.displayInfo();
    } catch (const EmptyCollectionException& e) {
        cout << e.what() << endl;
    }
}

void BloodBankManagement::checkCompatibility() {
    string donorBG, patientBG;
    cin.ignore();
    cout << "\n=== Check Blood Compatibility ===" << endl;
    cout << "Donor Blood Group: "; getline(cin, donorBG);
    cout << "Patient Blood Group: "; getline(cin, patientBG);

    try {
        validateBloodGroup(donorBG);
        validateBloodGroup(patientBG);
    } catch (const InvalidBloodGroupException& e) {
        cout << e.what() << endl;
        return;
    }

    // Create temporary blood component to check compatibility
    BloodComponent donorBlood(donorBG, "Whole Blood", 1, "2025-12-31", "2-6C");
    if (donorBlood.isCompatible(patientBG)) {
        cout << "\n✓ COMPATIBLE: " << donorBG << " can donate to " << patientBG << endl;
    } else {
        try {
            throw IncompatibleBloodException(donorBG, patientBG);
        } catch (const IncompatibleBloodException& e) {
            cout << e.what() << endl;
        }
    }
}

// ==================== BLOOD TESTING ====================

void BloodBankManagement::recordBloodTest() {
    int testID = nextTestID++;
    int donorID;
    string bloodType, testDate, testType, result;
    cin.ignore();
    cout << "\n=== Record Blood Test ===" << endl;
    cout << "Donor ID: "; cin >> donorID;
    
    // Verify donor exists
    bool found = false;
    for (const auto& d : donors) {
        if (d.getDonorID() == donorID) {
            found = true;
            bloodType = d.getBloodGroup();
            break;
        }
    }
    
    if (!found) {
        try {
            throw DonorNotFoundException(donorID);
        } catch (const DonorNotFoundException& e) {
            cout << e.what() << endl;
        }
        return;
    }
    
    cin.ignore();
    cout << "Test Date (YYYY-MM-DD): "; getline(cin, testDate);
    cout << "Test Type (HIV/Hepatitis/Syphilis/Malaria): "; getline(cin, testType);
    cout << "Result (Negative/Positive): "; getline(cin, result);

    TestedBlood test(testID, donorID, bloodType, testDate);
    testRecords.push_back(test);
    cout << "\nTest recorded! Test ID: " << testID << endl;
}

void BloodBankManagement::displayTestRecords() {
    try {
        if (testRecords.empty()) {
            throw EmptyCollectionException("test records");
        }
        cout << "\n=== Blood Test Records ===" << endl;
        for (auto& t : testRecords) t.displayInfo();
    } catch (const EmptyCollectionException& e) {
        cout << e.what() << endl;
    }
}

// ==================== DONATION RECORDS ====================

void BloodBankManagement::recordDonation() {
    int donorID;
    string donorName, date, bloodGroup, centerName;
    float quantity;

    cout << "\n=== Record Donation ===" << endl;
    cout << "Donor ID: "; cin >> donorID;

    bool donorFound = false;
    for (auto& d : donors) {
        if (d.getDonorID() == donorID) {
            donorFound = true;
            donorName = d.getName();
            d.incrementDonationCount();
            break;
        }
    }

    if (!donorFound) {
        try {
            throw DonorNotFoundException(donorID);
        } catch (const DonorNotFoundException& e) {
            cout << e.what() << endl;
        }
        return;
    }

    cin.ignore();
    cout << "Donation Date (YYYY-MM-DD): "; getline(cin, date);
    cout << "Blood Group Donated: "; getline(cin, bloodGroup);

    try {
        validateBloodGroup(bloodGroup);
    } catch (const InvalidBloodGroupException& e) {
        cout << e.what() << endl;
        return;
    }

    cout << "Quantity (units): "; cin >> quantity;
    cin.ignore();
    cout << "Donation Center Name: "; getline(cin, centerName);

    DonationRecord record(nextRecordID++, donorID, donorName, bloodGroup, quantity, date, centerName);
    donationRecords.push_back(record);
    cout << "\nDonation recorded successfully!" << endl;
}

void BloodBankManagement::displayDonationHistory() {
    try {
        if (donationRecords.empty()) {
            throw EmptyCollectionException("donation records");
        }
        cout << "\n=== Donation History ===" << endl;
        for (auto& d : donationRecords) d.displayInfo();
    } catch (const EmptyCollectionException& e) {
        cout << e.what() << endl;
    }
}

// ==================== HOSPITAL REQUESTS ====================

void BloodBankManagement::addHospitalRequest() {
    string hospitalName, bloodGroup, urgency;
    int quantity;

    cout << "\n=== Add Hospital Request ===" << endl;
    cin.ignore();
    cout << "Hospital Name: "; getline(cin, hospitalName);
    cout << "Blood Group Required: "; getline(cin, bloodGroup);

    try {
        validateBloodGroup(bloodGroup);
    } catch (const InvalidBloodGroupException& e) {
        cout << e.what() << endl;
        return;
    }

    cout << "Quantity (units): "; cin >> quantity;
    cin.ignore();
    cout << "Urgency (Low/Medium/High): "; getline(cin, urgency);

    HospitalRequest req(nextRequestID++, hospitalName, bloodGroup, quantity, urgency);
    hospitalRequests.push_back(req);
    cout << "\nHospital request added! Request ID: " << (nextRequestID - 1) << endl;
}

void BloodBankManagement::processHospitalRequests() {
    cout << "\n=== Process Hospital Requests ===" << endl;
    if (hospitalRequests.empty()) {
        try {
            throw EmptyCollectionException("hospital requests");
        } catch (const EmptyCollectionException& e) {
            cout << e.what() << endl;
        }
        return;
    }

    for (auto& req : hospitalRequests) {
        cout << "\nRequest ID: " << req.getRequestID() << " - " << req.getHospitalName() << endl;
        cout << "  Required: " << req.getQuantityNeeded() << " units of " << req.getRequiredBloodType() << endl;

        bool found = false;
        for (auto& blood : inventory) {
            if (blood.getBloodType() == req.getRequiredBloodType()) {
                if (blood.removeStock(req.getQuantityNeeded())) {
                    cout << "  ✓ Fulfilled successfully!" << endl;
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            try {
                throw InsufficientBloodStockException(req.getRequiredBloodType());
            } catch (const InsufficientBloodStockException& e) {
                cout << "  ✗ " << e.what() << endl;
            }
        }
    }
}

void BloodBankManagement::displayAllRequests() {
    try {
        if (hospitalRequests.empty()) {
            throw EmptyCollectionException("hospital requests");
        }
        cout << "\n=== Hospital Requests ===" << endl;
        for (auto& r : hospitalRequests) r.displayInfo();
    } catch (const EmptyCollectionException& e) {
        cout << e.what() << endl;
    }
}

// ==================== REPORT GENERATION ====================

void BloodBankManagement::generateReports() {
    cout << "\n=== GENERATE REPORTS ===" << endl;
    cout << "1. Generate All Donors Report" << endl;
    cout << "2. Generate All Patients Report" << endl;
    cout << "3. Generate Blood Inventory Report" << endl;
    cout << "4. Generate Specific Donor Report" << endl;
    cout << "0. Back" << endl;
    cout << "Choice: ";

    int choice;
    cin >> choice;

    switch (choice) {
        case 1:
            generateAllDonorsReport();
            break;
        case 2:
            generateAllPatientsReport();
            break;
        case 3:
            generateInventoryReport();
            break;
        case 4: {
            cout << "Enter Donor ID: ";
            int donorID;
            cin >> donorID;
            cout << generateDonorDetailReport(donorID);
            break;
        }
        case 0:
            return;
        default:
            cout << "Invalid choice!" << endl;
    }

    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// ==================== MENUS ====================

void BloodBankManagement::donorMenu() {
    int choice;
    do {
        cout << "\n--- Donor Menu ---" << endl;
        cout << "1. Register Donor (with Photo)" << endl;
        cout << "2. View All Donors" << endl;
        cout << "3. Search by Blood Group" << endl;
        cout << "4. Record Donation" << endl;
        cout << "5. View Donation History" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: registerDonor(); break;
            case 2: displayAllDonors(); break;
            case 3: searchDonorByBloodGroup(); break;
            case 4: recordDonation(); break;
            case 5: displayDonationHistory(); break;
            case 0: return;
            default: cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);
}

void BloodBankManagement::patientMenu() {
    int choice;
    do {
        cout << "\n--- Patient Menu ---" << endl;
        cout << "1. Register Patient" << endl;
        cout << "2. View All Patients" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: registerPatient(); break;
            case 2: displayAllPatients(); break;
            case 0: return;
            default: cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);
}

void BloodBankManagement::inventoryMenu() {
    int choice;
    do {
        cout << "\n--- Blood Inventory Menu ---" << endl;
        cout << "1. Add Blood Stock" << endl;
        cout << "2. View Inventory" << endl;
        cout << "3. Check Compatibility" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: addBloodStock(); break;
            case 2: displayInventory(); break;
            case 3: checkCompatibility(); break;
            case 0: return;
            default: cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);
}

void BloodBankManagement::requestMenu() {
    int choice;
    do {
        cout << "\n--- Hospital Request Menu ---" << endl;
        cout << "1. Add Request" << endl;
        cout << "2. Process Requests" << endl;
        cout << "3. View All Requests" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: addHospitalRequest(); break;
            case 2: processHospitalRequests(); break;
            case 3: displayAllRequests(); break;
            case 0: return;
            default: cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);
}

void BloodBankManagement::mainMenu() {
    int choice;
    do {
        cout << "\n========== BLOOD BANK MANAGEMENT SYSTEM ==========" << endl;
        cout << "1. Donor Management" << endl;
        cout << "2. Patient Management" << endl;
        cout << "3. Staff Management" << endl;
        cout << "4. Blood Inventory" << endl;
        cout << "5. Blood Testing" << endl;
        cout << "6. Hospital Requests" << endl;
        cout << "7. Donor Face Verification" << endl;
        cout << "8. Generate Reports" << endl;
        cout << "0. Exit" << endl;
        cout << "=================================================" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: donorMenu(); break;
            case 2: patientMenu(); break;
            case 3: {
                int staffChoice;
                do {
                    cout << "\n--- Staff Menu ---" << endl;
                    cout << "1. Add Staff" << endl;
                    cout << "2. View Staff" << endl;
                    cout << "0. Back" << endl;
                    cout << "Choice: "; cin >> staffChoice;
                    if (staffChoice == 1) addStaff();
                    else if (staffChoice == 2) displayAllStaff();
                } while (staffChoice != 0);
                break;
            }
            case 4: inventoryMenu(); break;
            case 5: {
                int testChoice;
                do {
                    cout << "\n--- Blood Testing Menu ---" << endl;
                    cout << "1. Record Test" << endl;
                    cout << "2. View Test Records" << endl;
                    cout << "0. Back" << endl;
                    cout << "Choice: "; cin >> testChoice;
                    if (testChoice == 1) recordBloodTest();
                    else if (testChoice == 2) displayTestRecords();
                } while (testChoice != 0);
                break;
            }
            case 6: requestMenu(); break;
            case 7: verifyDonorFace(); break;
            case 8: generateReports(); break;
            case 0:
                cout << "\n=== Thank you for using Blood Bank System! ===" << endl;
                return;
            default: cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);
}
