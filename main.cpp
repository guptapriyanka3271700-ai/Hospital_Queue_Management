#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "Patient.h"
#include "HospitalQueue.h"
#include "FileManager.h"
#include "Report.h"

// Helper function for clear terminal screen
void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

// Helper to pause execution
void pauseConsole() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

// Input validation helpers
int getValidIntInput(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        } else {
            std::cout << "Invalid input! Please enter a non-negative integer.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

std::string getNonEmptyString(const std::string& prompt) {
    std::string str;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, str);
        if (!str.empty()) return str;
        std::cout << "Input cannot be empty. Please try again.\n";
    }
}

int main() {
    HospitalQueue hospitalQueue;
    FileManager fileMgr("patients.txt");

    // Load existing records from file
    if (fileMgr.loadFromFile(hospitalQueue)) {
        std::cout << "[System] Patient records loaded successfully from patients.txt\n";
    } else {
        std::cout << "[System] Starting with new patient registry.\n";
    }

    int choice = 0;
    while (true) {
        clearScreen();
        std::cout << "=========================================================\n";
        std::cout << "     HOSPITAL QUEUE MANAGEMENT SYSTEM (C++17 FIFO)       \n";
        std::cout << "=========================================================\n";
        std::cout << " 1. Register New Patient & Enqueue (Task 1 & 2)\n";
        std::cout << " 2. Serve Next Patient (Task 3)\n";
        std::cout << " 3. Track Waiting Time & Display Queue (Task 4)\n";
        std::cout << " 4. View Next Patient in Queue\n";
        std::cout << " 5. Search Patient by ID\n";
        std::cout << " 6. Search Patient by Name\n";
        std::cout << " 7. Delete Patient Record\n";
        std::cout << " 8. Generate Individual Patient Report Card (Task 5)\n";
        std::cout << " 9. Generate Overall Hospital Report (Task 5)\n";
        std::cout << " 10. Exit & Save Data\n";
        std::cout << "=========================================================\n";
        std::cout << " Current Queue Size: " << hospitalQueue.getQueueSize()
                  << " | Total Served: " << hospitalQueue.getTotalServedCount() << "\n";
        std::cout << "=========================================================\n";

        choice = getValidIntInput("Enter your choice (1-10): ");

        switch (choice) {
            case 1: { // Register Patient
                clearScreen();
                std::cout << "--- REGISTER NEW PATIENT ---\n";
                std::string name = getNonEmptyString("Enter Patient Full Name: ");
                int age = getValidIntInput("Enter Patient Age: ");
                std::string gender = getNonEmptyString("Enter Gender (Male/Female/Other): ");
                std::string disease = getNonEmptyString("Enter Primary Symptoms/Disease: ");
                std::string contact = getNonEmptyString("Enter Contact Number: ");

                Patient p = hospitalQueue.registerPatient(name, age, gender, disease, contact);
                fileMgr.saveToFile(hospitalQueue);

                std::cout << "\n[SUCCESS] Patient Registered Successfully!\n";
                std::cout << "-------------------------------------------\n";
                std::cout << " Patient ID      : " << p.getId() << "\n";
                std::cout << " Queue Position  : " << hospitalQueue.getQueueSize() << "\n";
                std::cout << " Total Queue Size: " << hospitalQueue.getQueueSize() << "\n";
                std::cout << " Status          : " << p.getStatus() << "\n";
                std::cout << " Reg Timestamp   : " << p.getFormattedRegTime() << "\n";
                pauseConsole();
                break;
            }
            case 2: { // Serve Patient
                clearScreen();
                std::cout << "--- SERVE NEXT PATIENT (FIFO) ---\n";
                Patient served;
                if (hospitalQueue.serveNextPatient(served)) {
                    fileMgr.saveToFile(hospitalQueue);
                    std::cout << "[SUCCESS] Patient is now being served!\n";
                    Report::printPatientReportCard(served);
                } else {
                    std::cout << "\n[INFO] Waiting queue is currently empty. No patients to serve.\n";
                }
                pauseConsole();
                break;
            }
            case 3: { // Track Waiting Time & Queue
                clearScreen();
                Report::printWaitingQueueTable(hospitalQueue);
                pauseConsole();
                break;
            }
            case 4: { // View Next Patient
                clearScreen();
                std::cout << "--- NEXT PATIENT IN QUEUE ---\n";
                Patient nextP;
                if (hospitalQueue.peekNextPatient(nextP)) {
                    std::cout << " Patient ID     : " << nextP.getId() << "\n";
                    std::cout << " Name           : " << nextP.getName() << "\n";
                    std::cout << " Disease        : " << nextP.getDisease() << "\n";
                    std::cout << " Wait Duration  : " << nextP.getFormattedWaitingTime() << "\n";
                } else {
                    std::cout << "\n[INFO] Waiting queue is empty.\n";
                }
                pauseConsole();
                break;
            }
            case 5: { // Search by ID
                clearScreen();
                std::cout << "--- SEARCH PATIENT BY ID ---\n";
                std::string id = getNonEmptyString("Enter Patient ID (e.g., PT001): ");
                Patient found;
                if (hospitalQueue.searchById(id, found)) {
                    Report::printPatientReportCard(found);
                } else {
                    std::cout << "\n[ERROR] No patient found with ID: " << id << "\n";
                }
                pauseConsole();
                break;
            }
            case 6: { // Search by Name
                clearScreen();
                std::cout << "--- SEARCH PATIENT BY NAME ---\n";
                std::string nameQuery = getNonEmptyString("Enter Name (or part of name): ");
                std::vector<Patient> matches = hospitalQueue.searchByName(nameQuery);
                if (matches.empty()) {
                    std::cout << "\n[INFO] No matching patients found for: " << nameQuery << "\n";
                } else {
                    std::cout << "\nFound " << matches.size() << " matching record(s):\n";
                    for (const auto& p : matches) {
                        Report::printPatientReportCard(p);
                    }
                }
                pauseConsole();
                break;
            }
            case 7: { // Delete Patient
                clearScreen();
                std::cout << "--- DELETE PATIENT RECORD ---\n";
                std::string id = getNonEmptyString("Enter Patient ID to delete: ");
                if (hospitalQueue.deletePatient(id)) {
                    fileMgr.saveToFile(hospitalQueue);
                    std::cout << "\n[SUCCESS] Patient record " << id << " deleted successfully.\n";
                } else {
                    std::cout << "\n[ERROR] Patient ID " << id << " not found.\n";
                }
                pauseConsole();
                break;
            }
            case 8: { // Generate Patient Report Card
                clearScreen();
                std::cout << "--- PATIENT REPORT CARD GENERATION ---\n";
                std::string id = getNonEmptyString("Enter Patient ID: ");
                Patient p;
                if (hospitalQueue.searchById(id, p)) {
                    Report::printPatientReportCard(p);
                } else {
                    std::cout << "\n[ERROR] Patient ID not found.\n";
                }
                pauseConsole();
                break;
            }
            case 9: { // Generate Overall Hospital Report
                clearScreen();
                Report::printOverallHospitalReport(hospitalQueue);
                pauseConsole();
                break;
            }
            case 10: { // Exit
                clearScreen();
                fileMgr.saveToFile(hospitalQueue);
                std::cout << "=========================================================\n";
                std::cout << " Data saved to patients.txt successfully.\n";
                std::cout << " Thank you for using Hospital Queue Management System!   \n";
                std::cout << "=========================================================\n";
                return 0;
            }
            default:
                std::cout << "Invalid choice! Please select 1-10.\n";
                pauseConsole();
                break;
        }
    }
    return 0;
}
