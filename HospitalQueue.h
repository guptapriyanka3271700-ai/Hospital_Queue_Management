#ifndef HOSPITALQUEUE_H
#define HOSPITALQUEUE_H

#include "Patient.h"
#include <queue>
#include <vector>
#include <unordered_map>
#include <string>
#include <memory>

struct HospitalStats {
    size_t totalRegistered;
    size_t totalServed;
    size_t totalWaiting;
    double avgWaitingTimeSeconds;
    std::string formattedAvgWaitingTime;
};

/**
 * @class HospitalQueue
 * @brief Manages the FIFO waiting queue, served patients list, and patient lookup.
 *
 * Utilizes std::queue<Patient> for FIFO queue semantics, std::vector<Patient> for history,
 * and std::unordered_map<std::string, Patient> for fast hash-map indexing by ID.
 */
class HospitalQueue {
private:
    std::queue<Patient> waitingQueue;
    std::vector<Patient> servedPatients;
    std::unordered_map<std::string, Patient> patientRegistry;
    int nextIdCounter;

public:
    HospitalQueue();

    // ID Generator
    std::string generateNextId();

    // Queue Operations
    Patient registerPatient(const std::string& name, int age, const std::string& gender,
                            const std::string& disease, const std::string& contact);
    
    // Low-level insertion (for file loading)
    void loadPatientRecord(const Patient& patient);

    bool serveNextPatient(Patient& servedPatient);
    bool peekNextPatient(Patient& nextPatient) const;

    // Search Operations
    bool searchById(const std::string& id, Patient& result) const;
    std::vector<Patient> searchByName(const std::string& nameQuery) const;

    // Management Operations
    bool deletePatient(const std::string& id);

    // Getters & Inspection
    size_t getQueueSize() const;
    size_t getTotalServedCount() const;
    size_t getTotalRegisteredCount() const;

    std::vector<Patient> getWaitingPatientsVector() const;
    const std::vector<Patient>& getServedPatientsVector() const;
    std::vector<Patient> getAllPatients() const;

    HospitalStats getStatistics() const;
    void clearAll();
};

#endif // HOSPITALQUEUE_H
