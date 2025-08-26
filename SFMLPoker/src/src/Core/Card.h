#pragma once
#include <string>
#include <map>
#include <vector>
class Card {
public:
    // 牌型
    enum class Suit {
        HEARTS, DIAMONDS, CLUBS, SPADES
    };

    // 牌rank
    enum class Rank {
        TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN,
        JACK, QUEEN, KING, ACE
    };

 
    static const std::vector<Card::Suit> listAllSuits() {
        return { Card::Suit::HEARTS, Card::Suit::DIAMONDS, Card::Suit::CLUBS, Card::Suit::SPADES };
    }
// 注释不能加上面，编码问题编译器会识别成代码，因为这个return{}函数体的原因

    static const std::vector<Card::Rank> listAllRanks() {
        return { Card::Rank::TWO, Card::Rank::THREE, Card::Rank::FOUR, Card::Rank::FIVE,
                Card::Rank::SIX, Card::Rank::SEVEN, Card::Rank::EIGHT, Card::Rank::NINE,
                Card::Rank::TEN, Card::Rank::JACK, Card::Rank::QUEEN, Card::Rank::KING, Card::Rank::ACE };
    } 

    Card(Suit& suit, Rank& rank);                   // 根据传花色与点数创建一张牌
    std::string getDescription() const;             // 返回描述，花型+大小
    bool isGreaterThan(const Card& other) const;    // 比较大小
    Rank getRank() const;
    Suit getSuit() const;
    static int getRankValue(Rank rank);             // Rank 转换成整数

    static std::string cardKey(const Card& card);   // 转成字符串键 如 "10S", "AH"

private:
    Suit suit;
    Rank rank;
};
