#include <cstdlib> // rand()
#include <algorithm>
#include "AIPlayer.h"
#include "../Utils/CardUtils.h"
#include "Game.h"
#include "../Logger/Logger.h"

// 这个主要是为了不持有game，避免扩散
class DummyPlayer : public PlayerBase {
public:
    DummyPlayer(const std::string& n)
        : PlayerBase(n, 0, nullptr)
    {}
    PlayerBase::PlayerAction decide(bool enableCheck) override {
        return PlayerAction::None;
    }
};

AIPlayer::AIPlayer(const std::string& name, int initialChips, Game* game)
    : PlayerBase(name, initialChips, game) {}

AIPlayer::~AIPlayer(){}

// 蒙特卡洛模拟法,直接执行模拟次数，然后返回胜场，numPlayers是目前active的玩家数量
size_t AIPlayer::calSimulation(PlayerBase& player, const std::vector<Card>& communityCards,
    int numPlayers, const int simulations) {
    size_t winCount = 0;

    // 拿到现有牌，插入公共牌
    std::vector<Card> hand = player.getHand();
    hand.insert(hand.end(), communityCards.begin(), communityCards.end());

    // 排除了两张手牌 + 所有公共牌，得到新的deck，这个deck后续每次都要复制然后拷贝一次
    Deck deck(hand);

    // 待增加的公共牌
    int num = 5 - static_cast<int>(communityCards.size());

    // 模拟
    for (int sim = 0; sim < simulations; ++sim) {

        //  复制并洗牌，有一点性能上的不优雅，但是微乎其微
        Deck simulationDeck(deck);
        simulationDeck.shuffle();

        // 复制一份公共牌堆，然后模拟翻牌
        std::vector<Card> simCommunityCards = communityCards;
        for (int i = 0; i < num; ++i)
            simCommunityCards.push_back(simulationDeck.dealCard());

        // 发牌给所有对手
        std::vector<PlayerBase*> opps;

        std::vector<DummyPlayer> opponents; // compareHands要的是PlayerBase*类型，不想new所以放这里
        opponents.reserve(numPlayers);      // 预分配空间避免指针失效，后面要比较！！！！

        // 创建对手对象
        for (int i = 0; i < numPlayers - 1; ++i) {
            opponents.emplace_back("Opponent " + std::to_string(i + 1));
            simulationDeck.dealHand(2, opponents.back());
            opps.push_back(&opponents.back());
        }

        // 把自己放进去
        opps.push_back(&player);

        auto winners = CardUtils::determineWinners(opps, simCommunityCards);
        for (PlayerBase* p : winners) {
            if (p == &player) {
                ++winCount;
                break;
            }
        }
    }
    return winCount;
}

PlayerAction AIPlayer::decide(bool enableCheck) {
    if (!mcScheduler.isRunning()) {
        mcScheduler.restart();
    }
     
    // 获取公共状态
    const std::vector<Card>& communityCards = game->getTable()->getCommunityCards();
    int activePlayers = game->activePlayersCount();

    // 判断是否模拟完成 ->达到次数或超过最大时长
    if (!mcScheduler.isDone()) {

        // 可以动态调整规则，接口不变
        mcScheduler.tick(game->getRealClock().restart().asSeconds());

        // 每轮 / 帧模拟次数
        size_t simulations = mcScheduler.advisedSimulations();
        //LOG_INFO("  这轮模拟次数: %zu", simulations);
        size_t winCount = calSimulation(*this, communityCards, activePlayers, simulations);
        mcScheduler.updateWinCount(winCount);
        return PlayerAction::None;
    }

    // 否则停下来
    mcScheduler.stop();
    // -------------------计算最终胜率----------------------
    float winProb = mcScheduler.getWinProb();
    mcScheduler.log();
    int toCall = game->getHighestBet() - getBetAmountALL();

    if (winProb >= aggrThreshold) {
        if (toCall > chips) {
            bet(chips); // 筹码不足则 all-in
        }
        else {
            int smallBlind = game->getSmallBlind();
            int candidate = std::min(
                static_cast<int>(chips * aggrMaxBetRatio),
                static_cast<int>(smallBlind * aggrSBMultiple)
            );
            int raiseAmount = (candidate / smallBlind) * smallBlind; // 确保是小盲注整数倍
            setBetAmount(raiseAmount);
            return PlayerAction::Raise;
        }
    }
    else if (winProb >= midThreshold) {
        return PlayerAction::Call;
    }
    else {
        if (toCall) return PlayerAction::Fold;
        else if (enableCheck) return PlayerAction::Check;
    }

    return PlayerAction::None; // 默认兜底行为
}
