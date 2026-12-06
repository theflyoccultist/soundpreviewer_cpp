#include "UI.hpp"
#include "AudioWorker.hpp"
#include "FileManager.hpp"
#include <algorithm>
#include <filesystem>
#include <unordered_map>
#include <vector>

void UI::run() {
    if (!has_colors()) {
        endwin();
        return;
    }

    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);

    FileManager fm;
    bool running = true;
    int selected = 0;
    int rows = LINES - 2;

    bool paused = true;

    while (running) {
        clear();

        auto files = fm.current_files();
        int n = (int)files.size();

        draw_list(files, selected, paused);

        int ch = getch();
        switch (ch) {

        case 'q':
            running = false;
            break;

        case 'a':
            break;

        case '\n': {
            fm.enter_directory(files[selected]);
            selected = 0;
        } break;

        case KEY_BACKSPACE:
            fm.go_up();
            selected = 0;
            break;

        case KEY_UP:
            selected = std::max(selected - 1, 0);
            break;

        case KEY_DOWN:
            selected = std::min(selected + 1, n - 1);
            break;

        case KEY_NPAGE:
            selected = std::min(selected + rows, n - 1);
            break;

        case KEY_PPAGE:
            selected = std::min(selected - rows, 0);
            break;

        // Play / Pause track
        case ' ':
            if (fm.is_audio_file(fs::path(files[selected]))) {
                paused = !paused;
                AudioCmd::Type type = paused ? AudioCmd::Stop : AudioCmd::Preview;
                audio_.post({type, files[selected]});
            }
            break;

        default:
            break;
        }
    }
}

void UI::draw_help() {
    erase();
    mvprintw(3, 3, "Key Up / Down: browse folder");
    mvprintw(4, 3, "Backspace: go to parent folder");
    mvprintw(5, 3, "Enter: access selected folder");
    mvprintw(6, 3, "Space: preview selected audio file");
    mvprintw(7, 3, "q: quit");
    refresh();
}

void UI::draw_list(const std::vector<std::string> &files, int selected, bool paused) {
    int n = (int)files.size();
    int offset = 0;
    int rows = LINES - 2;

    if (selected < offset)
        offset = selected;
    if (selected >= offset + rows)
        offset = selected - rows + 1;

    erase();
    mvprintw(1, 3, "Sample Previewer");
    mvprintw(2, 3, "Press h to display help");

    for (int i = 0; i < rows && offset + i < n; ++i) {
        fs::path entry_path(files[i]);
        bool is_dir = fs::is_directory(entry_path);
        bool is_audio_file = false;

        // just see if it is an audio file the simple way
        const char *audio_exts[4] = {".wav", ".mp3", ".ogg", ".flac"};
        for (const auto &ext : audio_exts) {
            if (entry_path.string().ends_with(ext)) {
                is_audio_file = true;
                break;
            }
        }

        int idx = offset + i;
        bool is_highlighted = (idx == selected);
        int color = (is_highlighted ? (is_dir ? 2 : 3) : 0);

        // highlight audio files in the UI
        if (is_audio_file) {
            attron(COLOR_PAIR(1));
        }

        if (is_highlighted) {
            attron(A_REVERSE | COLOR_PAIR(color));
        }

        mvprintw(i + 4, 3, "%s", files[i].c_str());

        if (is_highlighted) {
            attroff(A_REVERSE | COLOR_PAIR(color));
            mvprintw(i + 4, 0, ">");
        }

        if (is_audio_file) {
            attroff(COLOR_PAIR(1));
        }
    }
    mvprintw(LINES - 2, 0, "%d/%d", selected + 1, n);
    int play_state = audio_.state_.load(std::memory_order_relaxed);
    std::unordered_map<int, const char *> audiostate_display = {
        {0, "stopped"}, {1, "playing"}, {2, "paused"}};

    mvprintw(LINES - 1, 0, "state : %s", audiostate_display[play_state]);
    refresh();
}
