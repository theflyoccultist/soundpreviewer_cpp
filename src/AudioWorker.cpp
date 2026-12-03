#include "AudioWorker.hpp"
#include "miniaudio.h"
#include <atomic>
#include <string>

namespace {
ma_engine g_engine;
ma_sound g_sound;
bool loaded_ = false;
std::string currentPath_;
std::atomic<int> state_{0}; // 0 = stopped, 1 = playing, 2 = paused
} // namespace

void AudioWorker::run() {
    if (ma_engine_init(NULL, &g_engine) != MA_SUCCESS)
        return;

    std::unique_lock lk(m_);
    while (!quit_) {
        cv_.wait(lk, [&] { return quit_ || cmd_.type != AudioCmd::None; });
        if (quit_)
            break;
        AudioCmd c = std::exchange(cmd_, {});
        lk.unlock();
        handle(c);
        lk.lock();
    }

    if (loaded_)
        ma_sound_uninit(&g_sound);
    ma_engine_uninit(&g_engine);
}

void AudioWorker::handle(const AudioCmd &c) {
    if (c.type == AudioCmd::Stop) {
        if (loaded_) {
            ma_sound_stop(&g_sound);
            state_ = 0;
        }
        return;
    }
    if (c.type != AudioCmd::Preview)
        return;

    if (loaded_ && c.path == currentPath_) {
        if (ma_sound_is_playing(&g_sound)) {
            ma_sound_stop(&g_sound);
            state_ = 2;
        } else {
            if (ma_sound_at_end(&g_sound))
                ma_sound_seek_to_pcm_frame(&g_sound, 0);
            ma_sound_start(&g_sound);
            state_ = 1;
        }
        return;
    }

    if (loaded_) {
        ma_sound_uninit(&g_sound);
        loaded_ = false;
    }
    if (ma_sound_init_from_file(&g_engine, c.path.c_str(), MA_SOUND_FLAG_STREAM, NULL, NULL,
                                &g_sound) != MA_SUCCESS) {
        state_ = 0;
        return;
    }

    loaded_ = true;
    currentPath_ = c.path;
    ma_sound_start(&g_sound);
    state_ = 1;
}
