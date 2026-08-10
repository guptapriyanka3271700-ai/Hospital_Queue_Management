#include "Patient.h"
#include <sstream>
#include <iomanip>
#include <vector>
#include <chrono>

Patient::Patient()
    : id(""), name(""), age(0), gender(""), disease(""), contactNumber(""),
      regTimestamp(std::time(nullptr)), serviceTimestamp(0), status("Waiting") {}

Patient::Patient(std::string pId, std::string pName, int pAge, std::string pGender,
                 std::string pDisease, std::string pContact, std::time_t pRegTime)
    : id(pId), name(pName), age(pAge), gender(pGender), disease(pDisease),
      contactNumber(pContact), serviceTimestamp(0), status("Waiting") {
    if (pRegTime == 0) {
        regTimestamp = std::time(nullptr);
    } else {
        regTimestamp = pRegTime;
    }
}

// Getters
std::string Patient::getId() const { return id; }
std::string Patient::getName() const { return name; }
int Patient::getAge() const { return age; }
std::string Patient::getGender() const { return gender; }
std::string Patient::getDisease() const { return disease; }
std::string Patient::getContactNumber() const { return contactNumber; }
std::time_t Patient::getRegTimestamp() const { return regTimestamp; }
std::time_t Patient::getServiceTimestamp() const { return serviceTimestamp; }
std::string Patient::getStatus() const { return status; }

// Setters
void Patient::setId(const std::string& pId) { id = pId; }
void Patient::setName(const std::string& pName) { name = pName; }
void Patient::setAge(int pAge) { age = pAge; }
void Patient::setGender(const std::string& pGender) { gender = pGender; }
void Patient::setDisease(const std::string& pDisease) { disease = pDisease; }
void Patient::setContactNumber(const std::string& pContact) { contactNumber = pContact; }
void Patient::setRegTimestamp(std::time_t pRegTime) { regTimestamp = pRegTime; }
void Patient::setServiceTimestamp(std::time_t pServiceTime) { serviceTimestamp = pServiceTime; }
void Patient::setStatus(const std::string& pStatus) { status = pStatus; }

// Time Helpers
std::string Patient::getFormattedRegTime() const {
    if (regTimestamp == 0) return "N/A";
    std::tm* tm_info = std::localtime(&regTimestamp);
    char buffer[30];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    return std::string(buffer);
}

std::string Patient::getFormattedServiceTime() const {
    if (serviceTimestamp == 0) return "Not Served Yet";
    std::tm* tm_info = std::localtime(&serviceTimestamp);
    char buffer[30];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    return std::string(buffer);
}

long long Patient::getWaitingTimeInSeconds() const {
    if (regTimestamp == 0) return 0;
    if (status == "Served" && serviceTimestamp > 0) {
        return static_cast<long long>(serviceTimestamp - regTimestamp);
    }
    std::time_t now = std::time(nullptr);
    return static_cast<long long>(now - regTimestamp);
}

std::string Patient::getFormattedWaitingTime() const {
    long long totalSeconds = getWaitingTimeInSeconds();
    if (totalSeconds < 0) totalSeconds = 0;
    long long minutes = totalSeconds / 60;
    long long seconds = totalSeconds % 60;
    long long hours = minutes / 60;
    minutes = minutes % 60;

    std::ostringstream oss;
    if (hours > 0) {
        oss << hours << "h " << minutes << "m " << seconds << "s";
    } else if (minutes > 0) {
        oss << minutes << "m " << seconds << "s";
    } else {
        oss << seconds << "s";
    }
    return oss.str();
}

// File Serialization (Delimiter '|')
std::string Patient::toFileString() const {
    std::ostringstream oss;
    oss << id << "|" << name << "|" << age << "|" << gender << "|"
        << disease << "|" << contactNumber << "|" << regTimestamp << "|"
        << serviceTimestamp << "|" << status;
    return oss.str();
}

Patient Patient::fromFileString(const std::string& line) {
    std::stringstream ss(line);
    std::string token;
    std::vector<std::string> tokens;

    while (std::getline(ss, token, '|')) {
        tokens.push_back(token);
    }

    Patient p;
    if (tokens.size() >= 9) {
        p.setId(tokens[0]);
        p.setName(tokens[1]);
        p.setAge(std::stoi(tokens[2]));
        p.setGender(tokens[3]);
        p.setDisease(tokens[4]);
        p.setContactNumber(tokens[5]);
        p.setRegTimestamp(std::stoll(tokens[6]));
        p.setServiceTimestamp(std::stoll(tokens[7]));
        p.setStatus(tokens[8]);
    }
    return p;
}
