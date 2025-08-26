#pragma once

class PauseListener {
public:
    virtual void onPause() = 0;
    virtual void onResume() = 0;
};

class GameClock {
public:

    void pause() {
        paused = true;
        for (auto* listener : listeners) {
            listener->onPause();
        }
    }

    void resume() {
        paused = false;
        for (auto* listener : listeners) {
            listener->onResume();
        }
    }

    void registerListener(PauseListener* obj) {
        listeners.push_back(obj);
    }

    bool isPaused() const { return paused; }
    void update(float realDeltaTime) {
        if (!paused) {
            gameDeltaTime = realDeltaTime;
            timeElapsed += realDeltaTime;
        }
        else {
            gameDeltaTime = 0.0f;
        }
    }

    float getDeltaTime() const { return gameDeltaTime; }
    float getElapsed() const { return timeElapsed; }

    void reset() { timeElapsed = 0.0f; }

private:
    std::vector<PauseListener*> listeners;
    float timeElapsed = 0.0f;
    float gameDeltaTime = 0.0f;
    bool paused = false;
};
