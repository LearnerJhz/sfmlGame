#pragma once
#include <string>
#include <vector>
#include "Card.h"
#include "Table.h"

class Game; // 前置声明，避免循环依赖 可以通过 game 指针访问全局游戏信息

class PlayerBase {
public:
    // 后面switch 跳转
    enum class PlayerAction {
        None,   // 没行动
        Fold,   // 弃牌
        Call,   // 跟注
        Check,  // 过牌
        Raise,  // 加注
        Think   // 新增的思考，共未来动画使用
    };

    PlayerBase(const std::string& name, int initialChips, Game* game);  // 创建玩家时需要提供名字、初始筹码数和 游戏的指针
    PlayerBase(const PlayerBase& other);                                // game 是浅拷贝! 后续注意
    virtual ~PlayerBase();                                              // 确保子类析构函数可以被正确调用 多态删除  

    virtual PlayerAction decide(bool enableCheck) = 0;                                    // 接口 人 、AI 继承
    void makeDecision(PlayerAction act);

    bool isFolded() const;
    int getChips() const;
    int getCurrentBetAmount() const;
    int getBetAmountALL() const;
    std::string getName() const;
    std::vector<Card>& getHand();
    void setBetAmount(int amount);
    void setChips(int chips);
    void setAction(PlayerAction a);
    void reset();               // 每一轮情空手牌等信息
    void clearTurnDone();       // 在TurnDone的时候clear一轮的状态，目前是betAmount，action，未来可扩展

protected:
    void fold();                // 弃牌
    void bet(int amount);       // 下注
    void call();                // 跟注
    void check();               // 过牌 当前无人加注，自己不下注也不弃牌

protected:
    std::string name;
    std::vector<Card> hand;
    int chips;                  // 筹码数
    bool folded;                // 是否弃牌
    Game* game;                 // 游戏的指针
    int betAmountALL = 0;          // 当前轮已下注金额,每一轮清空
    int betAmount = 0;              // 当前回合已下注金额,每一回合清空
    PlayerAction action = PlayerAction::None;
};

