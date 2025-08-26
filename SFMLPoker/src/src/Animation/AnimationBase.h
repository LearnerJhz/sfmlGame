#pragma once
#include <SFML/Graphics.hpp>

class AnimationBase {
public:
	virtual ~AnimationBase() = default;

	virtual void update(float deltaTime) = 0;
	virtual void draw(sf::RenderTarget& target) = 0;
	virtual bool isComplete() const = 0;
	virtual void restart() = 0;

	// ±ã½Ý·½·¨
	static float smoothstep(float edge0, float edge1, float x) {
		x = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
		return x * x * (3 - 2 * x);
	}
};
