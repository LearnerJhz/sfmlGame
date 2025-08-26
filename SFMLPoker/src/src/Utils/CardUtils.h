#pragma once
#include <vector>
#include <string>
#include "../Core/Card.h"
#include "../Core/Game.h"
#include "../Core/PlayerBase.h"

class CardUtils {
public:
    static std::vector<PlayerBase*> CardUtils::determineWinners(Game* game);
    static std::vector<PlayerBase*> CardUtils::determineWinners(const std::vector<PlayerBase*>& players,
        const std::vector<Card>& communityCards);
    // 可能会返回null的
    static PlayerBase* compareHands(Game* game);

    // 返回的越大牌越强
    static int evaluateHand(const std::vector<Card>& playerHand, const std::vector<Card>& communityCards);

    //返回七张牌中最高的 rank
    static Card::Rank getHighestRank(const std::vector<Card>& playerHand, const std::vector<Card>& communityCards);

    // 玩家手牌的名字
    static std::string getCombinationName(const std::vector<Card>& playerHand, const std::vector<Card>& communityCards);
    static void printCombination(const std::vector<Card>& playerHand, const std::vector<Card>& communityCards);

    //根据玩家的手牌和公共牌计算获胜概率的功能运行多个模拟，蒙特卡洛模拟 返回一个表示概率0.0~1.0
    //static size_t calculateWinCount(PlayerBase& player, const std::vector<Card>& communityCards, int numPlayers, const int SIMULATIONS);

private:

    // 实际执行多个玩家比较的函数（被上面那个重载封装成从 Game 获取玩家）
    static PlayerBase* compareHands(std::vector<PlayerBase*>& players, const std::vector<Card>& communityCards);

    // 一整套牌型判断  
    static bool isRoyalFlush(const std::vector<Card>& hand);                // 是否皇家同花顺
    static Card::Rank isStraightFlush(const std::vector<Card>& hand);       // 是否同花顺
    static Card::Rank isFourOfAKind(const std::vector<Card>& hand);         // 是否四条
    static Card::Rank isFullHouse(const std::vector<Card>& hand);           // 是否葫芦 三条+一对
    static Card::Rank isFlush(const std::vector<Card>& hand);               // 是否同花
    static Card::Rank isStraight(const std::vector<Card>& hand);            // 是否顺子
    static Card::Rank isThreeOfAKind(const std::vector<Card>& hand);
    static Card::Rank isTwoPair(const std::vector<Card>& hand);
    static Card::Rank isPair(const std::vector<Card>& hand);
    static Card::Rank findSameRank(const std::vector<Card>& hand, int count);// 找出手牌中是否有重复次数为 count 的牌（比如找对子、三条等）
    static void sortCardsByDecreasingRank(std::vector<Card>& cards);
};

