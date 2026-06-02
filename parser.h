// parser.h
#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include "json/json.h"

//结构体定义：表示一个时间点
struct Beat {
    double time; //时间点由double表示
};

// 结构体定义：表示一个音符
struct Note {
    Beat beat;           //音符的时间点
    int column;          //音符所在的列
    int iflong = 0;      //是否为长音符，0表示不是，1表示是 如果当前note有endbeat才为1
    int ifdrag = 0;      //是否为drag，0表示不是，1表示是 endbeat处理结果。
    Beat endbeat;        //可选字段，ifdrag为1时才赋值。
};

class ChartParser {
public:
    ChartParser(const std::string& filename);
    bool parse();
    void printInfo() const;

    //获取解析后的数据的方法
    std::string getSongTitle() const { return songTitle; }
    std::string getSongArtist() const { return songArtist; }
    std::string getSound() const { return sound; }
    int getOffset() const { return offset; }
    int getDivide() const { return divide; }
    double getBPM() const { return bpm; }
    double getSecondsPerBeat() const { return secondsPerBeat; }
    double getSecondsPerMeasure() const { return secondsPerMeasure; }
    const std::vector<Note>& getNotes() const { return notes; }

private:
    std::string filename;
    Json::Value root;
    std::string songTitle;
    std::string songArtist;
    std::string sound;
    int offset;
    int divide;
    double bpm;
    double secondsPerBeat;
    double secondsPerMeasure;
    std::vector<Note> notes;
    double drag_endbeat0;
    double drag_endbeat1;
    double drag_endbeat2;
    double drag_endbeat3;
    double current_drag_endbeat0;
    double current_drag_endbeat1;
    double current_drag_endbeat2;
    double current_drag_endbeat3;

    void parseMeta();
    void parseNotes();
};

#endif // PARSER_H