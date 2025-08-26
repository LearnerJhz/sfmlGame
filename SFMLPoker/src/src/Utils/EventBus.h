#pragma once
#include <unordered_map>
#include <functional>

class EventBus {
public:
    template<typename T>
    using Listener = std::function<void(const T&)>;

    template<typename T>
    void on(Listener<T> listener) {
        auto& list = listeners[typeid(T)];
        list.push_back([listener](const auto& e) {
            listener(static_cast<const T&>(e));
            });
    }

    template<typename T>
    void emit(const T& event) {
        auto it = listeners.find(typeid(T));
        if (it != listeners.end()) {
            for (auto& fn : it->second) {
                fn(event);
            }
        }
    }

private:
    std::unordered_map<std::type_index, std::vector<std::function<void(const void&)>>> listeners;
};


//EventBus eventBus;
//
//// 注册监听器
//eventBus.on<PauseEvent>([](const PauseEvent& e) {
//    if (e.paused) std::cout << "System Paused\n";
//    else std::cout << "System Resumed\n";
//    });
//
//// 发出事件
//eventBus.emit(PauseEvent{ true });
