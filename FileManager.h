#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "HospitalQueue.h"
#include <string>

/**
 * @class FileManager
 * @brief Handles file operations for persistent storage of patient records.
 */
class FileManager {
private:
    std::string filename;

public:
    explicit FileManager(const std::string& pFilename = "patients.txt");

    bool saveToFile(const HospitalQueue& queue) const;
    bool loadFromFile(HospitalQueue& queue) const;
    
    std::string getFilename() const;
    void setFilename(const std::string& newFilename);
};

#endif // FILEMANAGER_H
