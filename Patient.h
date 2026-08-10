#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include <ctime>

/**
 * @class Patient
 * @brief Represents a patient entity in the Hospital Queue Management System.
 *
 * Holds personal details, registration and service timestamps, queue status,
 * and helper methods for time metrics calculation and string formatting.
 */
class Patient {
private:
    std::string id;            // Auto-generated Patient ID (e.g., PT001)
    std::string name;          // Full Name of the Patient
    int age;                   // Patient Age
    std::string gender;        // Male / Female / Other
    std::string disease;       // Primary Symptoms / Disease
    std::string contactNumber; // Contact Phone Number
    std::time_t regTimestamp;  // Epoch timestamp when registered
    std::time_t serviceTimestamp; // Epoch timestamp when served (0 if waiting)
    std::string status;        // "Waiting" or "Served"

public:
    // Default Constructor
    Patient();

    // Parameterized Constructor
    Patient(std::string pId, std::string pName, int pAge, std::string pGender,
            std::string pDisease, std::string pContact, std::time_t pRegTime = 0);

    // Getters
    std::string getId() const;
    std::string getName() const;
    int getAge() const;
    std::string getGender() const;
    std::string getDisease() const;
    std::string getContactNumber() const;
    std::time_t getRegTimestamp() const;
    std::time_t getServiceTimestamp() const;
    std::string getStatus() const;

    // Setters
    void setId(const std::string& pId);
    void setName(const std::string& pName);
    void setAge(int pAge);
    void setGender(const std::string& pGender);
    void setDisease(const std::string& pDisease);
    void setContactNumber(const std::string& pContact);
    void setRegTimestamp(std::time_t pRegTime);
    void setServiceTimestamp(std::time_t pServiceTime);
    void setStatus(const std::string& pStatus);

    // Time Formatting & Metrics
    std::string getFormattedRegTime() const;
    std::string getFormattedServiceTime() const;
    long long getWaitingTimeInSeconds() const;
    std::string getFormattedWaitingTime() const;

    // Serialization for File Persistence
    std::string toFileString() const;
    static Patient fromFileString(const std::string& line);
};

#endif // PATIENT_H
