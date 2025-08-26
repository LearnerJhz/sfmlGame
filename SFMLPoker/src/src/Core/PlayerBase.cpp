#include <iostream>
#include "PlayerBase.h"
#include "Game.h"  
#include "../Logger/Logger.h"

PlayerBase::PlayerBase(const std::string& name, int initialChips, Game* game)
        : name(name), chips(initialChips), folded(false), game(game), betAmountALL(0) {}

PlayerBase::PlayerBase(const PlayerBase& other)
        : name(other.name), chips(other.chips), folded(other.folded), game(other.game), betAmountALL(other.betAmountALL) {
    hand = other.hand;  
    //game 是浅拷贝! 后续注意
}

void PlayerBase::makeDecision(PlayerAction act) {
    switch(act) {
    case PlayerAction::Fold:
        fold();
        LOG_INFO("[Action] %s 弃牌(Fold) ", name.c_str());
        break;
    case PlayerAction::Call:
        call();
        LOG_INFO("[Action] %s 跟注(Call) ", name.c_str());
        break;
    case PlayerAction::Check:
        LOG_INFO("[Action] %s 过牌(Check) ", name.c_str());
        break;
    case PlayerAction::Raise:
        bet(betAmount);// 这是本次操作的下注
        LOG_INFO("[Action] %s 下注(Bet) %d ", name.c_str(), betAmountALL);
        break;
    case PlayerAction::None:
        break;
    }
}

void PlayerBase::fold() {
    folded = true;
}

void PlayerBase::bet(int amount) {

    // 防止下注超过现有筹码
    amount = std::min(amount, chips);         
    chips -= amount;
    betAmountALL += amount;

    // pot池更新
    game->getTable()->addBet(amount);        
}

// 跟注
void PlayerBase::call() {

    // 当前最高下注
    int highestBet = game->getHighestBet();            

    // 差额或全部筹码
    betAmount = std::min(highestBet - betAmountALL, chips);      

    if (betAmount == 0) {

        // 没钱跟注/本轮无人加注，视为 check
        check();    
        return;
    }

    // 否则直接下注补齐
    bet(betAmount);    
}

void PlayerBase::check() {
    //std::cout << name << " 过牌 " << std::endl;
}

// return
std::vector<Card>& PlayerBase::getHand() { return hand; }
std::string PlayerBase::getName() const { return name; }
int PlayerBase::getChips() const { return chips; }
int PlayerBase::getCurrentBetAmount() const { return betAmount; }
bool PlayerBase::isFolded() const { return folded; }
int PlayerBase::getBetAmountALL() const { return betAmountALL; }
void PlayerBase::setBetAmount(int amount) { betAmount = amount; }
void PlayerBase::setChips(int newChips) { chips = newChips; }
void PlayerBase::setAction(PlayerAction a) { action = a; }

void PlayerBase::reset() {
    hand.clear();
    folded = false;
    betAmountALL = 0;
    betAmount = 0;
    action = PlayerAction::None;
    // 如果筹码用尽，重置为初始金额
    if (chips == 0) { chips = 1000; }
}

void PlayerBase::clearTurnDone(){
    action = PlayerAction::None;
    betAmount = 0;
}

PlayerBase::~PlayerBase() {}
