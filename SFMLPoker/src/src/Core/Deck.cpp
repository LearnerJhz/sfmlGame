#include <algorithm> // std::shuffle
#include <random>     
#include "PlayerBase.h"
#include "Deck.h"

Deck::Deck() {
    initializeDeck();
}

Deck::Deck(const std::vector<Card>& excludedCards) {
    initializeDeck(Card::listAllSuits(),Card::listAllRanks(),excludedCards);
}

Deck::Deck(const Deck& other) : cards(other.cards) {}

void Deck::initializeDeck(
        const std::vector<Card::Suit>& suits,
        const std::vector<Card::Rank>& ranks,
        const std::vector<Card>& excludedCards) {

    for (Card::Suit suit : suits)
        for (Card::Rank rank : ranks) {
            // 如果传入 excludedCards = {},这个for不会执行所以不会报错
            bool excluded = false;
            for (const Card& excludedCard : excludedCards) {
                if (excludedCard.getSuit() == suit && excludedCard.getRank() == rank) {
                    excluded = true;
                    break;
                }
            }
            // 遍历之后如果没有被排除就加入
            if (!excluded) {
                cards.emplace_back(suit, rank);
            }
        }
}

void Deck::shuffle() {

    // 使用 std::random_device 种子初始化 Mersenne Twister 引擎
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(cards.begin(), cards.end(), g);
}

Card Deck::dealCard() {
    if (!cards.empty()) {
        Card dealt = cards.back();
        cards.pop_back();
        return dealt;
    }

    throw std::runtime_error("Deck is empty!"); // 替代返回null，待改进，要不要catch，怎么提示
}

// dealCard更安全的写法

//std::optional<Card> Deck::dealCard() {
//    if (!cards.empty()) {
//        Card dealt = cards.back();
//        cards.pop_back();
//        return dealt;
//    }
//    return std::nullopt;
//}


std::vector<Card> Deck::dealHand(int numCards, PlayerBase& player) {

    // 拷贝出去的，所以是要创建局部的vector
    std::vector<Card> hand;

    // 预留避免扩容影响效率
    hand.reserve(numCards);
    for (int i = 0; i < numCards && !cards.empty(); ++i) {
        Card dealt = dealCard();
        hand.push_back(dealt);
        player.getHand().push_back(dealt);
    }
    return hand;
}
