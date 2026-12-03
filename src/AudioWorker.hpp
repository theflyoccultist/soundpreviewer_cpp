#pragma once

#include <condition_variable>
#include <mutex>
#include <atomic>
#include <string>
#include <utility>

struct AudioCmd {
    enum Type { None, Preview, Stop } type = None;
    std::string path;
};

class AudioWorker {
  public:
    void post(AudioCmd c) {
        {
            std::lock_guard lk(m_);
            cmd_ = std::move(c);
        }
        cv_.notify_one();
    }

    void run();

    void quit() {
        {
            std::lock_guard lk(m_);
            quit_ = true;
        }
        cv_.notify_one();
    }

    std::atomic<int> state_{0}; // 0 = stopped, 1 = playing, 2 = paused

  private:
    void handle(const AudioCmd &c);
    std::mutex m_;
    std::condition_variable cv_;
    AudioCmd cmd_;
    bool quit_ = false;
};
