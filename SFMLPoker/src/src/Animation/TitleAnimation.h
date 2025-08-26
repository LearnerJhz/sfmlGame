#pragma once
#include "AnimationBase.h"
#include <SFML/Graphics.hpp>

class TitleAnimation : public AnimationBase {
public:
	TitleAnimation(const sf::String& text, const sf::Font& font,
		sf::Vector2f targetPos, float duration = 1.5f,
		sf::Color color = sf::Color::White, unsigned int charSize = 60)
		: m_duration(duration), m_targetPos(targetPos), m_text(text, font, charSize) {

		m_text.setFillColor(color);

		// 设置起始位置（屏幕上方）
		sf::FloatRect bounds = m_text.getLocalBounds();
		m_startPos = targetPos;
		m_startPos.y = -bounds.height;
		m_text.setPosition(m_startPos);

		restart();
	}

	void update(float deltaTime) override {
		if (m_isComplete) return;

		m_elapsed += deltaTime;
		float progress = m_elapsed / m_duration;

		if (progress >= 1.0f) {
			progress = 1.0f;
			m_isComplete = true;
		}

		// 使用缓动函数
		progress = smoothstep(0.0f, 1.0f, progress);

		// 计算当前位置
		sf::Vector2f currentPos;
		currentPos.x = m_startPos.x + (m_targetPos.x - m_startPos.x) * progress;
		currentPos.y = m_startPos.y + (m_targetPos.y - m_startPos.y) * progress;

		m_text.setPosition(currentPos);
	}

	void draw(sf::RenderTarget& target) override {
		target.draw(m_text);
	}

	bool isComplete() const override { return m_isComplete; }

	void restart() override {
		m_elapsed = 0.0f;
		m_isComplete = false;
		m_text.setPosition(m_startPos);
	}

	void setText(const sf::String& text) {
		m_text.setString(text);
		sf::FloatRect bounds = m_text.getLocalBounds();
		m_text.setOrigin(bounds.width / 2, bounds.height / 2);
	}

private:
	float m_duration;
	float m_elapsed = 0.0f;
	bool m_isComplete = false;
	sf::Vector2f m_startPos;
	sf::Vector2f m_targetPos;
	sf::Text m_text;
};
