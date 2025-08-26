#pragma once
#include <vector>
#include <memory>
#include "AnimationBase.h"

class AnimationManager {
public:
	void addAnimation(std::unique_ptr<AnimationBase> animation) {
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
	std::vector<std::unique_ptr<AnimationBase>> m_animations;
};
