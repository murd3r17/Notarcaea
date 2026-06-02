#ifndef USERDATA_H
#define USERDATA_H

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <fstream>
#include <iostream>

struct UserScore {
    std::string username;
    std::string songName;
    int score;
    int pureCount;
    int farCount;
    int lostCount;
    int maxCombo;
    double accuracy;
};

class UserManager {
private:
    std::string currentUser;
    std::map<std::string, std::vector<UserScore>> userScores;
    std::string dataFile = "userdata.txt";

public:
    UserManager();  // ??????????
    void setCurrentUser(const std::string& username);
    std::string getCurrentUser() const;
    void saveScore(const std::string& songName, int score, int pureCount, int farCount, int lostCount, int maxCombo, double accuracy);
    std::vector<UserScore> getUserScores(const std::string& username) const;
    std::vector<UserScore> getSongRanking(const std::string& songName) const;
    bool hasScoreForSong(const std::string& username, const std::string& songName) const;
    std::vector<std::string> getAllUsers() const;

    // ?????????????????
    void saveToFile();
    void loadFromFile();
};

#endif