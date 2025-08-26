#pragma once
#include "AnimationManager.h"
#include "FadeAnimation.h"
#include "ParticleAnimation.h"
#include "TitleAnimation.h"
#include <SFML/Graphics.hpp>

class StartScene {
public:
	StartScene(sf::RenderWindow& window, const sf::Font& font)
		: m_window(window), m_font(font),
		m_fadeOut(sf::Vector2f(window.getSize()), 0.5f, FadeAnimation::FadeType::Out, sf::Color::Black) {
		// 设置背景
		m_background.setSize(sf::Vector2f(window.getSize()));
		m_background.setFillColor(sf::Color(30, 30, 60));

		// 初始化动画
		setupAnimations();
	}

	// 返回是否继续到主游戏
	bool StartScene::run() {
		sf::Clock clock;
		bool skipRequested = false;

		while (m_window.isOpen()) {
			// 处理事件
			sf::Event event;
			while (m_window.pollEvent(event)) {
				if (event.type == sf::Event::Closed) {
					m_window.close();
					return false; // 如果用户关闭窗口，返回 false
				}

				// 按任意键跳过动画
				if (event.type == sf::Event::KeyPressed ||
					event.type == sf::Event::MouseButtonPressed) {
					skipRequested = true;
				}
			}

			float deltaTime = clock.restart().asSeconds();

			// 更新逻辑
			if (!skipRequested && !m_animationManager.isEmpty()) {
				m_animationManager.update(deltaTime);
			}
			else if (skipRequested) {
				// 启动渐隐过渡
				m_fadeOut.update(deltaTime);
				if (m_fadeOut.isComplete()) {
					break; // 跳出循环，表示动画完成
				}
			}

			// 渲染
			m_window.clear();
			m_window.draw(m_background);

			if (!skipRequested) {
				m_animationManager.draw(m_window);
			}

			if (skipRequested) {
				m_fadeOut.draw(m_window);
			}

			m_window.display();

			// 自然结束检查
			if (m_animationManager.isEmpty() && !skipRequested) {
				skipRequested = true;
			}
		}

		// 动画完成，返回 true
		return true;
	}

	void restart() {
		m_animationManager.clear();
		m_fadeOut.restart();
		setupAnimations();
	}

private:
	void setupAnimations() {
		// 1. 渐显动画（从黑屏淡出）
		auto fadeIn = std::make_unique<FadeAnimation>(
			sf::Vector2f(m_window.getSize()),
			1.5f,
			FadeAnimation::FadeType::Out,
			sf::Color::Black
		);
		m_animationManager.addAnimation(std::move(fadeIn));

		// 2. 粒子效果
		auto particles = std::make_unique<ParticleAnimation>(
			sf::Vector2f(m_window.getSize().x / 2, m_window.getSize().y / 2),
			200,
			3.0f,
			sf::Color(100, 200, 255)
		);
		m_animationManager.addAnimation(std::move(particles));

		// 3. 标题动画
		auto title = std::make_unique<TitleAnimation>(
			"Texas Hold'em",
			m_font,
			sf::Vector2f(m_window.getSize().x / 3, m_window.getSize().y / 2),
			1.8f,
			sf::Color(255, 215, 0), // 金色标题
			72
		);
		m_animationManager.addAnimation(std::move(title));

		// 4. 提示文本
		auto hintText = std::make_unique<TitleAnimation>(
			"Click any button",
			m_font,
			sf::Vector2f(m_window.getSize().x / 3, m_window.getSize().y * 2 / 3),
			2.0f,
			sf::Color(200, 200, 200),
			24
		);
		m_animationManager.addAnimation(std::move(hintText));
	}

	sf::RenderWindow& m_window;
	const sf::Font& m_font;
	AnimationManager m_animationManager;
	sf::RectangleShape m_background;
	FadeAnimation m_fadeOut; // 用于结束过渡
};
