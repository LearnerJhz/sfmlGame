#pragma once
#include <SFML/Graphics.hpp>

class FpsCounter {
public:
    FpsCounter(float updateInterval = 1.0f, const std::string& fontPath = "../../src/assets/fonts/Arial.ttf")
        : updateInterval(updateInterval) {
        if (!font.loadFromFile(fontPath)) {
            throw std::runtime_error("Failed to load font: " + fontPath);
        }
        fpsText.setFont(font);
        fpsText.setCharacterSize(24);
        fpsText.setFillColor(sf::Color::Red);
        fpsText.setPosition(50, 50);
    }

    void update(float deltaTime) {
        frameTimeSum += deltaTime;
        frameCount++;
        if (frameTimeSum >= updateInterval) {
            float fps = frameCount / frameTimeSum;
            fpsText.setString("FPS: " + std::to_string(static_cast<int>(fps)));
            frameTimeSum = 0.0f;
            frameCount = 0;
        }
    }

    void render(sf::RenderWindow& window) const {
        window.draw(fpsText);
    }

private:
    float updateInterval;   //设定多久更新一次 FPS 显示
    float frameTimeSum = 0.f;
    int frameCount = 0;
    sf::Font font;
    sf::Text fpsText;
};