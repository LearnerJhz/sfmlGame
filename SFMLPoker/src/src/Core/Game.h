#pragma once
#include <vector>
#include "Deck.h"
#include "Table.h"
#include "PlayerBase.h"
#include "AIPlayer.h"
#include "../GUI/GUI.h"
#include "../Utils/GameClock.h"
#include "../Utils/Tracker.h"

class GUI; // 前置声明

using PlayerAction = PlayerBase::PlayerAction;

class Game {
public:
    Game(const int botCount);                               // 根据机器人数量初始游戏
    void StateRun();
    int getHighestBet() const;                              // 当前局中最高的下注金额
    Table* getTable();                                  
    std::vector<PlayerBase*>& getPlayers();                     
    int activePlayersCount() const;                         // 没弃牌的玩家数
    bool canCurrentPlayerCheck() const { return enableCheck; }
    const int getBigBlind() const { return bigBlind; }      
    const int getSmallBlind() const { return smallBlind; }  
    sf::Clock& getRealClock() { return realClock; }
    sf::Clock& getAIClock() { return AIClock; }
    FpsCounter& getfpsCounter() { return fpsCounter; }
    bool Game::isGameOver() const { return gameOver; }
    PlayerBase* getCurrentPlayer() { return players[currentPlayerIndex]; }
    std::vector<PlayerBase*> getWinners();
    GUI* getgui()const { return gui; }
    PlayerAction getRoundAction()const { return roundInfo.actState; }
    bool isUserTurn()const { return currentPlayerIndex == 0; }
    ~Game();                                               

private:
    enum class BettingSubState {
        CheckPlayerTurn,  // 轮到一个玩家
        SysAnimation,
        PlayerTurn,       // 行动完成，更新数据
        PlayerAnimation,
        Done              // 所有人下注完毕
    };
    BettingSubState bettingSubState = BettingSubState::CheckPlayerTurn;

    enum class ShowdownSubState {
        Logic,
        Animation,
        Cleanup
    };
    ShowdownSubState showdownSubState = ShowdownSubState::Logic;

    enum class RoundState {
        Init,        // 初始化新回合
        Blinds,      // 下盲注阶段
        PreFlop,     // 翻牌前下注
        DealFlop,         // 发翻牌
        PostFlop,    // 翻牌后下注
        DealTurn,         // 发转牌
        PostTurn,    // 转牌后下注
        DealRiver,        // 发河牌
        PostRiver,   // 河牌后下注
        Showdown,    // 摊牌结算
        Cleanup      // 回合清理
    };
    RoundState roundState = RoundState::Init;

    //  盲注子状态
    enum class BlindSubState {
        SmallBlind,
        BigBlind,
        Done
    };
    BlindSubState blindSubState = BlindSubState::SmallBlind;

    struct RoundInfo {
        int activePlayers = 0;
        bool allBetsEqual = true;
        bool anyNonAllIn = false;
        PlayerAction actState = PlayerAction::None;
    }roundInfo;

    Deck deck;
    Table table;
    std::vector<PlayerBase*> players;
    GUI* gui = nullptr;
    sf::Clock realClock;                  // 算上睡眠，实际cpu运行的时间
    float realDeltaTime = 0.f;            // 记录realClock的帧时间，几乎是0.016s
    sf::Clock AIClock;                    // 供调度器做决策用
    GameClock gameClock;
    FpsCounter fpsCounter;

    int currentPlayerIndex;               // 指向小盲位,本意是想 指向user本人
    int SBPlayerIndex;                    // 小盲位
    int BBPlayerIndex;                    // 大盲位
    bool enableCheck = false;
    bool gameOver = false;
    bool canNextRound = false;

    const int smallBlind = 50;
    const int bigBlind = smallBlind * 2;

private:
    void updateGameInfo();
    void resetNextRound();

private:
    void InitRound();
    void CleanupRound();
    void updateDealBlinds();
    void updateBetting(); 
    void updateDealFlop();
    void updateDealTurn();
    void updateDealRiver();
    void updateShowdown();
    void updateStateMachine();             //  回合逻辑不阻塞主循环，改成 状态机
    void goToNextPlayer();
    void determineWinner();
    void goToNextRound();
};

