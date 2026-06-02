#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <map>
#include <cmath>
#include <fstream>
#include <sstream>
#include "parser.h"
#include "userdata.h"
#include <algorithm>

// ??????????????????
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#else
#include <dirent.h>
#include <unistd.h>
#endif

// ??????
int offset_minus = 1;
UserManager userManager;

// ?????????????????
std::vector<std::string> listDirectories(const std::string& path) {
    std::vector<std::string> dirs;
#ifdef _WIN32
    std::string searchPath = path + "\\*";
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            std::string name = findData.cFileName;
            if (name != "." && name != ".." && (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                dirs.push_back(name);
            }
        } while (FindNextFileA(hFind, &findData));
        FindClose(hFind);
    }
#else
    DIR* dir = opendir(path.c_str());
    if (dir) {
        struct dirent* entry;
        while ((entry = readdir(dir)) != nullptr) {
            if (entry->d_type == DT_DIR) {
                std::string name = entry->d_name;
                if (name != "." && name != "..") {
                    dirs.push_back(name);
                }
            }
        }
        closedir(dir);
    }
#endif
    return dirs;
}

bool fileExists(const std::string& filename) {
    std::ifstream f(filename.c_str());
    return f.good();
}

// ???????????
struct Noteingame {
    sf::Sprite sprite;
    int ifdrag = 0;
};

struct TrackKeyState {
    bool wasPressed = false;
};

struct Song {
    std::string name;
    std::string chartPath;
};

// ???????
std::string loginScreen(sf::RenderWindow& window) {
    sf::Font font;
    if (!font.loadFromFile("comicz.ttf")) {
        std::cerr << "Cannot load font file comicz.ttf" << std::endl;
        return "";
    }

    std::string username = "";
    bool inputActive = true;

    sf::Text titleText;
    titleText.setFont(font);
    titleText.setString("Notarcaea");
    titleText.setCharacterSize(60);
    titleText.setFillColor(sf::Color::Yellow);
    titleText.setStyle(sf::Text::Bold);

    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin(titleBounds.width / 2, titleBounds.height / 2);
    titleText.setPosition(window.getSize().x / 2.0f, 150);

    sf::Text promptText;
    promptText.setFont(font);
    promptText.setString("Enter Playername:");
    promptText.setCharacterSize(30);
    promptText.setFillColor(sf::Color::White);

    sf::FloatRect promptBounds = promptText.getLocalBounds();
    promptText.setOrigin(promptBounds.width / 2, promptBounds.height / 2);
    promptText.setPosition(window.getSize().x / 2.0f, 250);

    sf::Text inputText;
    inputText.setFont(font);
    inputText.setCharacterSize(35);
    inputText.setFillColor(sf::Color::Green);

    sf::RectangleShape inputBox(sf::Vector2f(400, 50));
    inputBox.setFillColor(sf::Color::Transparent);
    inputBox.setOutlineThickness(2);
    inputBox.setOutlineColor(sf::Color::White);

    sf::FloatRect inputBounds = inputBox.getLocalBounds();
    inputBox.setOrigin(inputBounds.width / 2, inputBounds.height / 2);
    inputBox.setPosition(window.getSize().x / 2.0f, 320);

    inputText.setPosition(window.getSize().x / 2.0f - 190, 305);

    sf::Text confirmText;
    confirmText.setFont(font);
    confirmText.setString("Press ENTER to Continue");
    confirmText.setCharacterSize(25);
    confirmText.setFillColor(sf::Color::Cyan);

    sf::FloatRect confirmBounds = confirmText.getLocalBounds();
    confirmText.setOrigin(confirmBounds.width / 2, confirmBounds.height / 2);
    confirmText.setPosition(window.getSize().x / 2.0f, 400);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return "";
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Enter) {
                    if (!username.empty()) {
                        userManager.setCurrentUser(username);
                        return username;
                    }
                }
                else if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                    return "";
                }
            }

            if (event.type == sf::Event::TextEntered && inputActive) {
                if (event.text.unicode == '\b') {
                    if (!username.empty()) {
                        username.pop_back();
                    }
                }
                else if (event.text.unicode < 128 && event.text.unicode != '\r' && event.text.unicode != '\n') {
                    if (username.length() < 15) {
                        username += static_cast<char>(event.text.unicode);
                    }
                }
            }
        }

        inputText.setString(username + (inputActive ? "|" : ""));

        window.clear(sf::Color::Black);
        window.draw(titleText);
        window.draw(promptText);
        window.draw(inputBox);
        window.draw(inputText);
        window.draw(confirmText);
        window.display();
    }

    return "";
}

// ?????
enum class MainMenuOption {
    START_GAME,
    VIEW_RANKING,
    EXIT
};

MainMenuOption mainMenu(sf::RenderWindow& window) {
    window.setView(window.getDefaultView());

    sf::Font font;
    if (!font.loadFromFile("comicz.ttf")) {
        std::cerr << "Cannot load font file comicz.ttf" << std::endl;
        return MainMenuOption::EXIT;
    }

    sf::Text titleText;
    titleText.setFont(font);
    titleText.setString("Notarcaea");
    titleText.setCharacterSize(60);
    titleText.setFillColor(sf::Color::Yellow);
    titleText.setStyle(sf::Text::Bold);

    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin(titleBounds.width / 2, titleBounds.height / 2);
    titleText.setPosition(window.getSize().x / 2.0f, 150);

    std::vector<sf::Text> menuOptions;
    std::vector<std::string> optionTexts = { "Start Game", "View Ranking", "Exit" };

    for (size_t i = 0; i < optionTexts.size(); ++i) {
        sf::Text option;
        option.setFont(font);
        option.setString(optionTexts[i]);
        option.setCharacterSize(40);
        option.setFillColor(sf::Color::White);

        sf::FloatRect bounds = option.getLocalBounds();
        option.setOrigin(bounds.width / 2, bounds.height / 2);
        option.setPosition(window.getSize().x / 2.0f, 300 + i * 80);

        menuOptions.push_back(option);
    }

    int selectedOption = 0;
    menuOptions[selectedOption].setFillColor(sf::Color::Green);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return MainMenuOption::EXIT;
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up) {
                    selectedOption = (selectedOption - 1 + menuOptions.size()) % menuOptions.size();
                    for (size_t i = 0; i < menuOptions.size(); ++i) {
                        menuOptions[i].setFillColor(i == selectedOption ? sf::Color::Green : sf::Color::White);
                    }
                }
                else if (event.key.code == sf::Keyboard::Down) {
                    selectedOption = (selectedOption + 1) % menuOptions.size();
                    for (size_t i = 0; i < menuOptions.size(); ++i) {
                        menuOptions[i].setFillColor(i == selectedOption ? sf::Color::Green : sf::Color::White);
                    }
                }
                else if (event.key.code == sf::Keyboard::Enter) {
                    switch (selectedOption) {
                    case 0: return MainMenuOption::START_GAME;
                    case 1: return MainMenuOption::VIEW_RANKING;
                    case 2: return MainMenuOption::EXIT;
                    }
                }
            }
        }

        window.clear(sf::Color::Black);
        window.draw(titleText);
        for (const auto& option : menuOptions) {
            window.draw(option);
        }

        sf::Text userText;
        userText.setFont(font);
        userText.setString("User: " + userManager.getCurrentUser());
        userText.setCharacterSize(20);
        userText.setFillColor(sf::Color(150, 150, 150));
        userText.setPosition(10, 10);
        window.draw(userText);

        sf::Text hintText;
        hintText.setFont(font);
        hintText.setString("Use UP/DOWN to select, ENTER to confirm");
        hintText.setCharacterSize(20);
        hintText.setFillColor(sf::Color(150, 150, 150));
        hintText.setPosition(10, window.getSize().y - 30);
        window.draw(hintText);

        window.display();
    }

    return MainMenuOption::EXIT;
}

// ??????????????????????????????
std::vector<Song> getSongList() {
    std::vector<Song> songs;
    std::vector<std::string> folders = listDirectories("songs");
    std::sort(folders.begin(), folders.end());

    for (const auto& folderName : folders) {
        std::string chartPath = "songs/" + folderName + "/chart.txt";
        if (fileExists(chartPath)) {
            Song song;
            song.name = folderName;
            song.chartPath = chartPath;
            songs.push_back(song);
            std::cout << "Found song: " << folderName << " at " << chartPath << std::endl;
        }
        else {
            std::cout << "Skipping folder " << folderName << " - chart.txt not found" << std::endl;
        }
    }

    if (songs.empty() && fileExists("chart.txt")) {
        Song defaultSong;
        defaultSong.name = "Default Song";
        defaultSong.chartPath = "chart.txt";
        songs.push_back(defaultSong);
        std::cout << "Using default chart" << std::endl;
    }

    std::cout << "Total songs found: " << songs.size() << std::endl;
    return songs;
}

int songSelectMenu(sf::RenderWindow& window) {
    sf::Font font;
    if (!font.loadFromFile("comicz.ttf")) {
        std::cerr << "Cannot load font file comicz.ttf" << std::endl;
        return -1;
    }

    std::vector<Song> songs = getSongList();
    const std::string& currentUser = userManager.getCurrentUser();

    std::cout << "Song select menu: Found " << songs.size() << " songs" << std::endl;
    for (size_t i = 0; i < songs.size(); ++i) {
        std::cout << "Song " << i << ": " << songs[i].name << std::endl;
    }

    // ???????????
    sf::View view = window.getDefaultView();
    float totalHeight = songs.size() * 120 + 200; // ????????
    float scrollOffset = 0.0f;
    const float scrollSpeed = 30.0f;
    const float windowHeight = static_cast<float>(window.getSize().y);

    // ???? - ???????????
    sf::Text titleText;
    titleText.setFont(font);
    titleText.setString("Select Song");
    titleText.setCharacterSize(50);
    titleText.setFillColor(sf::Color::Yellow);
    titleText.setStyle(sf::Text::Bold);

    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin(titleBounds.width / 2, titleBounds.height / 2);
    titleText.setPosition(window.getSize().x / 2.0f, 50);

    // ??????
    sf::Text backText;
    backText.setFont(font);
    backText.setString("Back to Main Menu");
    backText.setCharacterSize(30);
    backText.setFillColor(sf::Color::White);

    sf::FloatRect backBounds = backText.getLocalBounds();
    backText.setOrigin(backBounds.width / 2, backBounds.height / 2);
    backText.setPosition(window.getSize().x / 2.0f, totalHeight - 50);

    int selectedIndex = 0;

    auto restoreViewAndReturn = [&](int value) -> int {
        window.setView(window.getDefaultView());
        return value;
    };

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return restoreViewAndReturn(-1);
            }

            // ???????
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    return restoreViewAndReturn(-1);
                }
                else if (event.key.code == sf::Keyboard::Up) {
                    selectedIndex = (selectedIndex - 1 + songs.size()) % songs.size();
                    // ?????????????????
                    float itemTop = selectedIndex * 120 + 100 - scrollOffset;
                    if (itemTop < 100) {
                        scrollOffset = selectedIndex * 120;
                    }
                    else if (itemTop + 100 > windowHeight - 100) {
                        scrollOffset = selectedIndex * 120 + 100 - (windowHeight - 100);
                    }
                }
                else if (event.key.code == sf::Keyboard::Down) {
                    selectedIndex = (selectedIndex + 1) % songs.size();
                    // ?????????????????
                    float itemTop = selectedIndex * 120 + 100 - scrollOffset;
                    if (itemTop < 100) {
                        scrollOffset = selectedIndex * 120;
                    }
                    else if (itemTop + 100 > windowHeight - 100) {
                        scrollOffset = selectedIndex * 120 + 100 - (windowHeight - 100);
                    }
                }
                else if (event.key.code == sf::Keyboard::Enter) {
                    if (selectedIndex < songs.size()) {
                        return restoreViewAndReturn(static_cast<int>(selectedIndex));
                    }
                }
                else if (event.key.code == sf::Keyboard::PageUp) {
                    scrollOffset -= windowHeight * 0.8f;
                }
                else if (event.key.code == sf::Keyboard::PageDown) {
                    scrollOffset += windowHeight * 0.8f;
                }
            }

            // ????????? - ??????
            if (event.type == sf::Event::MouseWheelScrolled) {
                if (event.mouseWheelScroll.wheel == sf::Mouse::VerticalWheel) {
                    scrollOffset -= event.mouseWheelScroll.delta * scrollSpeed;
                }
            }

            // ?????
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    // ???????????????????
                    sf::Vector2f mousePos = window.mapPixelToCoords(
                        sf::Vector2i(event.mouseButton.x, event.mouseButton.y), view);

                    // ???????????????
                    sf::FloatRect backButtonRect(
                        backText.getPosition().x - backBounds.width / 2,
                        backText.getPosition().y - backBounds.height / 2,
                        backBounds.width,
                        backBounds.height
                    );
                    if (backButtonRect.contains(mousePos)) {
                        return restoreViewAndReturn(-1);
                    }

                    for (size_t i = 0; i < songs.size(); ++i) {
                        float itemTop = i * 120 + 100;
                        sf::FloatRect itemRect(20, itemTop, window.getSize().x - 40, 100);

                        if (itemRect.contains(mousePos)) {
                            return restoreViewAndReturn(static_cast<int>(i));
                        }
                    }
                }
            }
        }

        // ???????????
        float maxScroll = std::max(0.0f, totalHeight - windowHeight);
        scrollOffset = std::max(0.0f, std::min(scrollOffset, maxScroll));

        // ??????? - ??????
        view.setCenter(window.getSize().x / 2.0f, windowHeight / 2.0f + scrollOffset);
        window.setView(view);

        window.clear(sf::Color(30, 30, 40)); // ?????????

        // ?????????????????- ?????????
        sf::View defaultView = window.getDefaultView();
        window.setView(defaultView);
        window.draw(titleText);
        window.setView(view);

        // ??????????????
        for (size_t i = 0; i < songs.size(); ++i) {
            float itemTop = i * 120 + 100;

            // ???????????????????????????
            if (itemTop + 100 < scrollOffset || itemTop > scrollOffset + windowHeight) {
                continue;
            }

            bool hasPlayed = userManager.hasScoreForSong(currentUser, songs[i].name);
            bool isSelected = (i == selectedIndex);

            sf::RectangleShape itemBackground(sf::Vector2f(window.getSize().x - 40, 100));
            itemBackground.setPosition(20, itemTop);

            if (isSelected) {
                itemBackground.setFillColor(sf::Color(70, 70, 90));
                itemBackground.setOutlineColor(sf::Color(100, 100, 200));
            }
            else {
                itemBackground.setFillColor(sf::Color(50, 50, 70));
                itemBackground.setOutlineColor(sf::Color(80, 80, 100));
            }

            itemBackground.setOutlineThickness(2);
            window.draw(itemBackground);

            float leftSectionWidth = (window.getSize().x - 40) * 0.25f;

            sf::RectangleShape leftBackground(sf::Vector2f(leftSectionWidth, 100));
            leftBackground.setPosition(20, itemTop);
            leftBackground.setFillColor(sf::Color(40, 40, 60));
            window.draw(leftBackground);

            float diamondSize = 40.0f;
            float diamondX = 20 + leftSectionWidth / 2;
            float diamondY = itemTop + 50;
            sf::Color diamondColor = hasPlayed ? sf::Color::Yellow : sf::Color(128, 128, 128);

            sf::RectangleShape diamond(sf::Vector2f(diamondSize, diamondSize));
            diamond.setFillColor(diamondColor);
            diamond.setOrigin(diamondSize / 2, diamondSize / 2);
            diamond.setPosition(diamondX, diamondY);
            diamond.setRotation(45);
            window.draw(diamond);

            float rightSectionX = 20 + leftSectionWidth;
            float rightSectionWidth = (window.getSize().x - 40) * 0.75f;

            sf::Text songNameText;
            songNameText.setFont(font);
            songNameText.setString(songs[i].name);
            songNameText.setCharacterSize(28);
            songNameText.setFillColor(sf::Color::White);
            songNameText.setPosition(rightSectionX + 20, itemTop + 20);
            window.draw(songNameText);

            float buttonWidth = 120;
            float buttonHeight = 40;
            float buttonX = rightSectionX + rightSectionWidth - buttonWidth - 20;
            float buttonY = itemTop + 50;

            sf::RectangleShape startButton(sf::Vector2f(buttonWidth, buttonHeight));
            startButton.setPosition(buttonX, buttonY);
            startButton.setFillColor(isSelected ? sf::Color(30, 100, 200) : sf::Color(50, 150, 255));
            startButton.setOutlineColor(isSelected ? sf::Color(100, 180, 255) : sf::Color(80, 160, 240));
            startButton.setOutlineThickness(2);
            window.draw(startButton);

            sf::Text startText;
            startText.setFont(font);
            startText.setString("START");
            startText.setCharacterSize(20);
            startText.setFillColor(sf::Color::White);
            sf::FloatRect startTextBounds = startText.getLocalBounds();
            startText.setOrigin(startTextBounds.width / 2, startTextBounds.height / 2);
            startText.setPosition(buttonX + buttonWidth / 2, buttonY + buttonHeight / 2);
            window.draw(startText);
        }

        // ?????????
        window.draw(backText);

        // ???????????????????
        if (totalHeight > windowHeight) {
            float scrollbarWidth = 10.0f;
            float scrollbarHeight = (windowHeight / totalHeight) * windowHeight;
            float scrollbarY = (scrollOffset / totalHeight) * windowHeight;

            sf::RectangleShape scrollbarBackground(sf::Vector2f(scrollbarWidth, windowHeight));
            scrollbarBackground.setPosition(window.getSize().x - scrollbarWidth - 5, 0);
            scrollbarBackground.setFillColor(sf::Color(80, 80, 80));
            window.draw(scrollbarBackground);

            sf::RectangleShape scrollbar(sf::Vector2f(scrollbarWidth, scrollbarHeight));
            scrollbar.setPosition(window.getSize().x - scrollbarWidth - 5, scrollbarY);
            scrollbar.setFillColor(sf::Color(150, 150, 150));
            window.draw(scrollbar);
        }

        // ?????????????????????
        window.setView(defaultView);
        sf::Text hintText;
        hintText.setFont(font);
        hintText.setString("Use UP/DOWN to navigate, ENTER to select, Mouse Wheel to scroll, ESC to go back");
        hintText.setCharacterSize(16);
        hintText.setFillColor(sf::Color(150, 150, 150));
        hintText.setPosition(10, window.getSize().y - 30);
        window.draw(hintText);

        window.setView(view);
        window.display();
    }

    return restoreViewAndReturn(-1);
}

void showRanking(sf::RenderWindow& window) {
    sf::Font font;
    if (!font.loadFromFile("comicz.ttf")) {
        std::cerr << "Cannot load font file comicz.ttf" << std::endl;
        return;
    }

    sf::View view = window.getDefaultView();
    const float windowHeight = static_cast<float>(window.getSize().y);
    float scrollOffset = 0.0f;
    const float scrollSpeed = 30.0f;
    const float contentTop = 100.0f;

    auto calcTotalHeight = [&]() -> float {
        std::vector<Song> songs = getSongList();
        float height = contentTop + 100.0f;
        for (const auto& song : songs) {
            auto ranking = userManager.getSongRanking(song.name);
            height += 30.0f;
            height += ranking.empty() ? 25.0f : static_cast<float>(std::min(ranking.size(), size_t(5))) * 25.0f;
            height += 10.0f;
        }
        return height;
    };

    auto restoreViewAndExit = [&]() {
        window.setView(window.getDefaultView());
    };

    while (window.isOpen()) {
        std::vector<Song> songs = getSongList();
        float totalHeight = calcTotalHeight();

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                restoreViewAndExit();
                return;
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    restoreViewAndExit();
                    return;
                }
                if (event.key.code == sf::Keyboard::PageUp) {
                    scrollOffset -= windowHeight * 0.8f;
                }
                else if (event.key.code == sf::Keyboard::PageDown) {
                    scrollOffset += windowHeight * 0.8f;
                }
            }
            if (event.type == sf::Event::MouseWheelScrolled) {
                if (event.mouseWheelScroll.wheel == sf::Mouse::VerticalWheel) {
                    scrollOffset -= event.mouseWheelScroll.delta * scrollSpeed;
                }
            }
        }

        float maxScroll = std::max(0.0f, totalHeight - windowHeight);
        scrollOffset = std::max(0.0f, std::min(scrollOffset, maxScroll));

        view.setCenter(window.getSize().x / 2.0f, windowHeight / 2.0f + scrollOffset);
        window.setView(view);

        window.clear(sf::Color(20, 20, 30));

        sf::View defaultView = window.getDefaultView();
        window.setView(defaultView);

        sf::Text titleText;
        titleText.setFont(font);
        titleText.setString("Ranking");
        titleText.setCharacterSize(50);
        titleText.setFillColor(sf::Color::Yellow);
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setOrigin(titleBounds.width / 2, titleBounds.height / 2);
        titleText.setPosition(window.getSize().x / 2.0f, 50);
        window.draw(titleText);

        window.setView(view);

        float yPos = contentTop;
        for (const auto& song : songs) {
            auto ranking = userManager.getSongRanking(song.name);
            float blockHeight = 30.0f + (ranking.empty() ? 25.0f : static_cast<float>(std::min(ranking.size(), size_t(5))) * 25.0f) + 10.0f;

            if (yPos + blockHeight < scrollOffset || yPos > scrollOffset + windowHeight) {
                yPos += blockHeight;
                continue;
            }

            sf::Text songTitle;
            songTitle.setFont(font);
            songTitle.setString(song.name + ":");
            songTitle.setCharacterSize(25);
            songTitle.setFillColor(sf::Color::Cyan);
            songTitle.setPosition(50, yPos);
            window.draw(songTitle);
            yPos += 30.0f;

            if (ranking.empty()) {
                sf::Text noDataText;
                noDataText.setFont(font);
                noDataText.setString("No records yet");
                noDataText.setCharacterSize(20);
                noDataText.setFillColor(sf::Color(128, 128, 128));
                noDataText.setPosition(80, yPos);
                window.draw(noDataText);
                yPos += 25.0f;
            }
            else {
                for (size_t i = 0; i < std::min(ranking.size(), size_t(5)); ++i) {
                    const auto& record = ranking[i];
                    sf::Text recordText;
                    recordText.setFont(font);
                    recordText.setString(std::to_string(i + 1) + ". " + record.username + " - Score: " +
                        std::to_string(record.score) + " (Acc: " +
                        std::to_string(static_cast<int>(record.accuracy * 100)) + "%)");
                    recordText.setCharacterSize(20);
                    recordText.setFillColor(sf::Color::White);
                    recordText.setPosition(80, yPos);
                    window.draw(recordText);
                    yPos += 25.0f;
                }
            }

            yPos += 10.0f;
        }

        if (totalHeight > windowHeight) {
            float scrollbarWidth = 10.0f;
            float scrollbarHeight = (windowHeight / totalHeight) * windowHeight;
            float scrollbarY = (scrollOffset / totalHeight) * windowHeight;

            sf::RectangleShape scrollbarBackground(sf::Vector2f(scrollbarWidth, windowHeight));
            scrollbarBackground.setPosition(window.getSize().x - scrollbarWidth - 5, 0);
            scrollbarBackground.setFillColor(sf::Color(80, 80, 80));
            window.draw(scrollbarBackground);

            sf::RectangleShape scrollbar(sf::Vector2f(scrollbarWidth, scrollbarHeight));
            scrollbar.setPosition(window.getSize().x - scrollbarWidth - 5, scrollbarY);
            scrollbar.setFillColor(sf::Color(150, 150, 150));
            window.draw(scrollbar);
        }

        window.setView(defaultView);
        sf::Text hintText;
        hintText.setFont(font);
        hintText.setString("Mouse Wheel / Page Up/Down to scroll, ESC to go back");
        hintText.setCharacterSize(16);
        hintText.setFillColor(sf::Color(150, 150, 150));
        hintText.setPosition(10, window.getSize().y - 30);
        window.draw(hintText);

        window.display();
    }

    restoreViewAndExit();
}

// ??????????
enum class ResultOption {
    EXIT_TO_LOGIN,
    CONTINUE_GAME,
    VIEW_RANKING
};

ResultOption showResultScreen(sf::RenderWindow& window, const std::string& songName, int score, int pureCount,
    int farCount, int lostCount, int maxCombo, double accuracy) {
    sf::Font font;
    if (!font.loadFromFile("comicz.ttf")) {
        std::cerr << "Cannot load font file comicz.ttf" << std::endl;
        return ResultOption::EXIT_TO_LOGIN;
    }

    userManager.saveScore(songName, score, pureCount, farCount, lostCount, maxCombo, accuracy);

    sf::Text titleText;
    titleText.setFont(font);
    titleText.setString(songName + " Complete!");  // ?? ?????????????????
    titleText.setCharacterSize(40);
    titleText.setFillColor(sf::Color::Yellow);

    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin(titleBounds.width / 2, titleBounds.height / 2);
    titleText.setPosition(window.getSize().x / 2.0f, 100);

    // ???????????
    std::vector<sf::Text> resultTexts;
    std::vector<std::string> resultLabels = {
        "Score: " + std::to_string(score),
        "Pure: " + std::to_string(pureCount),
        "Far: " + std::to_string(farCount),
        "Lost: " + std::to_string(lostCount),
        "Max Combo: " + std::to_string(maxCombo),
        "Accuracy: " + std::to_string(static_cast<int>(accuracy * 100)) + "%"
    };

    for (size_t i = 0; i < resultLabels.size(); ++i) {
        sf::Text text;
        text.setFont(font);
        text.setString(resultLabels[i]);
        text.setCharacterSize(30);
        text.setFillColor(sf::Color::White);

        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.width / 2, bounds.height / 2);
        text.setPosition(window.getSize().x / 2.0f, 180 + i * 40);

        resultTexts.push_back(text);
    }

    // ???
    std::vector<sf::Text> optionTexts;
    std::vector<std::string> options = { "Exit to Login", "Continue Game", "View Ranking" };

    for (size_t i = 0; i < options.size(); ++i) {
        sf::Text option;
        option.setFont(font);
        option.setString(options[i]);
        option.setCharacterSize(35);
        option.setFillColor(sf::Color::White);

        sf::FloatRect bounds = option.getLocalBounds();
        option.setOrigin(bounds.width / 2, bounds.height / 2);
        option.setPosition(window.getSize().x / 2.0f, 450 + i * 60);

        optionTexts.push_back(option);
    }

    int selectedOption = 0;
    optionTexts[selectedOption].setFillColor(sf::Color::Green);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return ResultOption::EXIT_TO_LOGIN;
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up) {
                    selectedOption = (selectedOption - 1 + optionTexts.size()) % optionTexts.size();
                    for (size_t i = 0; i < optionTexts.size(); ++i) {
                        optionTexts[i].setFillColor(i == selectedOption ? sf::Color::Green : sf::Color::White);
                    }
                }
                else if (event.key.code == sf::Keyboard::Down) {
                    selectedOption = (selectedOption + 1) % optionTexts.size();
                    for (size_t i = 0; i < optionTexts.size(); ++i) {
                        optionTexts[i].setFillColor(i == selectedOption ? sf::Color::Green : sf::Color::White);
                    }
                }
                else if (event.key.code == sf::Keyboard::Enter) {
                    switch (selectedOption) {
                    case 0: return ResultOption::EXIT_TO_LOGIN;
                    case 1: return ResultOption::CONTINUE_GAME;
                    case 2: return ResultOption::VIEW_RANKING;
                    }
                }
            }
        }

        window.clear(sf::Color::Black);
        window.draw(titleText);
        for (const auto& text : resultTexts) {
            window.draw(text);
        }
        for (const auto& option : optionTexts) {
            window.draw(option);
        }
        window.display();
    }

    return ResultOption::EXIT_TO_LOGIN;
}

// ?????????????????????????????????
void runGameWithChart(sf::RenderWindow& window, const std::string& chartPath, const std::string& songName) {
    ChartParser parser(chartPath);
    if (!parser.parse()) {
        std::cerr << "Failed to parse chart: " << chartPath << std::endl;
        return;
    }

    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 1250;
    window.create(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Notarcaea - " + songName,
        sf::Style::Titlebar | sf::Style::Close);
    window.setVerticalSyncEnabled(false);
    window.setFramerateLimit(120);

    // ???????
    constexpr int NUM_TRACKS = 4;
    const float TRACK_WIDTH = static_cast<float>(WINDOW_WIDTH) / NUM_TRACKS;
    std::vector<sf::RectangleShape> tracks(NUM_TRACKS);

    for (int i = 0; i < NUM_TRACKS; ++i) {
        sf::RectangleShape track(sf::Vector2f(TRACK_WIDTH - 2, static_cast<float>(WINDOW_HEIGHT)));
        track.setPosition(i * TRACK_WIDTH + 1, 0);
        track.setFillColor(sf::Color::Transparent);
        track.setOutlineThickness(2);
        track.setOutlineColor(sf::Color(100, 100, 100));
        tracks[i] = track;
    }

    sf::RectangleShape judgeLine(sf::Vector2f(WINDOW_WIDTH, 5));
    judgeLine.setPosition(0.f, static_cast<float>(WINDOW_HEIGHT - 50));
    judgeLine.setFillColor(sf::Color::Red);

    // ????????
    const float NOTE_WIDTH = TRACK_WIDTH - 20;
    const float NOTE_HEIGHT = 30.0f;
    std::map<int, sf::Texture> noteTextures;
    if (!noteTextures[0].loadFromFile("note.png")) return;
    if (!noteTextures[1].loadFromFile("drag.png")) return;

    const std::vector<Note>& chartData = parser.getNotes();
    std::vector<Noteingame> notesingame;

    // ???????
    int hitCount = 0;
    int pureCount = 0;
    int farCount = 0;
    int lostCount = 0;
    int maxCombo = 0;
    int currentCombo = 0;
    int totalScore = 0;

    constexpr float BASE_SPEED = 600.0f;
    constexpr float GLOBAL_SPEED = 4.0f;
    const float NOTE_SPEED = BASE_SPEED * GLOBAL_SPEED;
    sf::Clock clock;

    // ???????
    std::string soundFile = parser.getSound();
    size_t lastSlash = chartPath.find_last_of("/\\");
    std::string songFolder = (lastSlash != std::string::npos) ? chartPath.substr(0, lastSlash) : "";
    std::string fullSoundPath = songFolder.empty() ? soundFile : songFolder + "/" + soundFile;

    // ????????
    float startYOffset = -NOTE_HEIGHT;
    float currentspawntime;
    if (offset_minus == 1) {
        currentspawntime = ((-parser.getOffset() + 0) / 1000);
    }
    else {
        currentspawntime = ((parser.getOffset() + 0) / 1000);
    }

    for (const auto& notess : chartData) {
        startYOffset -= (notess.beat.time - currentspawntime) * NOTE_SPEED;
        currentspawntime = notess.beat.time;
        Noteingame note2;
        sf::Texture& texture = noteTextures[notess.ifdrag];
        sf::Vector2u texSize = texture.getSize();

        float scaleX = NOTE_WIDTH / texSize.x;
        float scaleY = NOTE_HEIGHT / texSize.y;

        note2.sprite.setTexture(texture);
        note2.sprite.setScale(scaleX, scaleY);
        note2.sprite.setPosition(notess.column * TRACK_WIDTH + 10, startYOffset);
        note2.ifdrag = notess.ifdrag;
        notesingame.emplace_back(note2);
    }

    constexpr float MS_RANGE = 100.0f;
    float pixelsPerMs = 0.0f;
    float judgeAreaHeight = 0.0f;

    bool keyPressed[NUM_TRACKS] = { false };
    std::vector<TrackKeyState> trackKeyStates(NUM_TRACKS);

    // ???????
    sf::Music music;
    if (!music.openFromFile(fullSoundPath)) {
        std::cerr << "Failed to load sound file: " << fullSoundPath << std::endl;
        return;
    }
    music.play();

    // ????
    sf::Font comboFont;
    if (!comboFont.loadFromFile("comicz.ttf")) {
        std::cerr << "Failed to load font: comicz.ttf" << std::endl;
        return;
    }

    // ????????
    while (window.isOpen()) {
        pixelsPerMs = (BASE_SPEED * GLOBAL_SPEED) / 1000.0f;
        judgeAreaHeight = MS_RANGE * pixelsPerMs * 2;

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::D) keyPressed[0] = true;
                if (event.key.code == sf::Keyboard::F) keyPressed[1] = true;
                if (event.key.code == sf::Keyboard::J) keyPressed[2] = true;
                if (event.key.code == sf::Keyboard::K) keyPressed[3] = true;
                if (event.key.code == sf::Keyboard::Escape) {
                    return;
                }
            }
            if (event.type == sf::Event::KeyReleased) {
                if (event.key.code == sf::Keyboard::D) keyPressed[0] = false;
                if (event.key.code == sf::Keyboard::F) keyPressed[1] = false;
                if (event.key.code == sf::Keyboard::J) keyPressed[2] = false;
                if (event.key.code == sf::Keyboard::K) keyPressed[3] = false;
            }
        }

        float deltaTime = clock.restart().asSeconds();

        // ????????????
        for (auto it = notesingame.begin(); it != notesingame.end();) {
            it->sprite.move(0, BASE_SPEED * GLOBAL_SPEED * deltaTime);
            float y = it->sprite.getPosition().y;
            float judgeY = static_cast<float>(WINDOW_HEIGHT - 50);

            if (y > judgeY + MS_RANGE * pixelsPerMs) {
                lostCount++;
                currentCombo = 0;
                it = notesingame.erase(it);
            }
            else {
                ++it;
            }
        }

        // ????????
        float judgeY = static_cast<float>(WINDOW_HEIGHT - 50);

        for (int trackIndex = 0; trackIndex < NUM_TRACKS; ++trackIndex) {
            bool isPressed = keyPressed[trackIndex];

            if (!trackKeyStates[trackIndex].wasPressed && isPressed) {
                Noteingame* bestNote = nullptr;
                float bestY = -1e9f;

                for (auto& note : notesingame) {
                    if (note.ifdrag != 0) continue;

                    float x = note.sprite.getPosition().x;
                    int currentTrackIndex = static_cast<int>((x - 10) / TRACK_WIDTH);
                    if (currentTrackIndex != trackIndex) continue;

                    float y = note.sprite.getPosition().y;
                    if (y >= judgeY - judgeAreaHeight / 2 && y <= judgeY + judgeAreaHeight / 2) {
                        if (std::abs(y - judgeY) < std::abs(bestY - judgeY) || bestNote == nullptr) {
                            bestY = y;
                            bestNote = &note;
                        }
                    }
                }

                if (bestNote) {
                    float distanceToJudgeLine = std::abs(bestY - judgeY);
                    float pureRange = judgeAreaHeight * 0.35f;

                    currentCombo++;
                    if (currentCombo > maxCombo) {
                        maxCombo = currentCombo;
                    }

                    // ????????
                    int noteScore = 500 + (currentCombo * 10);
                    totalScore += noteScore;

                    if (distanceToJudgeLine <= pureRange) {
                        pureCount++;
                        totalScore += 100; // Pure????
                    }
                    else {
                        farCount++;
                    }

                    for (auto it = notesingame.begin(); it != notesingame.end(); ++it) {
                        if (&(*it) == bestNote) {
                            notesingame.erase(it);
                            break;
                        }
                    }
                }
            }

            if (isPressed) {
                for (auto it = notesingame.begin(); it != notesingame.end();) {
                    if (it->ifdrag != 1) {
                        ++it;
                        continue;
                    }

                    float x = it->sprite.getPosition().x;
                    int currentTrackIndex = static_cast<int>((x - 10) / TRACK_WIDTH);
                    if (currentTrackIndex != trackIndex) {
                        ++it;
                        continue;
                    }

                    float y = it->sprite.getPosition().y;
                    if (y >= judgeY - judgeAreaHeight / 2 && y <= judgeY + judgeAreaHeight / 2) {
                        float distanceToJudgeLine = std::abs(y - judgeY);
                        float pureRange = judgeAreaHeight * 0.3f;

                        currentCombo++;
                        if (currentCombo > maxCombo) {
                            maxCombo = currentCombo;
                        }

                        int noteScore = 500 + (currentCombo * 10);
                        totalScore += noteScore;

                        if (distanceToJudgeLine <= pureRange) {
                            pureCount++;
                            totalScore += 100;
                        }
                        else {
                            farCount++;
                        }

                        it = notesingame.erase(it);
                    }
                    else {
                        ++it;
                    }
                }
            }

            trackKeyStates[trackIndex].wasPressed = isPressed;
        }

        // ????????????
        if (music.getStatus() == sf::Music::Stopped && notesingame.empty()) {
            break;
        }

        // ???
        window.clear(sf::Color::Black);
        for (const auto& track : tracks) {
            window.draw(track);
        }
        window.draw(judgeLine);
        for (const auto& note : notesingame) {
            window.draw(note.sprite);
        }

        // ???COMBO
        sf::Text comboTitleText;
        comboTitleText.setFont(comboFont);
        comboTitleText.setString("COMBO");
        comboTitleText.setCharacterSize(40);
        comboTitleText.setFillColor(sf::Color::Yellow);

        sf::Text comboCountText;
        comboCountText.setFont(comboFont);
        comboCountText.setString(std::to_string(currentCombo));
        comboCountText.setCharacterSize(80);
        comboCountText.setFillColor(sf::Color::White);

        sf::FloatRect titleBounds = comboTitleText.getLocalBounds();
        sf::FloatRect countBounds = comboCountText.getLocalBounds();
        float totalHeight = titleBounds.height + countBounds.height + 10;

        comboTitleText.setOrigin(titleBounds.left + titleBounds.width / 2.0f, titleBounds.top + titleBounds.height / 2.0f);
        comboCountText.setOrigin(countBounds.left + countBounds.width / 2.0f, countBounds.top + countBounds.height / 2.0f);

        float centerX = static_cast<float>(WINDOW_WIDTH) / 2.0f;
        float centerY = static_cast<float>(WINDOW_HEIGHT) / 2.0f;

        comboTitleText.setPosition(centerX, centerY - totalHeight / 2.0f);
        comboCountText.setPosition(centerX, centerY + 10.0f);

        window.draw(comboTitleText);
        window.draw(comboCountText);

        // ???????
        sf::Text scoreText;
        scoreText.setFont(comboFont);
        scoreText.setString("Score: " + std::to_string(totalScore));
        scoreText.setCharacterSize(25);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition(10, 10);
        window.draw(scoreText);

        window.display();
    }

    // ????????
    double totalNotes = pureCount + farCount + lostCount;
    double accuracy = 0.0;
    if (totalNotes > 0) {
        accuracy = (pureCount + farCount * 0.65) / totalNotes;
    }

    // ??????????
    auto result = showResultScreen(window, songName, totalScore, pureCount, farCount, lostCount, maxCombo, accuracy);

    // ????????????
    switch (result) {
    case ResultOption::EXIT_TO_LOGIN:
        // ???????????????
        break;
    case ResultOption::CONTINUE_GAME:
        // ???????????????
        break;
    case ResultOption::VIEW_RANKING:
        showRanking(window);
        break;
    }
}

// ??????
int main() {
    std::cout << "Program starting..." << std::endl;

    // ??????????????????
    userManager.loadFromFile();

    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 1250;
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Notarcaea");
    window.setVerticalSyncEnabled(false);
    window.setFramerateLimit(120);

    while (window.isOpen()) {
        // ???????
        std::string username = loginScreen(window);
        if (!window.isOpen()) break;
        if (username.empty()) continue;

        bool inGame = true;
        while (inGame && window.isOpen()) {
            // ?????
            auto menuChoice = mainMenu(window);
            if (!window.isOpen()) break;

            switch (menuChoice) {
            case MainMenuOption::START_GAME: {
                int selectedIndex = songSelectMenu(window);
                if (!window.isOpen()) break;

                if (selectedIndex >= 0) {
                    auto songs = getSongList();
                    if (selectedIndex < static_cast<int>(songs.size())) {
                        runGameWithChart(window, songs[selectedIndex].chartPath, songs[selectedIndex].name);
                        // ????????????????????
                        window.create(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Notarcaea");
                        window.setFramerateLimit(60);
                    }
                }
                break;
            }
            case MainMenuOption::VIEW_RANKING:
                showRanking(window);
                break;
            case MainMenuOption::EXIT:
                inGame = false;
                break;
            }
        }
    }

    // ????????????????????
    userManager.saveToFile();
    std::cout << "Program ended" << std::endl;
    return 0;
}