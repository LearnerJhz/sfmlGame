#pragma once
#include <vector>
#include "Card.h"
#include "Deck.h"

class Table {
public:
    Table();
    void deal(Deck& deck);                              // 翻牌 community发牌
    void reset();                                       // 重置开新局
    int getPotAmount() const;                           // 当前池里的下注总数
    void addBet(int amount);                            // 把下注加到公共的pot里
    const std::vector<Card>& getCommunityCards() const; // 公共牌
    void addCommunityCard(const Card& card);

private:
    std::vector<Card> communityCards;
    int pot;
};

