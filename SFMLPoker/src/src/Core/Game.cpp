#include <iostream>
#include <memory>
#include "Game.h"
#include "AIPlayer.h"
#include "HumanPlayer.h"
#include "../Utils/CardUtils.h"
#include "../Logger/Logger.h"
#include "../../src/Animation/GUIAnimation.h"

Game::Game(const int botCount) {
    // 创建玩家，筹码1000
    players.push_back(new HumanPlayer("You", 1000, this));

    for (int i = 0; i < botCount; i++) {
        players.push_back(new AIPlayer("Bot" + std::to_string(i + 1), 1000, this));
    }

    // 让玩家是大盲位后的一个位置
    SBPlayerIndex = botCount - 1;
    BBPlayerIndex = botCount;
    currentPlayerIndex = SBPlayerIndex;

    // 图形实例,其中要持有 players[0]指针，要在player之后初始化 因为gui获取交互要更新用户的内部action情况
    gui = new GUI(*this);
}

void Game::updateGameInfo(){
    int activenum = 0;
    int highestBet = getHighestBet();

    // 还没有弃牌并且没有all in 并且不是下注到最高的，就视为还有活动权
    for (PlayerBase* p : players) {
        if (!p->isFolded() &&
            p->getBetAmountALL() != highestBet &&
            p->getChips() != 0) {
            ++activenum;
        }
    }

    canNextRound = activenum == 0;
    gameOver = activenum == 0 && roundState == RoundState::PostRiver;
}

void Game::resetNextRound(){

    // 清空公共牌，vector clear和pot池
    table.reset();

    // Deck()是个右值，这里会移动赋值，性能很好
    deck = Deck();
    deck.shuffle();

    // clear Game 中的Pending状态，这是为了以防万一后面别的地方改动，
    // 实际上最准确的应该是在当前用户提交submit之后reset也贴合next的语义
    gui->resetPendingInput();

    // 先 reset 清除旧状态 再发牌
    for (PlayerBase* p : players) {
        p->reset();
        deck.dealHand(2, *p);
    }
}

void Game::determineWinner(){
    auto winners = CardUtils::determineWinners(this);
    size_t num = winners.size();
    if (num == 0)return;

    LOG_INFO("[INFO] -----------本轮Winner信息如下-----------");
    for (auto winner : winners) {
        // 更新筹码
        winner->setChips(winner->getChips() + table.getPotAmount());
        LOG_INFO("[INFO] Winner: %s ", winner->getName().c_str());
    }
    LOG_INFO("[INFO] ----------------------------------------");
}

// 当前局中最高的下注金额
int Game::getHighestBet() const {
    int highest = 0;
    for (PlayerBase* p : players)
        if (p->getBetAmountALL() > highest)
            highest = p->getBetAmountALL();
    return highest;
}

Table* Game::getTable() { return &table; }
std::vector<PlayerBase*>& Game::getPlayers() { return players; }
void Game::goToNextPlayer() { currentPlayerIndex = (currentPlayerIndex + 1) % players.size(); }

int Game::activePlayersCount() const {
    int count = 0;
    for (PlayerBase* p : players)
        if (!p->isFolded())
            count++;
    return count;
}

void Game::InitRound(){


    // 清空公共牌和pot
    table.reset();

    // 用一个新的临时 Deck 对象，来替换当前 deck
    deck = Deck();
    deck.shuffle();

    // clear Game 中的Pending状态，这是为了以防万一后面别的地方改动，
    // 实际上最准确的应该是在当前用户提交submit之后reset也贴合next的语义
    gui->resetPendingInput();

    // 先 reset 清除旧状态 再发牌
    for (PlayerBase* p : players) {
        p->reset();
        deck.dealHand(2, *p);
    }
}

void Game::CleanupRound() {
    currentPlayerIndex = SBPlayerIndex;
    enableCheck = false;
    gameOver = false;
    canNextRound = false;
}

void Game::updateDealBlinds() {
    PlayerBase* BlindPlayer = players[currentPlayerIndex];

    switch (blindSubState) {
    case BlindSubState::SmallBlind:
        LOG_INFO("[Action] %s 下小盲注 额度: %d", BlindPlayer->getName().c_str(), smallBlind);
        // 设置动画播放结束状态
        if (true) {
            blindSubState = BlindSubState::BigBlind;
            goToNextPlayer();
        }
        break;

    case BlindSubState::BigBlind:
        LOG_INFO("[Action] %s 下大盲注 额度: %d", BlindPlayer->getName().c_str(), bigBlind);
        // 设置动画播放结束状态
        if (true) {
            blindSubState = BlindSubState::Done;
            goToNextPlayer();
        }
        break;

    case BlindSubState::Done:
        LOG_INFO("[Broadcast] BlindSubState::Done ");
        // 设置动画播放结束状态
        if (true) {
            blindSubState = BlindSubState::SmallBlind;
            goToNextRound();
        }
        break;
        // 这里不用moveToNextPlayer()，因为上一轮子状态已经move了
    }
}

void Game::updateBetting() {
    PlayerBase* player = players[currentPlayerIndex];

    // 第一轮大盲位能check, Check 不适用于翻牌前，有盲注存在,这句话就包含了所有的逻辑情况
    //只有在下注等于最高的情况下才能check，如果是第一轮下注根本不可能是最高 因为有盲注的存在
    enableCheck = (player->getBetAmountALL() == getHighestBet());

    switch (bettingSubState) {
    case BettingSubState::CheckPlayerTurn: {
        LOG_INFO("[Broadcast] 到 %s 的回合了 ", player->getName().c_str());

        if (player->isFolded()) {
            LOG_INFO("[Broadcast] %s 已经弃牌,本轮跳过 ", player->getName().c_str());

            gui->getAnMgr().addAnimation(std::make_unique<TextAnimation>(
                "*Broadcast*\n" + player->getName() + " Already Folded, skipping this round",
                gui->getFont(),
                sf::Vector2f(ConfigGUI::TABLE_CENTER_X, ConfigGUI::TABLE_CENTER_Y - 12 * ConfigGUI::OFFSET),
                sf::Vector2f(ConfigGUI::TABLE_CENTER_X, ConfigGUI::TABLE_CENTER_Y - 8 * ConfigGUI::OFFSET),
                1.5f,
                sf::Color::White,
                50
            ));
            // 推进到下一个状态，等待动画播放完毕
            bettingSubState = BettingSubState::SysAnimation;
            break;
        }

        if (player->getChips() == 0) {
            LOG_INFO("[Broadcast] %s 已经All-in,本轮跳过 ", player->getName().c_str());

            gui->getAnMgr().addAnimation(std::make_unique<TextAnimation>(
                "*Broadcast*\n" + player->getName() + " Already All-in, skipping this round",
                gui->getFont(),
                sf::Vector2f(ConfigGUI::TABLE_CENTER_X, ConfigGUI::TABLE_CENTER_Y - 12 * ConfigGUI::OFFSET),
                sf::Vector2f(ConfigGUI::TABLE_CENTER_X, ConfigGUI::TABLE_CENTER_Y - 8 * ConfigGUI::OFFSET),
                1.5f,
                sf::Color::White,
                50
            ));
            // 推进到下一个状态，等待动画播放完毕
            bettingSubState = BettingSubState::SysAnimation;
            break;
        }

        gui->getAnMgr().addAnimation(std::make_unique<TextAnimation>(
            "*Broadcast*\n" + player->getName() + " Round",
            gui->getFont(),
            sf::Vector2f(ConfigGUI::TABLE_CENTER_X, ConfigGUI::TABLE_CENTER_Y - 12 * ConfigGUI::OFFSET),
            sf::Vector2f(ConfigGUI::TABLE_CENTER_X, ConfigGUI::TABLE_CENTER_Y - 8 * ConfigGUI::OFFSET),
            1.5f,
            sf::Color::Yellow,
            50
        ));

        // 推进到下一个状态，等待动画播放完毕
        bettingSubState = BettingSubState::SysAnimation;
        break;
    }

    case BettingSubState::SysAnimation:
        if (gui->getAnMgr().isEmpty()) {
            bettingSubState = BettingSubState::PlayerTurn;
        }
        break;


    case BettingSubState::PlayerTurn: {
        auto act = player->decide(enableCheck);

        // 草台班子做法，这里是逻辑和动画并行，最好是写在人物里，用weakPtr，然后sharePtr放在Mgr那里保证所有权
        roundInfo.actState = PlayerAction::Think;

        // 这里表示还在思考，可以播放idle动画
        if (act == PlayerAction::None) break;

        // 处理行动结果，betAmount在内部自己消化
        player->makeDecision(act);
        bettingSubState = BettingSubState::PlayerAnimation;
        roundInfo.actState = act;

        auto lambda = [act]() {
            switch (act) {
            case PlayerAction::Fold:   return " folds ";
            case PlayerAction::Check:  return " checks ";
            case PlayerAction::Call:   return " calls ";
            case PlayerAction::Raise:  return " raises ";
            default:                   return " acts ";
            }
            };
        std::string str = lambda();
        if (act == PlayerAction::Call || act == PlayerAction::Raise) 
            str = str + std::to_string(player->getCurrentBetAmount());

        gui->getAnMgr().addAnimation(std::make_unique<TextAnimation>(
            player->getName() + str,
            gui->getFont(),
            sf::Vector2f(ConfigGUI::TABLE_CENTER_X, ConfigGUI::TABLE_CENTER_Y - 8 * ConfigGUI::OFFSET),
            sf::Vector2f(ConfigGUI::TABLE_CENTER_X, ConfigGUI::TABLE_CENTER_Y - 8 * ConfigGUI::OFFSET),
            1.5f,
            sf::Color::White,
            50
        ));

        break;
    }
    case BettingSubState::PlayerAnimation: {
        if (gui->getAnMgr().isEmpty()) {
            bettingSubState = BettingSubState::Done;
        }
        break;
    }

    case BettingSubState::Done: {
        LOG_DEBUG("BettingSubState::Done");

        // 用户清空自身Turn的状态
        player->clearTurnDone();

        // Turn结束了清空GUI获取用户的状态,这里不太优雅，因为这里AI来了也清空，
        // 多态的弊端，放在后面又不行，因为每一轮都是不阻塞的，不能在用户行动的时候清空他的行动
        gui->resetPendingInput();

        bettingSubState = BettingSubState::CheckPlayerTurn;

        updateGameInfo();

        if (gameOver) {
            LOG_INFO("[Broadcast] 所有玩家都行动完毕，游戏结束！ ");
            roundState = RoundState::Showdown;
            break;
        }

        if (canNextRound && !gameOver) {
            LOG_INFO("[Broadcast] 无人继续加注 现在翻牌 ");
            goToNextRound();
            // 这里goToNextPlayer在翻牌阶段更新，权责更清晰
        }
        else {
            goToNextPlayer();
        }
        break;
    }
    }
}

void Game::updateDealFlop(){
    LOG_INFO("[Broadcast] DealFlopRound ");
    // 公共牌发3张
    table.addCommunityCard(deck.dealCard());
    table.addCommunityCard(deck.dealCard());
    table.addCommunityCard(deck.dealCard());

    // 归属权应该在这，当发完牌之后再把玩家的所有权移交
    goToNextPlayer();
    // 更新到下一回合
    goToNextRound();
}

void Game::updateDealTurn(){
    LOG_INFO("[Broadcast] DealTurnRound ");
    // 公共牌发1张
    table.addCommunityCard(deck.dealCard());

    // 归属权应该在这，当发完牌之后再把玩家的所有权移交
    goToNextPlayer();
    // 更新到下一回合
    goToNextRound();
}

void Game::updateDealRiver(){
    // 公共牌发1张
    table.addCommunityCard(deck.dealCard());

    // 归属权应该在这，当发完牌之后再把玩家的所有权移交
    goToNextPlayer();
    // 更新到下一回合
    goToNextRound();
}

void Game::updateShowdown() {
    switch (showdownSubState) {
    case ShowdownSubState::Logic: {
        //  结算胜者
        determineWinner();

        // 提交播放动画
        gui->getAnMgr().addAnimation(std::make_unique<TextAnimation>(
            "Next round in 5 seconds...",
            gui->getFont(),
            sf::Vector2f(ConfigGUI::TABLE_CENTER_X, ConfigGUI::TABLE_CENTER_Y - 20 * ConfigGUI::OFFSET),
            sf::Vector2f(ConfigGUI::TABLE_CENTER_X, ConfigGUI::TABLE_CENTER_Y - 7 * ConfigGUI::OFFSET),
            5.0f
        ));

        // 切换到动画状态
        showdownSubState = ShowdownSubState::Animation;
        break;
    }

    case ShowdownSubState::Animation: {
        // 等待动画播放完成
        if (gui->getAnMgr().isEmpty()) {
            showdownSubState = ShowdownSubState::Cleanup;
        }
        //LOG_INFO("[INFO] -----------waiting-----------");
        break;
    }

    case ShowdownSubState::Cleanup: {

        // 所有动画结束，正式进入下一个回合
        roundState = RoundState::Cleanup;
        // 重置子状态
        showdownSubState = ShowdownSubState::Logic;
        break;
    }
    }
}

//  回合逻辑不阻塞主循环，改成 状态机
void Game::updateStateMachine() {
    switch (roundState) {
        case RoundState::Init:
            LOG_INFO("[Broadcast] InitRound ");
            InitRound();
            goToNextRound();
            break;

        case RoundState::Blinds: 
            updateDealBlinds();
            break;

        case RoundState::PreFlop:
            updateBetting();
            break;

        case RoundState::DealFlop:
            updateDealFlop();
            break;

        case RoundState::PostFlop:
            updateBetting();
            break;

            // 发转牌（第4张公共牌）
        case RoundState::DealTurn:
            updateDealTurn();
            break;

            // 转牌后下注
        case RoundState::PostTurn:
            updateBetting();
            break;

            // 发河牌（第5张公共牌）
        case RoundState::DealRiver:
            updateDealRiver();
            break;

            // 河牌后下注
        case RoundState::PostRiver:
            updateBetting();
            break;

            // 摊牌结算
        case RoundState::Showdown:
            updateShowdown();
            break;

            // 回合清理,类似于游戏初始化功能
        case RoundState::Cleanup:
            LOG_INFO("[Broadcast] CleanupRound ");
            CleanupRound();
            goToNextRound();
            break;
        }
}

// 游戏状态机主循环
void Game::StateRun() {
    // 这里可以加一点开始的东西，如果要那种第一次进入房间的等待，可以在updateStateMachine中添加状态是不是第一次玩
    realClock.restart().asSeconds();
    while (gui->isWindowOpen()) {
        AIClock.restart();  // Ai模拟时长用,记录这一帧已经用时多少

        gui->processEvents();

        updateStateMachine();

        gui->render(*this, gameOver);

        // 算上睡眠，真实一帧花费的时间
        realDeltaTime =realClock.restart().asSeconds();
        fpsCounter.update(realDeltaTime);

        // 更新Sys播报动画
        gui->getAnMgr().update(realDeltaTime);
    }
}

void Game::goToNextRound() {
    switch (roundState) {
    case RoundState::Init:
        roundState = RoundState::Blinds;
        break;
    case RoundState::Blinds:
        roundState = RoundState::PreFlop;
        break;
    case RoundState::PreFlop:
        roundState = RoundState::DealFlop;
        break;
    case RoundState::DealFlop:
        roundState = RoundState::PostFlop;
        break;
    case RoundState::PostFlop:
        roundState = RoundState::DealTurn;
        break;
    case RoundState::DealTurn:
        roundState = RoundState::PostTurn;
        break;
    case RoundState::PostTurn:
        roundState = RoundState::DealRiver;
        break;
    case RoundState::DealRiver:
        roundState = RoundState::PostRiver;
        break;
    case RoundState::PostRiver:
        roundState = RoundState::Showdown;
        break;
    case RoundState::Showdown:
        roundState = RoundState::Cleanup;
        break;
    case RoundState::Cleanup:
        roundState = RoundState::Init;
        break;
    default:
        break;
    }
    //bettingSubState = BettingSubState::StartPlayerTurn;
    //resetBettingState(); // 清空本轮下注信息
}

std::vector<PlayerBase*> Game::getWinners(){
    return CardUtils::determineWinners(this);
}

Game::~Game() {
    if (gui)
        delete gui;
    for (PlayerBase* p : players) {
        delete p;
    }
}
