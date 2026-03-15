#include "LeaderboardManager.h"

LeaderboardManager::LeaderboardManager()
    : recordCount(0), filename("leaderboard.txt")
{
    loadFromFile();
}

LeaderboardManager::~LeaderboardManager() {}

void LeaderboardManager::copyStr(char* dst, const char* src, int max) {
    int i = 0;
    while (src[i] && i < max - 1) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

int LeaderboardManager::strLen(const char* s) {
    int i = 0;
    while (s[i]) i++;
    return i;
}

int LeaderboardManager::intToStr(char* buf, int val) {
    if (val == 0) { buf[0] = '0'; buf[1] = '\0'; return 1; }
    char tmp[20]; int ti = 0;
    bool neg = val < 0;
    if (neg) val = -val;
    while (val > 0) { tmp[ti++] = '0' + (val % 10); val /= 10; }
    int idx = 0;
    if (neg) buf[idx++] = '-';
    for (int k = ti - 1; k >= 0; k--) buf[idx++] = tmp[k];
    buf[idx] = '\0';
    return idx;
}

int LeaderboardManager::strToInt(const char* buf, int& idx) {
    bool neg = false;
    if (buf[idx] == '-') { neg = true; idx++; }
    int val = 0;
    while (buf[idx] >= '0' && buf[idx] <= '9')
        val = val * 10 + (buf[idx++] - '0');
    return neg ? -val : val;
}

void LeaderboardManager::addRecord(const char* playerName, const char* gameName, int score) {
    if (recordCount >= MAX_RECORDS) return;
    copyStr(records[recordCount].playerName, playerName, 50);
    copyStr(records[recordCount].gameName, gameName, 50);
    records[recordCount].score = score;
    recordCount++;
    sortRecords();
    saveToFile();
}

void LeaderboardManager::sortRecords() {
    for (int i = 0; i < recordCount - 1; i++) {
        for (int j = 0; j < recordCount - i - 1; j++) {
            if (records[j].score < records[j + 1].score) {
                LeaderboardRecord temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}

void LeaderboardManager::saveToFile() {
    // Format: playerName,gameName,score\n
    char buffer[10000];
    int idx = 0;

    for (int i = 0; i < recordCount; i++) {
        // player name
        int ni = 0;
        while (records[i].playerName[ni] && idx < 9990)
            buffer[idx++] = records[i].playerName[ni++];
        buffer[idx++] = ',';

        // game name
        int gi = 0;
        while (records[i].gameName[gi] && idx < 9990)
            buffer[idx++] = records[i].gameName[gi++];
        buffer[idx++] = ',';

        // score
        char scoreStr[20];
        intToStr(scoreStr, records[i].score);
        int si = 0;
        while (scoreStr[si] && idx < 9990)
            buffer[idx++] = scoreStr[si++];

        buffer[idx++] = '\n';
    }
    buffer[idx] = '\0';
    fileManager.writeToFile(filename, buffer, false);
}

void LeaderboardManager::loadFromFile() {
    if (!fileManager.fileExists(filename)) return;

    char buffer[10000];
    int len = fileManager.readFromFile(filename, buffer, 10000);
    if (len == 0) return;

    recordCount = 0;
    int i = 0;
    while (i < len && recordCount < MAX_RECORDS) {
        // Read player name
        int pi = 0;
        while (i < len && buffer[i] != ',' && buffer[i] != '\n' && pi < 49)
            records[recordCount].playerName[pi++] = buffer[i++];
        records[recordCount].playerName[pi] = '\0';
        if (buffer[i] == ',') i++;

        // Read game name
        int gi = 0;
        while (i < len && buffer[i] != ',' && buffer[i] != '\n' && gi < 49)
            records[recordCount].gameName[gi++] = buffer[i++];
        records[recordCount].gameName[gi] = '\0';
        if (buffer[i] == ',') i++;

        // Read score
        records[recordCount].score = strToInt(buffer, i);

        // Skip newline
        if (i < len && buffer[i] == '\n') i++;

        if (records[recordCount].playerName[0] != '\0')
            recordCount++;
    }
}

void LeaderboardManager::displayLeaderboard(sf::RenderWindow& window, sf::Font& font) {
    // Title
    sf::Text title;
    title.setFont(font);
    title.setString("LEADERBOARD");
    title.setCharacterSize(48);
    title.setFillColor(sf::Color(255, 200, 50));
    title.setPosition(512 - title.getLocalBounds().width / 2, 40);
    window.draw(title);

    // Headers
    sf::Text header;
    header.setFont(font);
    header.setCharacterSize(22);
    header.setFillColor(sf::Color(150, 150, 150));
    header.setString("Rank");
    header.setPosition(80, 130);
    window.draw(header);
    header.setString("Player");
    header.setPosition(200, 130);
    window.draw(header);
    header.setString("Game");
    header.setPosition(480, 130);
    window.draw(header);
    header.setString("Score");
    header.setPosition(720, 130);
    window.draw(header);

    // Divider
    sf::RectangleShape line(sf::Vector2f(860, 2));
    line.setPosition(80, 158);
    line.setFillColor(sf::Color(80, 80, 80));
    window.draw(line);

    if (recordCount == 0) {
        sf::Text empty;
        empty.setFont(font);
        empty.setString("No records yet. Play some games!");
        empty.setCharacterSize(26);
        empty.setFillColor(sf::Color(150, 150, 150));
        empty.setPosition(512 - empty.getLocalBounds().width / 2, 360);
        window.draw(empty);
        return;
    }

    int display = recordCount < 10 ? recordCount : 10;
    for (int i = 0; i < display; i++) {
        float yPos = 175 + i * 52;

        // Alternating row background
        if (i % 2 == 0) {
            sf::RectangleShape row(sf::Vector2f(860, 46));
            row.setPosition(80, yPos - 6);
            row.setFillColor(sf::Color(30, 30, 50));
            window.draw(row);
        }

        sf::Text entry;
        entry.setFont(font);
        entry.setCharacterSize(24);

        // Rank color
        if (i == 0)      entry.setFillColor(sf::Color(255, 215, 0));
        else if (i == 1) entry.setFillColor(sf::Color(192, 192, 192));
        else if (i == 2) entry.setFillColor(sf::Color(205, 127, 50));
        else             entry.setFillColor(sf::Color::White);

        // Rank number
        char rankStr[5];
        rankStr[0] = '#';
        rankStr[1] = '0' + (i + 1);
        rankStr[2] = '\0';
        entry.setString(rankStr);
        entry.setPosition(80, yPos);
        window.draw(entry);

        entry.setFillColor(sf::Color::White);

        // Player name
        entry.setString(records[i].playerName);
        entry.setPosition(200, yPos);
        window.draw(entry);

        // Game name
        entry.setString(records[i].gameName);
        entry.setPosition(480, yPos);
        window.draw(entry);

        // Score
        char scoreStr[20];
        intToStr(scoreStr, records[i].score);
        entry.setString(scoreStr);
        entry.setPosition(720, yPos);
        window.draw(entry);
    }

    sf::Text hint;
    hint.setFont(font);
    hint.setString("ESC: Return to Menu");
    hint.setCharacterSize(20);
    hint.setFillColor(sf::Color(120, 120, 120));
    hint.setPosition(512 - hint.getLocalBounds().width / 2, 710);
    window.draw(hint);
}

int LeaderboardManager::getRecordCount() { return recordCount; }

LeaderboardRecord LeaderboardManager::getRecord(int index) {
    return records[index];
}