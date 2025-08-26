#include "CardUtils.h"
#include <iostream>
#include <map>
#include <algorithm>
#include <set>
#include <random>

// 这个主要是为了不持有game，避免扩散
class DummyPlayer : public PlayerBase {
public:
    DummyPlayer (const std::string& n)
            : PlayerBase(n, 0, nullptr)
    {}
    PlayerBase::PlayerAction decide(bool enableCheck) override {
        return PlayerAction::None;
    }
};

// 平局会返回null
PlayerBase* CardUtils::compareHands(Game* game) {
    return compareHands(game->getPlayers(), game->getTable()->getCommunityCards());
}
// 平局会返回null
PlayerBase* CardUtils::compareHands(std::vector<PlayerBase*>& players, const std::vector<Card>& communityCards) {
    PlayerBase* winner = nullptr;

    // 0 比任何有效牌都小（因为 evaluateHand 最低是 1）
    int bestHandValue = 0;

    for (PlayerBase* player : players) {
        // 跳过弃牌的
        if (player->isFolded()) continue;

        int handValue = evaluateHand(player->getHand(), communityCards);
        if (handValue > bestHandValue) {
            bestHandValue = handValue;
            winner = player;
        }

        // 手牌等级一样，比点数大小
        else if (handValue == bestHandValue && winner != nullptr) {
            Card::Rank playerHighestRank = getHighestRank(player->getHand(), communityCards);
            Card::Rank winnerHighestRank = getHighestRank(winner->getHand(), communityCards);

            if (playerHighestRank > winnerHighestRank) {
                winner = player;
            }
        }
    }
    return winner;
}

std::vector<PlayerBase*> CardUtils::determineWinners(Game* game) {
    return determineWinners(game->getPlayers(), game->getTable()->getCommunityCards());
}

std::vector<PlayerBase*> CardUtils::determineWinners(
    const std::vector<PlayerBase*>& players,
    const std::vector<Card>& communityCards) {

    std::vector<PlayerBase*> winners;
    int bestHandValue = 0;

    for (PlayerBase* player : players) {
        if (player->isFolded()) continue;

        int handValue = evaluateHand(player->getHand(), communityCards);

        if (handValue > bestHandValue) {
            bestHandValue = handValue;
            winners.clear();
            winners.push_back(player);
        }
        else if (handValue == bestHandValue) {
            if (winners.empty()) {
                winners.push_back(player);
            }
            else {
                Card::Rank playerRank = getHighestRank(player->getHand(), communityCards);
                Card::Rank winnerRank = getHighestRank(winners[0]->getHand(), communityCards);

                if (playerRank > winnerRank) {
                    winners.clear();
                    winners.push_back(player);
                }
                else if (playerRank == winnerRank) {
                    winners.push_back(player); // 平局
                }
            }
        }
    }

    //如果为空的话，说明大家都牌都没形成有效牌，都视作赢家，至于是否按照高牌兜底规则，可以后续增加
    if (winners.empty()) {
        winners = players;
    }

    return winners;
}

// 返回的越大牌越强，没有组成值则返回1
int CardUtils::evaluateHand(const std::vector<Card>& playerHand, const std::vector<Card>& communityCards) {
    std::vector<Card> hand = playerHand;
    hand.insert(hand.end(), communityCards.begin(), communityCards.end());
    sortCardsByDecreasingRank(hand);

    // 返回的越 大 表示牌越强
    if (isRoyalFlush(hand)) return 10;
    if (isStraightFlush(hand) != Card::Rank::TWO) return 9;
    if (isFourOfAKind(hand) != Card::Rank::TWO) return 8;
    if (isFullHouse(hand) != Card::Rank::TWO) return 7;
    if (isFlush(hand) != Card::Rank::TWO) return 6;
    if (isStraight(hand) != Card::Rank::TWO) return 5;
    if (isThreeOfAKind(hand) != Card::Rank::TWO) return 4;
    if (isTwoPair(hand) != Card::Rank::TWO) return 3;
    if (isPair(hand) != Card::Rank::TWO) return 2;
    return 1;
}

Card::Rank CardUtils::getHighestRank(const std::vector<Card>& playerHand, const std::vector<Card>& communityCards) {
    std::vector<Card> hand = playerHand;
    hand.insert(hand.end(), communityCards.begin(), communityCards.end());
    sortCardsByDecreasingRank(hand);

    if (isRoyalFlush(hand)) return Card::Rank::ACE;
    if (isStraightFlush(hand) != Card::Rank::TWO) return isStraightFlush(hand);
    if (isFourOfAKind(hand) != Card::Rank::TWO) return isFourOfAKind(hand);
    if (isFullHouse(hand) != Card::Rank::TWO) return isFullHouse(hand);
    if (isFlush(hand) != Card::Rank::TWO) return isFlush(hand);
    if (isStraight(hand) != Card::Rank::TWO) return isStraight(hand);
    if (isThreeOfAKind(hand) != Card::Rank::TWO) return isThreeOfAKind(hand);
    if (isTwoPair(hand) != Card::Rank::TWO) return isTwoPair(hand);
    if (isPair(hand) != Card::Rank::TWO) return isPair(hand);
    return hand[0].getRank();
}

std::string CardUtils::getCombinationName(const std::vector<Card> &playerHand, const std::vector<Card> &communityCards) {
    std::vector<Card> hand = playerHand;
    hand.insert(hand.end(), communityCards.begin(), communityCards.end());
    sortCardsByDecreasingRank(hand);

    std::string combinationName;

    if (isRoyalFlush(hand)) combinationName = "Royal Flush";
    else if (isStraightFlush(hand) != Card::Rank::TWO) combinationName = "Straight Flush";
    else if (isFourOfAKind(hand) != Card::Rank::TWO) combinationName = "Four of a Kind";
    else if (isFullHouse(hand) != Card::Rank::TWO) combinationName = "Full House";
    else if (isFlush(hand) != Card::Rank::TWO) combinationName = "Flush";
    else if (isStraight(hand) != Card::Rank::TWO) combinationName = "Straight";
    else if (isThreeOfAKind(hand) != Card::Rank::TWO) combinationName = "Three of a Kind";
    else if (isTwoPair(hand) != Card::Rank::TWO) combinationName = "Two Pair";
    else if (isPair(hand) != Card::Rank::TWO) combinationName = "Pair";
    else combinationName = "High Card";

    return combinationName;
}

void CardUtils::printCombination(const std::vector<Card>& playerHand, const std::vector<Card>& communityCards) {
    std::cout << getCombinationName(playerHand, communityCards);
}

//// 蒙特卡洛模拟法,numPlayers是目前active的玩家数量
//size_t CardUtils::calculateWinCount(PlayerBase& player, const std::vector<Card>& communityCards, 
//    int numPlayers, const int SIMULATIONS) {
//    size_t winCount = 0;
//
//    // 拿到现有牌，插入公共牌
//    std::vector<Card> hand = player.getHand();
//    hand.insert(hand.end(), communityCards.begin(), communityCards.end());
//
//    // 排除了两张手牌 + 所有公共牌，得到新的deck，这个deck后续每次都要复制然后拷贝一次
//    Deck deck(hand);
//
//    // 待增加的公共牌
//    int num = 5 - static_cast<int>(communityCards.size());
//
//    // 模拟
//    for (int sim = 0; sim < SIMULATIONS; ++sim) {
//
//        //  复制并洗牌，有一点性能上的不优雅，但是微乎其微
//        Deck simulationDeck(deck);
//        simulationDeck.shuffle();
//
//        // 复制一份公共牌堆，然后模拟翻牌
//        std::vector<Card> simCommunityCards = communityCards;
//        for (int i = 0; i < num; ++i)
//            simCommunityCards.push_back(simulationDeck.dealCard());
//
//        // 发牌给所有对手
//        std::vector<PlayerBase*> opps;
//
//        std::vector<DummyPlayer> opponents; // compareHands要的是PlayerBase*类型，不想new所以放这里
//        opponents.reserve(numPlayers);      // 预分配空间避免指针失效，后面要比较！！！！
//
//        // 创建对手对象
//        for (int i = 0; i < numPlayers - 1; ++i) {
//            opponents.emplace_back("Opponent " + std::to_string(i + 1));
//            simulationDeck.dealHand(2, opponents.back());
//            opps.push_back(&opponents.back());
//        }
//
//        // 把自己放进去
//        opps.push_back(&player);
//
//        auto winners = determineWinners(opps, simCommunityCards);
//        for (PlayerBase* p : winners) {
//            if (p == &player) {
//                ++winCount;
//                break;
//            }
//        }
//    }
//    return winCount;
//}

void CardUtils::sortCardsByDecreasingRank(std::vector<Card>& cards) {
    std::sort(cards.begin(), cards.end(), [](const Card& a, const Card& b) {
        return a.isGreaterThan(b);
    });
}

bool CardUtils::isRoyalFlush(const std::vector<Card>& hand) {
    return isStraightFlush(hand) == Card::Rank::ACE;
}

Card::Rank CardUtils::isStraightFlush(const std::vector<Card>& hand) {
    std::map<Card::Suit, std::vector<Card::Rank>> suitMap;

    // 按花色分类
    for (const Card& card : hand) {
        suitMap[card.getSuit()].push_back(card.getRank());
    }

    // 只有 > 5 才有可能形成同花顺
    for (auto& pair : suitMap) {
        std::vector<Card::Rank>& ranks = pair.second;
        if (ranks.size() >= 5) {

            // 将该花色的牌点数按从大到小排序，为了方便找顺子
            std::sort(ranks.begin(), ranks.end(), std::greater<Card::Rank>());
            int consecutive = 1;
            for (size_t i = 1; i < ranks.size(); i++) {
                if (static_cast<int>(ranks[i - 1]) - 1 == static_cast<int>(ranks[i])) {
                    consecutive++;
                    if (consecutive >= 5) {
                        return ranks[i - 4]; // 返回这5张中的最小点数
                    }
                } 
                else {
                    consecutive = 1;
                }
            }
        }
    }

    // 返回 TWO，表示没有同花顺
    return Card::Rank::TWO; // Return lowest possible rank if no straight flush
}

Card::Rank CardUtils::isFourOfAKind(const std::vector<Card>& hand) {
    return findSameRank(hand, 4);
}

Card::Rank CardUtils::isFullHouse(const std::vector<Card>& hand) {
    std::map<Card::Rank, int> rankCount;

    // 统计每种点数的牌出现次数
    for (const Card& card : hand) {
        rankCount[card.getRank()]++;
    }

    Card::Rank threeOfKind = Card::Rank::TWO;
    Card::Rank pair = Card::Rank::TWO;

    // 优先点数更大的三张
    for (const auto& entry : rankCount) {
        if (entry.second >= 3) {
            if (threeOfKind == Card::Rank::TWO || entry.first > threeOfKind) {
                threeOfKind = entry.first;
            }
        }
    }

    // 点数出现 >=2 ，且不是刚才选中的三条点数，优先点数更大的
    for (const auto& entry : rankCount) {
        if (entry.second >= 2 && entry.first != threeOfKind) {
            if (pair == Card::Rank::TWO || entry.first > pair) {
                pair = entry.first;
            }
        }
    }

    // 返回三条的点数代表这个葫芦的主牌大小 否则返回 TWO 表示不是葫芦
    return (threeOfKind != Card::Rank::TWO && pair != Card::Rank::TWO) ? threeOfKind : Card::Rank::TWO;
}

Card::Rank CardUtils::isFlush(const std::vector<Card>& hand) {
    std::map<Card::Suit, std::vector<Card>> suitMap;

    // 把每张牌按照花色分类存入 suitMap
    for (const Card& card : hand) {
        suitMap[card.getSuit()].push_back(card);
    }

    // 某个花色的牌数 >= 5，同花
    for (auto& entry : suitMap) {
        if (entry.second.size() >= 5) {
            return entry.second[0].getRank(); // 第一张牌的点数
        }
    }
    // 如果没有同花，返回最小点数 TWO
    return Card::Rank::TWO;
}

Card::Rank CardUtils::isStraight(const std::vector<Card>& hand) {
    std::set<Card::Rank, std::greater<Card::Rank>> uniqueRanks;

    // 把所有牌的点数插入 set，insert有自动去重
    for (const Card& card : hand) {
        uniqueRanks.insert(card.getRank()); 
    }

    // set 转成 vector，方便后续按索引访问
    std::vector<Card::Rank> sortedRanks(uniqueRanks.begin(), uniqueRanks.end());
    int num = 1;

    for (size_t i = 1; i < sortedRanks.size(); i++) {
        if (static_cast<int>(sortedRanks[i - 1]) - 1 == static_cast<int>(sortedRanks[i])) {
            num++;
            if (num >= 5) {
                return sortedRanks[i - 4]; // 最低那张的点数
            }
        } else {
            num = 1;
        }
    }

    return Card::Rank::TWO;
}

Card::Rank CardUtils::isThreeOfAKind(const std::vector<Card>& hand) {
    return findSameRank(hand, 3);
}

Card::Rank CardUtils::isTwoPair(const std::vector<Card>& hand) {
    Card::Rank firstPair = Card::Rank::TWO;
    Card::Rank secondPair = Card::Rank::TWO;

    std::map<Card::Rank, int> rankCount;
    for (const Card& card : hand) {
        rankCount[card.getRank()]++;
    }

    for (const auto& entry : rankCount) {
        if (entry.second >= 2) {
            if (firstPair == Card::Rank::TWO) {
                firstPair = entry.first;
            } else {
                secondPair = entry.first;
            }
        }
    }

    if (firstPair != Card::Rank::TWO && secondPair != Card::Rank::TWO) {
        return (firstPair > secondPair) ? firstPair : secondPair;
    }

    return Card::Rank::TWO;
}

Card::Rank CardUtils::isPair(const std::vector<Card>& hand) {
    return findSameRank(hand, 2);
}

Card::Rank CardUtils::findSameRank(const std::vector<Card>& hand, int count) {
    std::map<Card::Rank, int> rankCount;
    for (const Card& card : hand) {
        rankCount[card.getRank()]++;
    }
    for (const auto& entry : rankCount) {
        if (entry.second == count) {
            return entry.first;
        }
    }
    return Card::Rank::TWO;
}