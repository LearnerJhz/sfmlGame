#pragma once
#include <SFML/Graphics.hpp>
#include "AnimationBase.h"

class TextFadeOutAnimation : public AnimationBase {
public:
    TextFadeOutAnimation(const std::string& text, sf::Font& font, sf::Vector2f pos, float duration)
        : m_duration(duration), m_elapsed(0.f) {
        m_text.setFont(font);
        m_text.setString(text);
        m_text.setCharacterSize(20);
        m_text.setFillColor(sf::Color::White);
        m_text.setPosition(pos);
    }

    void update(float deltaTime) override {
        m_elapsed += deltaTime;
        float t = std::clamp(m_elapsed / m_duration, 0.f, 1.f);
        float alpha = 255 * (1.0f - smoothstep(0.f, 1.f, t));
        m_text.setFillColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(alpha)));
    }

    void draw(sf::RenderTarget& target) override {
        target.draw(m_text);
    }

    bool isComplete() const override {
        return m_elapsed >= m_duration;
    }

    void restart() override {
        m_elapsed = 0.f;
    }

private:
    sf::Text m_text;
    float m_duration;
    float m_elapsed;
};
