#pragma once
#include "PlayerBase.h"
#include "AIScheduler.h"
class DummyPlayer;

class AIPlayer : public PlayerBase {
public:
    AIPlayer(const std::string& name, int initialChips, Game* game);
    ~AIPlayer() override;
    PlayerBase::PlayerAction decide(bool enableCheck) override;

private:
    size_t calSimulation(PlayerBase& player, const std::vector<Card>& communityCards,
        int numPlayers, const int SIMULATIONS);   // 模拟N次，返回赢次数

private:
    AIScheduler mcScheduler; // 最多2秒，最多1万次模拟

    struct AIThinkState {
        float duration=0;      // 已经过了多久
        bool active=false;         // 是否启用该状态
    }thinkState;

    // 决策,改成static会更好吗？不一定，可能这个Ai会当作基类继承
    const double aggrThreshold = 0.5;      // 如果估计胜率高 就多下注
    const double aggrMaxBetRatio = 0.25;   // 最多押上自身筹码的 25%
    const double aggrSBMultiple = 3.0;     // 多下注的倍数，通常和“小盲注”相乘计算下注量

    const double midThreshold = 0.3;       // 胜率中 适中下注
};

