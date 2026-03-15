#pragma once
#include <SFML/Graphics.hpp>
#include "FileManager.h"

struct LeaderboardRecord {
    char playerName[50];
    char gameName[50];
    int score;
};

class LeaderboardManager {
private:
    static const int MAX_RECORDS = 100;
    LeaderboardRecord records[MAX_RECORDS];
    int recordCount;
    FileManager fileManager;
    const char* filename;

    void sortRecords();
    int intToStr(char* buf, int val);
    int strToInt(const char* buf, int& idx);
    void copyStr(char* dst, const char* src, int max);
    int strLen(const char* s);

public:
    LeaderboardManager();
    ~LeaderboardManager();

    void addRecord(const char* playerName, const char* gameName, int score);
    void loadFromFile();
    void saveToFile();
    void displayLeaderboard(sf::RenderWindow& window, sf::Font& font);
    int getRecordCount();
    LeaderboardRecord getRecord(int index);
};