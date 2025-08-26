#pragma once
#include <memory>
#include <vector>
struct InputEvent {
    enum class Type { MouseClick, MouseMove, KeyPress, KeyRelease };
    Type type;
    union {
        struct { int x, y; MouseButton button; } mouse; // 鼠标事件数据
        struct { KeyCode key; } keyboard;              // 键盘事件数据
    };
};
class Scene {
public:
    virtual ~Scene() = default;
    virtual void update(float dt) = 0;              // 更新逻辑
    virtual void render() = 0;                      // 渲染逻辑
    virtual void handleInput(const InputEvent& event) = 0; // 处理输入事件
    virtual void onEnter() = 0;                     // 进入场景时调用
    virtual void onExit() = 0;                      // 退出场景时调用
};

class MainMenuScene : public Scene {
public:
    void update(float dt) override {
        // 更新主菜单逻辑（如按钮动画）
    }

    void render() override {
        // 渲染主菜单（UI、背景等）
    }

    void handleInput(const InputEvent& event) override {
        // 处理主菜单的鼠标点击、键盘输入等
        if (event.type == InputEvent::MouseClick && event.mouseButton == MouseButton::Left) {
            // 检查是否点击了“开始游戏”按钮
        }
    }

    void onEnter() override {
        // 初始化主菜单（如加载UI资源）
    }

    void onExit() override {
        // 清理主菜单资源
    }
};

class SceneManager {
public:
    void pushScene(std::unique_ptr<Scene> scene) {
        if (!sceneStack.empty()) {
            sceneStack.back()->onPause(); // 暂停当前场景
        }
        sceneStack.push_back(std::move(scene));
        sceneStack.back()->onEnter();
    }

    void popScene() {
        if (!sceneStack.empty()) {
            sceneStack.back()->onExit();
            sceneStack.pop_back();
            if (!sceneStack.empty()) {
                sceneStack.back()->onResume(); // 恢复上一个场景
            }
        }
    }


    void setScene(std::unique_ptr<Scene> newScene) {
        if (currentScene) {
            currentScene->onExit();
        }
        currentScene = std::move(newScene);
        currentScene->onEnter();
    }

    void update(float dt) {
        if (currentScene) {
            currentScene->update(dt);
        }
    }

    void render() {
        if (currentScene) {
            currentScene->render();
        }
    }

    void handleInput(const InputEvent& event) {
        if (currentScene) {
            currentScene->handleInput(event);
        }
    }

private:
    std::unique_ptr<Scene> currentScene;
    std::vector<std::unique_ptr<Scene>> sceneStack;
};
