#include "FileManager.h"
#include <fstream>

FileManager::FileManager() {}
FileManager::~FileManager() {}

bool FileManager::writeToFile(const char* filename, const char* data, bool append) {
    std::ofstream file;
    if (append)
        file.open(filename, std::ios::app);
    else
        file.open(filename);

    if (!file.is_open()) return false;
    file << data;
    file.close();
    return true;
}

int FileManager::readFromFile(const char* filename, char* buffer, int maxSize) {
    std::ifstream file(filename);
    if (!file.is_open()) return 0;

    int i = 0;
    char c;
    while (file.get(c) && i < maxSize - 1)
        buffer[i++] = c;
    buffer[i] = '\0';
    file.close();
    return i;
}

bool FileManager::fileExists(const char* filename) {
    std::ifstream file(filename);
    return file.is_open();
}