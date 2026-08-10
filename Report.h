#ifndef REPORT_H
#define REPORT_H

#include "HospitalQueue.h"
#include "Patient.h"
#include <string>

/**
 * @class Report
 * @brief Utilities for rendering console and text reports.
 */
class Report {
public:
    static void printPatientReportCard(const Patient& patient);
    static void printOverallHospitalReport(const HospitalQueue& queue);
    static void printWaitingQueueTable(const HospitalQueue& queue);
};

#endif // REPORT_H
