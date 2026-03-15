#pragma once

class FileManager {
public:
    FileManager();
    ~FileManager();

    bool writeToFile(const char* filename, const char* data, bool append);
    int readFromFile(const char* filename, char* buffer, int maxSize);
    bool fileExists(const char* filename);
};