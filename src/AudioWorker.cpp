#include "AudioWorker.hpp"
#include "miniaudio.h"
#include <iostream>

static ma_engine g_engine;
static ma_sound g_sound;

void AudioWorker::handle(const AudioCmd &c) {
    if (c.type == AudioCmd::None)
        return;

    ma_result result;

    result = ma_engine_init(NULL, &g_engine);
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to initialize audio engine.";
        return;
    }

    result = ma_sound_init_from_file(&g_engine, c.path.c_str(), 0, NULL, NULL, &g_sound);
    if (result != MA_SUCCESS) {
        std::cerr << "could not load file: " << c.path << "\n";
        return;
    }

    if (c.type == AudioCmd::Preview) {
        ma_sound_start(&g_sound);
    } else {
        ma_sound_stop(&g_sound);
    }

    getchar();
    ma_sound_uninit(&g_sound);
    ma_engine_uninit(&g_engine);
}
