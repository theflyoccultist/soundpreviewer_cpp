#pragma once

#include "AudioWorker.hpp"
#include <ncurses.h>
#include <vector>
#include <string>

class UI {
  public:
    explicit UI(AudioWorker &audio) : audio_(audio) {
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        curs_set(0);
    }

    UI(UI &&) = delete;
    UI(const UI &) = delete;
    UI &operator=(UI &&) = delete;
    UI &operator=(const UI &) = delete;
    ~UI() { endwin(); }

    void run();

  private:
    void draw_help();
    void draw_list(const std::vector<std::string> &files, int selected, bool paused);
    int list_offset = 0;
    AudioWorker &audio_;
};
