#include "Report.h"
#include <iostream>
#include <iomanip>

void Report::printPatientReportCard(const Patient& patient) {
    std::cout << "\n=======================================================\n";
    std::cout << "               PATIENT REPORT CARD                     \n";
    std::cout << "=======================================================\n";
    std::cout << " Patient ID        : " << patient.getId() << "\n";
    std::cout << " Full Name         : " << patient.getName() << "\n";
    std::cout << " Age / Gender      : " << patient.getAge() << " yrs / " << patient.getGender() << "\n";
    std::cout << " Primary Disease   : " << patient.getDisease() << "\n";
    std::cout << " Contact Number    : " << patient.getContactNumber() << "\n";
    std::cout << " Status            : " << patient.getStatus() << "\n";
    std::cout << " Registration Time : " << patient.getFormattedRegTime() << "\n";
    std::cout << " Service Time      : " << patient.getFormattedServiceTime() << "\n";
    std::cout << " Total Wait Time   : " << patient.getFormattedWaitingTime() << "\n";
    std::cout << "=======================================================\n\n";
}

void Report::printOverallHospitalReport(const HospitalQueue& queue) {
    HospitalStats stats = queue.getStatistics();
    std::cout << "\n=======================================================\n";
    std::cout << "           OVERALL HOSPITAL QUEUE REPORT               \n";
    std::cout << "=======================================================\n";
    std::cout << " Total Registered Patients : " << stats.totalRegistered << "\n";
    std::cout << " Total Served Patients     : " << stats.totalServed << "\n";
    std::cout << " Currently Waiting Queue   : " << stats.totalWaiting << "\n";
    std::cout << " Average Waiting Time      : " << stats.formattedAvgWaitingTime << "\n";
    std::cout << "=======================================================\n";

    std::vector<Patient> all = queue.getAllPatients();
    std::cout << "\n--- COMPLETE PATIENT REGISTRY (" << all.size() << " Patients) ---\n";
    std::cout << std::left << std::setw(8)  << "ID"
              << std::setw(18) << "Name"
              << std::setw(6)  << "Age"
              << std::setw(15) << "Disease"
              << std::setw(10) << "Status"
              << std::setw(12) << "Wait Time" << "\n";
    std::cout << std::string(70, '-') << "\n";

    for (const auto& p : all) {
        std::cout << std::left << std::setw(8)  << p.getId()
                  << std::setw(18) << (p.getName().length() > 16 ? p.getName().substr(0, 14) + ".." : p.getName())
                  << std::setw(6)  << p.getAge()
                  << std::setw(15) << (p.getDisease().length() > 13 ? p.getDisease().substr(0, 11) + ".." : p.getDisease())
                  << std::setw(10) << p.getStatus()
                  << std::setw(12) << p.getFormattedWaitingTime() << "\n";
    }
    std::cout << "=======================================================\n\n";
}

void Report::printWaitingQueueTable(const HospitalQueue& queue) {
    std::vector<Patient> waiting = queue.getWaitingPatientsVector();
    std::cout << "\n=======================================================\n";
    std::cout << "               CURRENT WAITING QUEUE                   \n";
    std::cout << "=======================================================\n";
    std::cout << std::left << std::setw(6)  << "Pos"
              << std::setw(8)  << "ID"
              << std::setw(18) << "Name"
              << std::setw(15) << "Disease"
              << std::setw(15) << "Current Wait" << "\n";
    std::cout << std::string(62, '-') << "\n";

    if (waiting.empty()) {
        std::cout << " Queue is empty. No patients currently waiting.\n";
    } else {
        int pos = 1;
        for (const auto& p : waiting) {
            std::cout << std::left << std::setw(6)  << pos++
                      << std::setw(8)  << p.getId()
                      << std::setw(18) << (p.getName().length() > 16 ? p.getName().substr(0, 14) + ".." : p.getName())
                      << std::setw(15) << (p.getDisease().length() > 13 ? p.getDisease().substr(0, 11) + ".." : p.getDisease())
                      << std::setw(15) << p.getFormattedWaitingTime() << "\n";
        }
    }
    std::cout << "=======================================================\n\n";
}
