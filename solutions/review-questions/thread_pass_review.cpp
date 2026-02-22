//
// Created by Ernest on 2/15/2026.
//


// Attempt #1 - too easy
#include <algorithm>
#include <atomic>
#include <map>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

class Accumulator {
public:
    Accumulator() {}
    ~Accumulator() {}

    void accumulate(const uint64_t& val) {
        std::scoped_lock l(mMutex);
        mAccum += val;
    }

private:
    std::mutex mMutex;
    uint64_t mAccum;
};

void start_threads() {
    std::unique_ptr<Accumulator> acc(new Accumulator());
    auto test_func = [acc]() {
        for (int8_t i = 0; i < 127; i++) {
            acc->accumulate(i * (i << (i % 8)));
        }
    };
    std::thread t1(test_func);
    std::thread t2(test_func);
    t1.join();
    t2.join();
}

// Attempt #2 - this is good

enum class EventType {
    Message = 0x01,
    KeepAlive = 0x02,
    Notification = 0x04,
    StartComms = 0x08,
    EndComms = 0x10,
    RequestSendData = 0x20,
    SendData = 0x40,
};

class Router;

class IListener {
public:
    virtual void initialize(Router& router) = 0;
    virtual void handle(EventType event, unsigned char* data) = 0;
    virtual std::vector<EventType> getEvents() const = 0;
};

class Router {
public:
    void addListener(IListener* listener) {
        std::scoped_lock l(mMutex);
        mListeners[listener] = listener->getEvents();
    }

    void routeData(EventType event, unsigned char* data) {
        std::scoped_lock l(mMutex);
        for (auto it = mListeners.begin(); it != mListeners.end(); it++) {
            if (std::find(it->second.begin(), it->second.end(), event) != it->second.end()) {
                it->first->handle(event, data);
            }
        }
    }
private:
    std::mutex mMutex;
    std::map<IListener*, std::vector<EventType>> mListeners;
};

class IO {
public:
    IO(Router& router) : mRouter(router) {}
    virtual ~IO() {}

    // Defined per-use case - each io method may have different applicable events
    virtual EventType getEventType(unsigned char* data) = 0;

    void sendData(EventType event, unsigned char* data) {
        mData.push_back(data);
    }

    void onData(unsigned char* data, size_t len) {
        mRouter.routeData(getEventType(data), data);
    }

    virtual bool read(unsigned char* data, size_t len) = 0;
    virtual bool write(unsigned char* data, size_t len) = 0;

    void loop() {
        while (mFlag) {
            constexpr size_t DATA_SIZE = 1024;
            unsigned char data[DATA_SIZE];
            if (read(data, DATA_SIZE)) {
                onData(data, DATA_SIZE);
            }
            for (auto bytesToWrite : mData) {
                if (!write(bytesToWrite, sizeof(bytesToWrite))) {
                    break;
                }
            }
        }
    }

private:
    std::atomic_bool mFlag;
    Router& mRouter;
    std::vector<unsigned char*> mData;
};