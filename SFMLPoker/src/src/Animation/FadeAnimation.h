#pragma once
#include "AnimationBase.h"

class FadeAnimation : public AnimationBase {
public:
	enum class FadeType { In, Out };

	FadeAnimation(sf::Vector2f size, float duration = 1.0f,
		FadeType type = FadeType::In, sf::Color color = sf::Color::Black)
		: m_duration(duration), m_type(type), m_overlay(size) {
		m_overlay.setFillColor(color);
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

		progress = smoothstep(0.0f, 1.0f, progress);
		sf::Uint8 alpha = static_cast<sf::Uint8>(255 *
			(m_type == FadeType::In ? (1 - progress) : progress));

		sf::Color color = m_overlay.getFillColor();
		color.a = alpha;
		m_overlay.setFillColor(color);
	}

	void draw(sf::RenderTarget& target) override {
		target.draw(m_overlay);
	}

	bool isComplete() const override { return m_isComplete; }

	void restart() override {
		m_elapsed = 0.0f;
		m_isComplete = false;
		sf::Color color = m_overlay.getFillColor();
		color.a = m_type == FadeType::In ? 255 : 0;
		m_overlay.setFillColor(color);
	}

private:
	float m_duration;
	float m_elapsed = 0.0f;
	bool m_isComplete = false;
	FadeType m_type;
	sf::RectangleShape m_overlay;
};
