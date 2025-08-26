#pragma once
#include "PlayerBase.h"

class HumanPlayer : public PlayerBase {
public:
    HumanPlayer(const std::string& name, int initialChips, Game* game);
    PlayerBase::PlayerAction decide(bool enableCheck) override;     // user不打算用，直接用GUI里的方便点，可以直接设置
    ~HumanPlayer() override;
};


