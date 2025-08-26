#pragma once
#include <vector>
class BlindStateMachine {
public:
    //  盲注子状态
    enum class BlindSubState {
        SmallBlind,
        BigBlind,
        Done
    };

    void start();        // 初始化状态
    void update();       // 每帧调用
    bool isFinished() const;

private:

    // 可以持有指向玩家的数据等
};
class BettingStateMachine {
public:
    enum class BettingSubState {
        CheckPlayerTurn,  // 轮到一个玩家
        PlayerTurn,       // 行动完成，更新数据
        Done              // 所有人下注完毕
    };

    //void start(const std::vector<Player*>& players);
    void update();
    bool isFinished() const;

private:
    //State state = State::CheckTurn;
    size_t currentPlayerIndex = 0;
    //std::vector<Player*> players;
};

class RoundManager {
public:
    void update(float dt);

private:
    //RoundPhase roundPhase = RoundPhase::Init;

    BlindStateMachine blindMachine;
    BettingStateMachine bettingMachine;
};
