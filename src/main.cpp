#include "AudioWorker.hpp"
#include "UI.hpp"
#include <cstdio>
#include <thread>

int main() {
    AudioWorker audio;
    UI ui(audio);

    std::thread audioThread(&AudioWorker::run, &audio);
    std::thread uiThread(&UI::run, &ui);

    uiThread.join();
    audio.quit();
    audioThread.join();

    return 0;
}
