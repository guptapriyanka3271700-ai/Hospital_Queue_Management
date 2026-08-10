#include "FileManager.h"
#include <fstream>
#include <iostream>

FileManager::FileManager(const std::string& pFilename) : filename(pFilename) {}

bool FileManager::saveToFile(const HospitalQueue& queue) const {
    std::ofstream outFile(filename, std::ios::out | std::ios::trunc);
    if (!outFile.is_open()) {
        std::cerr << "[Error] Unable to open file for writing: " << filename << std::endl;
        return false;
    }

    std::vector<Patient> allPatients = queue.getAllPatients();
    for (const auto& p : allPatients) {
        outFile << p.toFileString() << "\n";
    }

    outFile.close();
    return true;
}

bool FileManager::loadFromFile(HospitalQueue& queue) const {
    std::ifstream inFile(filename, std::ios::in);
    if (!inFile.is_open()) {
        // File might not exist yet, create an empty one or return false
        return false;
    }

    queue.clearAll();
    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty()) {
            Patient p = Patient::fromFileString(line);
            if (!p.getId().empty()) {
                queue.loadPatientRecord(p);
            }
        }
    }

    inFile.close();
    return true;
}

std::string FileManager::getFilename() const { return filename; }
void FileManager::setFilename(const std::string& newFilename) { filename = newFilename; }
