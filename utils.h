#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <fstream>
#include <SFML/Graphics.hpp>

// 跨平台目录遍历辅助函数
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#else
#include <dirent.h>
#include <unistd.h>
#endif

// 声明共享函数
std::vector<std::string> listDirectories(const std::string& path);
bool fileExists(const std::string& filename);

// 新增：绘制菱形函数
void drawDiamond(sf::RenderTarget& target, float x, float y, float size, const sf::Color& color);
// 新增：创建带圆角的矩形
sf::RectangleShape createRoundedRect(float width, float height, float radius, const sf::Color& color);

#endif