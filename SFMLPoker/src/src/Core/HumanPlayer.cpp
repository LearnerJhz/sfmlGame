#include "HumanPlayer.h"

HumanPlayer::HumanPlayer(const std::string &name, int initialChips, Game *game)
        : PlayerBase(name, initialChips, game) {}

PlayerBase::PlayerAction HumanPlayer::decide(bool enableCheck) {

    return action; 

}

HumanPlayer::~HumanPlayer(){}
