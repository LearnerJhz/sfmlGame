#include "Card.h"


//const std::vector<Card::Suit> Card::listAllSuits() {
//    static const std::vector<Card::Suit> suits
//    { Card::Suit::HEARTS, Card::Suit::DIAMONDS, Card::Suit::CLUBS, Card::Suit::SPADES };
//    return suits;
//}
//
//const std::vector<Card::Rank> Card::listAllRanks() {
//    static const std::vector<Card::Rank> ranks =
//    { Card::Rank::TWO, Card::Rank::THREE, Card::Rank::FOUR, Card::Rank::FIVE,
//    Card::Rank::SIX, Card::Rank::SEVEN, Card::Rank::EIGHT, Card::Rank::NINE,
//    Card::Rank::TEN, Card::Rank::JACK, Card::Rank::QUEEN, Card::Rank::KING, Card::Rank::ACE };
//    return ranks;
//}

Card::Card(Suit& suit, Rank& rank) : suit(suit), rank(rank) {}

std::string Card::getDescription() const {
    static std::map<Suit, std::string> suitSymbols = {
            {Suit::HEARTS, "0"}, {Suit::DIAMONDS, "1"},
            {Suit::CLUBS, "2"}, {Suit::SPADES, "3"}
    };

    static std::map<Rank, std::string> rankNames = {
            {Rank::TWO, "2"}, {Rank::THREE, "3"}, {Rank::FOUR, "4"}, {Rank::FIVE, "5"},
            {Rank::SIX, "6"}, {Rank::SEVEN, "7"}, {Rank::EIGHT, "8"}, {Rank::NINE, "9"},
            {Rank::TEN, "10"}, {Rank::JACK, "J"}, {Rank::QUEEN, "Q"}, {Rank::KING, "K"},
            {Rank::ACE, "A"}
    };

    return suitSymbols[suit] + rankNames[rank];
}

bool Card::isGreaterThan(const Card& other) const {
    return getRankValue(rank) > getRankValue(other.rank);
}

int Card::getRankValue(Rank rank) {
    return static_cast<int>(rank) + 2; // Adjusted for 2 being the lowest rank
}

Card::Rank Card::getRank() const {
    return rank;
}

Card::Suit Card::getSuit() const {
    return suit;
}

std::string Card::cardKey(const Card& card) {
    int r = getRankValue(card.getRank());
    std::string rankStr;
    if (r >= 2 && r <= 10)
        rankStr = std::to_string(r);
    else if (r == 11)
        rankStr = "J";
    else if (r == 12)
        rankStr = "Q";
    else if (r == 13)
        rankStr = "K";
    else if (r == 14)
        rankStr = "A";


    int s = static_cast<int>(card.getSuit());
    char suitChar = 'X';
    if      (s == 0) suitChar = 'C';
    else if (s == 1) suitChar = 'D';
    else if (s == 2) suitChar = 'H';
    else if (s == 3) suitChar = 'S';

    return rankStr + suitChar;
}
