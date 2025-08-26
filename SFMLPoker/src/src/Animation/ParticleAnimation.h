#pragma once
#include "AnimationBase.h"
#include <random>

class ParticleAnimation : public AnimationBase {
public:
	struct Particle {
		sf::Vector2f position;
		sf::Vector2f velocity;
		sf::Color color;
		float lifetime;
		float maxLifetime;
	};

	ParticleAnimation(sf::Vector2f position, int count = 100,
		float duration = 2.0f, sf::Color color = sf::Color::White)
		: m_emitterPos(position), m_duration(duration) {

		m_particles.reserve(count);
		emit(count, color);
	}

	void update(float deltaTime) override {
		if (m_isComplete) return;

		m_elapsed += deltaTime;
		if (m_elapsed >= m_duration) {
			m_isComplete = true;
		}

		for (auto& p : m_particles) {
			p.position += p.velocity * deltaTime;
			p.lifetime -= deltaTime;

			// 更新透明度
			float ratio = p.lifetime / p.maxLifetime;
			p.color.a = static_cast<sf::Uint8>(255 * ratio);
		}

		// 移除死亡粒子
		m_particles.erase(std::remove_if(m_particles.begin(), m_particles.end(),
			[](const Particle& p) { return p.lifetime <= 0; }),
			m_particles.end());
	}

	void draw(sf::RenderTarget& target) override {
		sf::CircleShape particleShape(3.f);
		particleShape.setOrigin(3.f, 3.f);

		for (const auto& p : m_particles) {
			particleShape.setPosition(p.position);
			particleShape.setFillColor(p.color);
			target.draw(particleShape);
		}
	}

	bool isComplete() const override {
		return m_isComplete && m_particles.empty();
	}

	void restart() override {
		m_elapsed = 0.0f;
		m_isComplete = false;
		m_particles.clear();
		emit(100, sf::Color::White);
	}

	void emit(int count, sf::Color baseColor) {
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_real_distribution<float> angleDist(0, 2 * 3.14159f);
		std::uniform_real_distribution<float> speedDist(50, 200);
		std::uniform_real_distribution<float> lifeDist(1.0f, 3.0f);
		std::uniform_int_distribution<int> colorDist(-50, 50);

		for (int i = 0; i < count; ++i) {
			float angle = angleDist(gen);
			float speed = speedDist(gen);
			float lifetime = lifeDist(gen);

			Particle p;
			p.position = m_emitterPos;
			p.velocity = sf::Vector2f(std::cos(angle), std::sin(angle)) * speed;
			p.maxLifetime = lifetime;
			p.lifetime = lifetime;

			// 随机颜色变化
			p.color.r = std::clamp(baseColor.r + colorDist(gen), 0, 255);
			p.color.g = std::clamp(baseColor.g + colorDist(gen), 0, 255);
			p.color.b = std::clamp(baseColor.b + colorDist(gen), 0, 255);
			p.color.a = 255;

			m_particles.push_back(p);
		}
	}

private:
	sf::Vector2f m_emitterPos;
	float m_duration;
	float m_elapsed = 0.0f;
	bool m_isComplete = false;
	std::vector<Particle> m_particles;
};