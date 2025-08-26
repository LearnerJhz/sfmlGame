#pragma once
#include <vector>
#include "Card.h"

class PlayerBase; // 前置声明避免循环依赖

class Deck {
public:
    Deck();                                                             // 默认初始化完整的 52 张牌,可用指定的花色和点数 自定义
    Deck(const std::vector<Card>& excludedCards);                       // 排除指定的牌构造 剩余 牌堆
    Deck(const Deck& other);
    Deck& operator=(const Deck&) = default;
    Deck& operator=(Deck&&) = default;

    void shuffle();                                                     // 随机算法 打乱牌
    Card dealCard();                                                    // 发一张牌
    std::vector<Card> dealHand(int numCards, PlayerBase& player);       // 发 numCards 张牌，返回这批牌

private:
    std::vector<Card> cards;                                            // 不用引用，因为独自管理生命周期

    void initializeDeck(                                                //初始化牌堆的通用方法
            const std::vector<Card::Suit>& suits = Card::listAllSuits(),// 指定的花色和点数 自定义
            const std::vector<Card::Rank>& ranks = Card::listAllRanks(),// 指定的花色和点数 自定义
            const std::vector<Card>& excludedCards = {});               // 排除指定的牌构造 剩余 牌堆
};


