#pragma once
#include <vector>
#include <memory>
#include<functional>
#include <SFML/Graphics.hpp>

class Animation {
public:
	virtual ~Animation() = default;

	virtual void update(float deltaTime) = 0;
	virtual void draw(sf::RenderTarget& target) = 0;
	virtual bool isComplete() const = 0;
	virtual void restart() = 0;

	// 便捷方法
	static float smoothstep(float edge0, float edge1, float x) {
		x = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
		return x * x * (3 - 2 * x);
	}
};

class TextAnimation : public Animation {
public:
	TextAnimation(const sf::String& text, const sf::Font& font, sf::Vector2f startPos,
		sf::Vector2f targetPos, float duration = 1.5f,
		sf::Color color = sf::Color::White, unsigned int charSize = 50)
		: m_duration(duration), m_startPos(startPos), m_targetPos(targetPos), m_text(text, font, charSize) {

		m_text.setFillColor(color);

		// 设置起始位置
		sf::FloatRect bounds = m_text.getLocalBounds();
		m_text.setPosition(m_startPos);

		// 设置锚点为中心
		m_text.setOrigin(bounds.left + bounds.width / 2.f,
			bounds.top + bounds.height / 2.f);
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
	std::function<void()> onComplete;
};

class AnimationMgr {
public:
	void addAnimation(std::unique_ptr<Animation> animation) {
		m_animations.push_back(std::move(animation));
	}

	void update(float deltaTime) {
		for (auto it = m_animations.begin(); it != m_animations.end(); ) {
			(*it)->update(deltaTime);

			if ((*it)->isComplete()) {
				it = m_animations.erase(it);
			}
			else {
				++it;
			}
		}
	}

	void draw(sf::RenderTarget& target) {
		for (const auto& animation : m_animations) {
			animation->draw(target);
		}
	}

	bool isEmpty() const {
		return m_animations.empty();
	}

	void clear() {
		m_animations.clear();
	}

private:
	std::vector<std::unique_ptr<Animation>> m_animations;
};