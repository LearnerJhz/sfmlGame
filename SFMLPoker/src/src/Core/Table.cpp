#include "Table.h"

Table::Table() : pot(0) {}

void Table::deal(Deck& deck) {
    // 如果已经发了 5 张公共牌 德州扑克公共牌最多 5 张，不再发牌
    if (communityCards.size() == 5) return;

    addCommunityCard(deck.dealCard());

    // 即原来是 0，现在是 1，说明是第一次调用 deal()，接下来再发两张 共三张
    if (communityCards.size() == 1) {
        for (int i = 0; i < 2; i++) {
            addCommunityCard(deck.dealCard());
        }
    }
}

void Table::addCommunityCard(const Card& card) {
    communityCards.push_back(card);
}

void Table::reset() {
    communityCards.clear();
    pot = 0;
}

int Table::getPotAmount() const {
    return pot;
}

void Table::addBet(int amount) {
    pot += amount;
}

const std::vector<Card>& Table::getCommunityCards() const {
    return communityCards;
}
