#include "HospitalQueue.h"
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <ctime>

HospitalQueue::HospitalQueue() : nextIdCounter(1) {}

std::string HospitalQueue::generateNextId() {
    std::ostringstream oss;
    oss << "PT" << std::setw(3) << std::setfill('0') << nextIdCounter++;
    return oss.str();
}

Patient HospitalQueue::registerPatient(const std::string& name, int age, const std::string& gender,
                                        const std::string& disease, const std::string& contact) {
    std::string id = generateNextId();
    Patient newPatient(id, name, age, gender, disease, contact, std::time(nullptr));
    newPatient.setStatus("Waiting");

    waitingQueue.push(newPatient);
    patientRegistry[id] = newPatient;
    return newPatient;
}

void HospitalQueue::loadPatientRecord(const Patient& patient) {
    patientRegistry[patient.getId()] = patient;

    if (patient.getStatus() == "Waiting") {
        waitingQueue.push(patient);
    } else if (patient.getStatus() == "Served") {
        servedPatients.push_back(patient);
    }

    // Adjust counter to avoid ID collision
    std::string idStr = patient.getId();
    if (idStr.rfind("PT", 0) == 0 && idStr.length() >= 5) {
        try {
            int numericPart = std::stoi(idStr.substr(2));
            if (numericPart >= nextIdCounter) {
                nextIdCounter = numericPart + 1;
            }
        } catch (...) {}
    }
}

bool HospitalQueue::serveNextPatient(Patient& servedPatient) {
    if (waitingQueue.empty()) {
        return false;
    }

    servedPatient = waitingQueue.front();
    waitingQueue.pop();

    servedPatient.setStatus("Served");
    servedPatient.setServiceTimestamp(std::time(nullptr));

    // UpdateRegistry & Served List
    patientRegistry[servedPatient.getId()] = servedPatient;
    servedPatients.push_back(servedPatient);
    return true;
}

bool HospitalQueue::peekNextPatient(Patient& nextPatient) const {
    if (waitingQueue.empty()) {
        return false;
    }
    nextPatient = waitingQueue.front();
    return true;
}

bool HospitalQueue::searchById(const std::string& id, Patient& result) const {
    auto it = patientRegistry.find(id);
    if (it != patientRegistry.end()) {
        result = it->second;
        return true;
    }
    return false;
}

std::vector<Patient> HospitalQueue::searchByName(const std::string& nameQuery) const {
    std::vector<Patient> matches;
    std::string lowerQuery = nameQuery;
    std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);

    for (const auto& pair : patientRegistry) {
        std::string patientName = pair.second.getName();
        std::transform(patientName.begin(), patientName.end(), patientName.begin(), ::tolower);

        if (patientName.find(lowerQuery) != std::string::npos) {
            matches.push_back(pair.second);
        }
    }
    return matches;
}

bool HospitalQueue::deletePatient(const std::string& id) {
    auto it = patientRegistry.find(id);
    if (it == patientRegistry.end()) {
        return false;
    }

    Patient p = it->second;
    patientRegistry.erase(it);

    // If served, remove from served vector
    if (p.getStatus() == "Served") {
        servedPatients.erase(
            std::remove_if(servedPatients.begin(), servedPatients.end(),
                           [&id](const Patient& pt) { return pt.getId() == id; }),
            servedPatients.end()
        );
    } else {
        // Rebuild waiting queue without the deleted patient
        std::queue<Patient> tempQueue;
        while (!waitingQueue.empty()) {
            Patient frontP = waitingQueue.front();
            waitingQueue.pop();
            if (frontP.getId() != id) {
                tempQueue.push(frontP);
            }
        }
        waitingQueue = tempQueue;
    }
    return true;
}

size_t HospitalQueue::getQueueSize() const { return waitingQueue.size(); }
size_t HospitalQueue::getTotalServedCount() const { return servedPatients.size(); }
size_t HospitalQueue::getTotalRegisteredCount() const { return patientRegistry.size(); }

std::vector<Patient> HospitalQueue::getWaitingPatientsVector() const {
    std::vector<Patient> list;
    std::queue<Patient> temp = waitingQueue;
    while (!temp.empty()) {
        list.push_back(temp.front());
        temp.pop();
    }
    return list;
}

const std::vector<Patient>& HospitalQueue::getServedPatientsVector() const {
    return servedPatients;
}

std::vector<Patient> HospitalQueue::getAllPatients() const {
    std::vector<Patient> list;
    for (const auto& pair : patientRegistry) {
        list.push_back(pair.second);
    }
    return list;
}

HospitalStats HospitalQueue::getStatistics() const {
    HospitalStats stats;
    stats.totalRegistered = patientRegistry.size();
    stats.totalServed = servedPatients.size();
    stats.totalWaiting = waitingQueue.size();

    double totalWaitSec = 0;
    size_t count = 0;

    for (const auto& pt : servedPatients) {
        totalWaitSec += pt.getWaitingTimeInSeconds();
        count++;
    }

    if (count > 0) {
        stats.avgWaitingTimeSeconds = totalWaitSec / count;
    } else {
        stats.avgWaitingTimeSeconds = 0.0;
    }

    long long avgSec = static_cast<long long>(stats.avgWaitingTimeSeconds);
    long long mins = avgSec / 60;
    long long secs = avgSec % 60;
    long long hrs = mins / 60;
    mins = mins % 60;

    std::ostringstream oss;
    if (hrs > 0) oss << hrs << "h " << mins << "m " << secs << "s";
    else if (mins > 0) oss << mins << "m " << secs << "s";
    else oss << secs << "s";

    stats.formattedAvgWaitingTime = oss.str();
    return stats;
}

void HospitalQueue::clearAll() {
    while (!waitingQueue.empty()) waitingQueue.pop();
    servedPatients.clear();
    patientRegistry.clear();
    nextIdCounter = 1;
}
