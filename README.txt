================================================================================
BLOOD BANK MANAGEMENT SYSTEM - UPDATE DOCUMENTATION
================================================================================

NEW FEATURES ADDED:

1. FILE HANDLING
================================================================================
- All reports, logs, and photos are automatically saved to:
  C:\Users\User\Downloads\BloodBankReports\

- Folder Structure:
  ├── Donors/              (Individual donor reports)
  ├── Patients/            (Individual patient reports)
  ├── Photos/              (Donor photos from face verification)
  ├── Logs/                (Photo registration log)
  └── Reports/             (Summary reports)

- Auto-Save Features:
  • Donor registration report auto-saves after registration
  • Patient registration report auto-saves after registration
  • Photo registration tracked in PhotoLog.txt
  • Each operation generates corresponding report files

- Report Generation (Menu Option 8):
  • All Donors Report - Complete list of all registered donors with photos
  • All Patients Report - Complete list of all registered patients
  • Blood Inventory Report - Current blood stock details
  • Specific Donor Report - Detailed report for individual donor


2. EXCEPTION HANDLING
================================================================================
All exceptions are derived from base class BloodBankException

Exception Types Implemented:

INPUT VALIDATION EXCEPTIONS:
- InvalidInputException: For empty or invalid fields
- InvalidAgeException: Age must be 18-100
- InvalidWeightException: Weight must be > 0
- InvalidBloodGroupException: Invalid blood type entered

SEARCH EXCEPTIONS:
- DonorNotFoundException: Donor ID not found
- PatientNotFoundException: Patient ID not found
- EmptyCollectionException: No records in collection

FILE HANDLING EXCEPTIONS:
- FileException: General file operation error
- FileNotFound: File doesn't exist
- FileWriteException: Failed to write to file

COMPATIBILITY EXCEPTIONS:
- IncompatibleBloodException: Blood types incompatible
- InsufficientBloodStockException: Not enough blood available

All exceptions display user-friendly error messages and allow graceful error handling.


3. TEMPLATE CLASSES & FUNCTIONS
================================================================================

FileHandler<T> CLASS TEMPLATE:
- Generic file handler for any data type
- Methods:
  • saveToFile<U>(vector<U>) - Save vector to file
  • loadFromFile<U>() - Load vector from file
  • appendLine(string) - Append line to file
  • writeContent(string) - Write content to file
  • readContent() - Read entire file
  • getFullPath() - Get full file path

FUNCTION TEMPLATES:
- saveDataToFile<T>() - Generic save function
- loadDataFromFile<T>() - Generic load function

These templates allow flexible file handling for any data type.


4. INPUT VALIDATION
================================================================================
All user inputs are validated with exception handling:
- Name validation (cannot be empty)
- Age validation (18-100 years)
- Weight validation (must be positive)
- Blood group validation (A+/A-/B+/B-/AB+/AB-/O+/O-)

Invalid inputs trigger exceptions with helpful error messages.


5. PHOTO TRACKING & LINKING
================================================================================
- Photos taken during registration are automatically:
  • Named as: donor_[ID].jpg (e.g., donor_1.jpg, donor_2.jpg)
  • Saved to Photos folder in BloodBankReports
  • Logged in PhotoLog.txt with timestamp
  • Referenced in donor reports

- Donor reports include photo filename for easy reference
- When face verification is used, it compares against saved photos


HOW TO USE:
================================================================================

REGISTERING DONOR WITH PHOTO:
1. Main Menu → 1. Donor Management
2. Choose 1. Register Donor (with Photo)
3. Enter donor details (auto-validated)
4. Camera opens - Press SPACE to capture photo
5. Auto-saves:
   - Donor info to Donors/donor_[ID]_report.txt
   - Photo as donor_[ID].jpg
   - Photo log entry in Logs/PhotoLog.txt

FACE VERIFICATION:
1. Main Menu → 7. Donor Face Verification
2. Enter Donor ID
3. System compares live camera feed with saved photo
4. If match: Shows verification status + donor info

GENERATING REPORTS:
1. Main Menu → 8. Generate Reports
2. Choose report type:
   - All Donors Report
   - All Patients Report
   - Inventory Report
   - Specific Donor Report
3. Reports saved to Reports/ folder in Downloads/BloodBankReports

ALL FILES SAVED IN:
C:\Users\User\Downloads\BloodBankReports\

This folder can be easily zipped and submitted to your instructor.


IMPORTANT NOTES:
================================================================================
✓ No changes made to OpenCV face verification code
✓ All existing functionality preserved
✓ Exception handling provides robust error management
✓ File operations create directories automatically
✓ All reports in human-readable TXT format
✓ Photo files linked to donor IDs for easy tracking
✓ Template classes provide generic, reusable code
✓ Auto-save ensures no data loss

All files are ready for submission!
================================================================================
