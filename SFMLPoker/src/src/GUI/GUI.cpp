#include "GUI.h"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include "../Core/Card.h"
#include "../Core/PlayerBase.h"
#include "../Core/Table.h"
#include "../Core/Game.h"
#include "../Utils/CardUtils.h"
#include "../Logger/Logger.h"

GUI::GUI(Game& game) :
        window(sf::VideoMode(ConfigGUI::WINDOW_WIDTH, ConfigGUI::WINDOW_HEIGHT), "Texas Poker Game"),
        game(game) {
    window.setFramerateLimit(ConfigGUI::FPS);// 可以选择在主循环手动控制

    // 构造函数直接下注？？待改进
    pendingInput.betAmount = game.getSmallBlind();
    sliderMin = 0;

    // 拼接路径
    assetsFolder = ConfigGUI::ASSETS_FOLDER;
    cardsFolder  = ConfigGUI::ASSETS_FOLDER + '/' + ConfigGUI::CARDS_FOLDER;
    fontsFolder  = ConfigGUI::ASSETS_FOLDER + '/' + ConfigGUI::FONTS_FOLDER;

    // 资源和字体,是否要改成try catch？或者工厂模式
    if (!loadAssets()) {
        LOG_ERROR("!!! 加载资源发生错误 ");
    }

    setupButtons();
}

GUI::~GUI() {}

// 加载资源和字体 loadAllCards
bool GUI::loadAssets() {
    bool cardsLoadSuccess = loadAllCards(cardTextures, cardsFolder);
    bool fontLoadSuccess  = font.loadFromFile(fontsFolder + "/Arial.ttf");
    if (!(cardsLoadSuccess && fontLoadSuccess)) {
        LOG_ERROR("!!! 卡牌或字体加载发生错误");
        return false;
    }
    LOG_INFO("资源加载成功");
    return true;
}

bool GUI::loadAllCards(std::map<std::string, sf::Texture>& cardTextures,
                       const std::string& baseFolder)
{
    bool returnCode = true;
    for (auto &suit : suits) {
        for (auto &r : ranks) {
            std::string key = r + suit[0];  // 如 "2C"，标识点数和花色，CDHS，表示草花，方块，心，黑桃
            std::string fileName = baseFolder + "/" + suit + "/" +
                                   suit[0] + r + ".png";
            sf::Texture texture;
            if (!texture.loadFromFile(fileName)) {
                LOG_ERROR("!!! 加载错误: %s", fileName.c_str());
                returnCode = false;
                continue;
            }
            cardTextures[key] = texture;
        }
    }
    return returnCode;
}

// 初始化各类按钮
void GUI::setupButtons() {

    // 设置样式
    sf::Vector2f buttonSize(ConfigGUI::BUTTON_WIDTH, ConfigGUI::BUTTON_HEIGHT);
    sf::Color buttonColor(200,200,200); // 浅灰色
    sf::Color outlineColor = sf::Color::Black;

    // Fold, Call, check,Rasie
    setupButtonWithText(buttonSize, buttonColor, outlineColor,
        foldButton, foldButtonText, "Fold",
        ConfigGUI::BUTTON_FOLD_X, ConfigGUI::BUTTON_Y);
    setupButtonWithText(buttonSize, buttonColor, outlineColor,
        checkButton, checkButtonText, "Check",
        ConfigGUI::BUTTON_CHECK_X, ConfigGUI::BUTTON_Y);
    setupButtonWithText(buttonSize, buttonColor, outlineColor,
        callButton, callButtonText, "Call",
        ConfigGUI::BUTTON_CALL_X, ConfigGUI::BUTTON_Y);
    setupButtonWithText(buttonSize, buttonColor, outlineColor,
        raiseButton, raiseButtonText, "Raise",
        ConfigGUI::BUTTON_RAISE_X, ConfigGUI::BUTTON_Y);

    // 滑动条
    setUpSlider(outlineColor);
}

void GUI::setupButtonWithText(sf::Vector2f buttonSize, sf::Color buttonColor, sf::Color outlineColor,
                      sf::RectangleShape &button, sf::Text &buttonText, const std::string &text,
                      const int posX, const int posY) {
    button.setSize(buttonSize);
    button.setFillColor(buttonColor);
    button.setOutlineColor(outlineColor);
    button.setOutlineThickness(ConfigGUI::OUTLINE_THICKNESS);
    button.setPosition(posX, posY);

    buttonText.setFont(font);
    buttonText.setCharacterSize(ConfigGUI::TEXT_SIZE);
    buttonText.setFillColor(sf::Color::Black);
    buttonText.setString(text);
    {
        sf::FloatRect bounds = buttonText.getLocalBounds();

        // 设置 origin 为对象中心 居中对齐
        buttonText.setOrigin(bounds.left + bounds.width / 2,
                                 bounds.top + bounds.height / 2);

        //button.getPosition() 返回按钮左上角的位置 (x, y)
        buttonText.setPosition(
                button.getPosition().x + buttonSize.x / 2,
                button.getPosition().y + buttonSize.y / 2
        );
    }
}

void GUI::setUpSlider(sf::Color &outlineColor) {
    sliderTrack.setSize(sf::Vector2f(ConfigGUI::SLIDER_WIDTH, ConfigGUI::SLIDER_HEIGHT));
    sliderTrack.setFillColor(sf::Color::White);
    sliderTrack.setOutlineColor(outlineColor);
    sliderTrack.setOutlineThickness(ConfigGUI::OUTLINE_THICKNESS);
    sliderTrack.setPosition(ConfigGUI::SLIDER_X, ConfigGUI:: SLIDER_Y);

    // 创建滑块
    sliderKnob.setRadius(ConfigGUI::KNOB_RADIUS);
    sliderKnob.setFillColor(sf::Color::Red);
    sliderKnob.setPosition(
            sliderTrack.getPosition().x - sliderKnob.getRadius(),
            sliderTrack.getPosition().y - sliderKnob.getRadius() + (sliderTrack.getSize().y / 2.f)
    );

    isDraggingKnob = false;

    // 在实际游戏中，这些值可能取决于游戏状态，比如说跟注的状况，具体参考规则
    sliderMax = game.getPlayers()[0]->getChips();

    pendingInput.betAmount = sliderMin;
    updateBetFromKnob();
}

// 同步 滑块位置 和 下注数
void GUI::updateBetFromKnob() {
    float trackX = sliderTrack.getPosition().x;
    float trackW = sliderTrack.getSize().x;
    if (isDraggingKnob) {
        float knobCenterX = sliderKnob.getPosition().x + sliderKnob.getRadius();
        float fraction = (knobCenterX - trackX) / trackW;
        if (fraction < 0.f) fraction = 0.f;
        if (fraction > 1.f) fraction = 1.f;
        int range = sliderMax - sliderMin;
        pendingInput.betAmount = sliderMin + static_cast<int>(range * fraction);
    } 
    else {
        float fraction = (static_cast<float>(pendingInput.betAmount) - sliderMin) / (sliderMax - sliderMin);
        if (fraction < 0.f) fraction = 0.f;
        if (fraction > 1.f) fraction = 1.f;
        float knobCenterX = trackX + fraction * trackW;
        float r = sliderKnob.getRadius();
        sliderKnob.setPosition(knobCenterX - r,
                               sliderTrack.getPosition().y + (sliderTrack.getSize().y / 2.f) - r);
    }
}

// 处理 SFML 事件 非阻塞事件队列接口,把当前队列中积压的事件都处理完
void GUI::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        switch (event.type) {
        case sf::Event::KeyPressed:
            if (event.key.code == sf::Keyboard::X) {
                cheatModeEnabled = !cheatModeEnabled; 
            }
            break;

        case sf::Event::Closed:
            handleCloseEvent();
            break;
        case sf::Event::MouseButtonPressed:
            handleMousePressed(event.mouseButton);
            break;
        case sf::Event::MouseButtonReleased:
            handleMouseReleased(event.mouseButton);
            break;
        case sf::Event::MouseMoved:
            handleMouseMoved(event.mouseMove);
            break;
        default:
            break;
        }
    }
}

void GUI::handleCloseEvent() {
    window.close();
}

// 鼠标点击事件
void GUI::handleMousePressed(const sf::Event::MouseButtonEvent& mb) {
    if (mb.button != sf::Mouse::Left) return;
    sf::Vector2f pos(float(mb.x), float(mb.y));

    // 只处理滑动条旋钮的拖动
    if (sliderKnob.getGlobalBounds().contains(pos)) {
        isDraggingKnob = true;
    }

    // 重置按下的按钮
    pressedButton = ButtonType::None;

    // 记录按下的按钮,设置高亮
    if (foldButton.getGlobalBounds().contains(pos)) {
        pressedButton = ButtonType::Fold;
        setButtonClicked(foldButton);
    }
    else if (callButton.getGlobalBounds().contains(pos)) {
        pressedButton = ButtonType::Call;
        setButtonClicked(callButton);
    }
    else if (raiseButton.getGlobalBounds().contains(pos)) {
        pressedButton = ButtonType::Raise;
        setButtonClicked(raiseButton);
    }    
    else if (checkButton.getGlobalBounds().contains(pos)) {
        pressedButton = ButtonType::Check;
        setButtonClicked(checkButton);
    }
}

void GUI::handleMouseReleased(const sf::Event::MouseButtonEvent& mb) {
    if (mb.button != sf::Mouse::Left) return;
    sf::Vector2f pos(float(mb.x), float(mb.y));

    // 结束滑动条拖动
    isDraggingKnob = false;

    // 确保松开时还在按钮区域内,如果之前没点到对应的按钮，就不用继续看了
    if (pressedButton == ButtonType::None) return;

    // 获取玩家指针
    auto* hp = game.getPlayers()[0];
    if (!hp) return; 

    // 处理按钮点击 确保松开时触发,目前pending和实际的act是一样的，后续可以通过结构体的submit来确认更改
    if (foldButton.getGlobalBounds().contains(pos)) {
        pendingInput.action = PlayerAction::Fold;
        hp->setAction(PlayerAction::Fold);
        pendingInput.submitted = true;
    }
    else if (callButton.getGlobalBounds().contains(pos)) {
        pendingInput.action = PlayerAction::Call;
        hp->setAction(PlayerAction::Call);
        pendingInput.submitted = true;
    }
    else if (raiseButton.getGlobalBounds().contains(pos)) {
        pendingInput.action = PlayerAction::Raise;
        hp->setAction(PlayerAction::Raise);
        pendingInput.submitted = true;
        hp->setBetAmount(pendingInput.betAmount);
    }
    else if (checkButton.getGlobalBounds().contains(pos)) {
        pendingInput.action = PlayerAction::Check;
        hp->setAction(PlayerAction::Check);
        pendingInput.submitted = true;
    }

    // 恢复所有按钮的默认颜色，这里偷懒，实际按照名字对应恢复好点
    setButtonNormal(foldButton);
    setButtonNormal(callButton);
    setButtonNormal(raiseButton);
    setButtonNormal(checkButton);

    // 重置按钮
    pressedButton = ButtonType::None;
}

void GUI::handleMouseMoved(const sf::Event::MouseMoveEvent& mm) {

    // 悬停效果：检查鼠标位置并设置按钮颜色
    sf::Vector2f pos(float(mm.x), float(mm.y));

    // 没点击到的时候
    if (pressedButton == ButtonType::None) {
        setButtonNormal(foldButton);
        setButtonNormal(callButton);
        setButtonNormal(checkButton);
        setButtonNormal(raiseButton);

        if (foldButton.getGlobalBounds().contains(pos)) {
            setButtonHover(foldButton);
        }
        else if (callButton.getGlobalBounds().contains(pos)) {
            setButtonHover(callButton);
        }
        else if (raiseButton.getGlobalBounds().contains(pos)) {
            setButtonHover(raiseButton);
        }      
        else if (checkButton.getGlobalBounds().contains(pos)) {
            setButtonHover(checkButton);
        }
    }

    // 只有前面设置了拖动，才移动
    if (!isDraggingKnob) return;
    float mouseX = float(mm.x);
    float trackX = sliderTrack.getPosition().x;
    float trackW = sliderTrack.getSize().x;
    float r      = sliderKnob.getRadius();

    // 计算新坐标
    float newX = std::max(mouseX, trackX);
    newX = std::min(newX, trackX + trackW);

    // 因为设置圆也是设置左上角，所以要偏移
    sliderKnob.setPosition(newX - r,
        sliderTrack.getPosition().y + sliderTrack.getSize().y / 2 - r);

    updateBetFromKnob();
}

// 根据 cards，从 startX, y 开始，间隔 spacing 绘制
void GUI::drawCards(const std::vector<Card>& cards, float startX, float y, float spacing) {
    for (size_t i = 0; i < cards.size(); i++) {

        // 获取牌的纹理键 用于查找贴图，比如 "AS" 表示 A“黑桃”，"QC" 表示 Q“草花”
        std::string key = Card::cardKey(cards[i]);
        auto it = cardTextures.find(key);
        sf::Sprite cardSprite;
        cardSprite.setPosition(startX + i * spacing, y);
        if (it != cardTextures.end()) {
            cardSprite.setTexture(it->second);
            window.draw(cardSprite);
            //continue;
        }

        //// 如果某张牌对应的贴图没加载成功，就用一个红色占位框代替，"QC" 表示黑桃 Q
        //sf::RectangleShape placeholder(sf::Vector2f(ConfigGUI::CARD_WIDTH, ConfigGUI::CARD_HEIGHT));
        //placeholder.setFillColor(sf::Color::Red);
        //placeholder.setPosition(startX + i * spacing, y);
        //window.draw(placeholder);
        //// 设置文本
        //sf::Text phText;
        //phText.setFont(font);
        //phText.setCharacterSize(20);
        //phText.setFillColor(sf::Color::White);
        ////phText.setString(key);
        //phText.setPosition(startX + i * spacing + 10, y + 10);
        //window.draw(phText);
    }
}

void GUI::drawAICardsAndText(const bool gameEnded) {
    std::vector<PlayerBase*> players = game.getPlayers();
    size_t num = players.size();

    // basic 设置
    const float centerX = ConfigGUI::TABLE_CENTER_X - 10*ConfigGUI::OFFSET;
    const float centerY = ConfigGUI::TABLE_CENTER_Y;
    const float radius = ConfigGUI::CIRCLE_RADIUS - 7 * ConfigGUI::OFFSET;

    const float baseAngle = 3 * ConfigGUI::M_PI / 2;   
    const float angleStep = -2 * ConfigGUI::M_PI / num;        

    for (size_t i = 1; i < players.size(); ++i) {
        // 玩家 i 的角度 顺时针均分
        float angle = baseAngle + i * angleStep;
        float x = centerX + radius * cos(angle);
        float y = centerY - radius * sin(angle);

        std::string botTextBlock = "";
        if (players[i]->isFolded())
            botTextBlock += "Folded\t";

        botTextBlock +=
                players[i]->getName()
                + "\n\tBalance: "
                + std::to_string(players[i]->getChips())
                + "\n\tBet: "
                + std::to_string(players[i]->getBetAmountALL());

        const int Bot_X = x + ConfigGUI::OFFSET;
        const int Bot_Y = y - 7 * ConfigGUI::OFFSET;
        drawText(botTextBlock, Bot_X, Bot_Y);

        // 游戏结束才亮牌
        if (!gameEnded)continue;

        std::vector<Card> hand = players[i]->getHand();
        drawCards(hand, x, y, ConfigGUI::CARD_SPACING);
        
    }
}

// 根据人类玩家相对于当前最高赌注的下注金额 更新call按钮的标签,也就是check切换
void GUI::updateButtonLabels(int currentBet, const std::vector<PlayerBase*>& players) {
    if (players.empty()) return;

    // 这里要用players[0]来获取
    PlayerBase* human = players[0];
    bool canCheck = (human->getBetAmountALL() >= currentBet || currentBet == 0);
    checkButtonText.setString(canCheck ? "Check" : "X");
    checkButtonText.setFillColor(canCheck ? sf::Color::Black : sf::Color::Red);
    checkButtonText.setCharacterSize(ConfigGUI::TEXT_SIZE);

    sf::FloatRect text = checkButtonText.getLocalBounds();
    checkButtonText.setOrigin(text.left + text.width / 2.f,
        text.top + text.height / 2.f);
    checkButtonText.setPosition(
        checkButton.getPosition().x + checkButton.getSize().x / 2.f,
        checkButton.getPosition().y + checkButton.getSize().y / 2.f
    );

    // 更新进度条来匹配当前的手头筹码数量
    sliderMax = human->getChips();

}

// button和text
void GUI::drawButtonsWithTexts() {
    window.draw(foldButton);
    window.draw(checkButton);
    window.draw(callButton);
    window.draw(raiseButton);
    window.draw(foldButtonText);
    window.draw(checkButtonText);
    window.draw(callButtonText);
    window.draw(raiseButtonText);
}

void GUI::setButtonNormal(sf::RectangleShape& button){

    //浅灰色
    sf::Color buttonColor(200, 200, 200);
    button.setFillColor(buttonColor);
}

void GUI::setButtonHover(sf::RectangleShape& button){

    //亮灰色
    sf::Color buttonColor(250, 250, 250);
    button.setFillColor(buttonColor);
}

void GUI::setButtonClicked(sf::RectangleShape& button){

    //深灰色
    sf::Color buttonColor(120, 120, 120);
    button.setFillColor(buttonColor);
}

void GUI::drawSlider() {
    window.draw(sliderTrack);
    window.draw(sliderKnob);
}

void GUI::drawText(const std::string &content, const int &Pos_X, const int &Pos_Y, bool centre,int multiple) {
    sf::Text text;
    text.setFont(font);
    text.setCharacterSize(ConfigGUI::TEXT_SIZE * multiple);
    text.setFillColor(sf::Color::White);
    text.setString(content);
    text.setPosition(Pos_X, Pos_Y);

    // 文本设置原点
    if (centre) {
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.left + bounds.width / 2.f,
                       bounds.top + bounds.height / 2.f);
    }

    window.draw(text);
}

void GUI::drawWinner() {
    auto table = game.getTable();
    auto winner = CardUtils::determineWinners(&game)[0];
 
    std::string winnerText =
            winner->getName()
            + " won with "
            + CardUtils::getCombinationName(
                    winner->getHand(),
                    table->getCommunityCards()
            );
    const int Winner_X = ConfigGUI::TABLE_CENTER_X;
    const int Winner_Y = ConfigGUI::COMMUNITY_CARD_Y - 3 * ConfigGUI::OFFSET;
    drawText(winnerText, Winner_X, Winner_Y, true,2);
}

// 主渲染函数
void GUI::render(Game& game, const bool gameEnded) {

    // 设置底色 RGB 为绿
    window.clear(sf::Color(
            ConfigGUI::TABLE_R, ConfigGUI::TABLE_G, ConfigGUI::TABLE_B));

    std::vector<PlayerBase*>& players = game.getPlayers();

    // 渲染卡牌
    std::vector<Card> commCards = game.getTable()->getCommunityCards();
    drawCards(commCards,
              ConfigGUI::COMMUNITY_CARD_START_X,
              ConfigGUI::COMMUNITY_CARD_Y,
              ConfigGUI::CARD_SPACING);

    const int Pot_x = ConfigGUI::POT_TEXT_X;
    const int Pot_y = ConfigGUI::POT_TEXT_Y;
    const std::string potText = "Pot: " + std::to_string(game.getTable()->getPotAmount());
    drawText(potText, Pot_x, Pot_y, true,2);

    if (!players.empty()) {
        std::vector<Card> hand = players[0]->getHand();
        drawCards(hand,
                  ConfigGUI::PLAYER_HAND_START_X,
                  ConfigGUI::PLAYER_HAND_Y,
                  ConfigGUI::CARD_SPACING);

        // 玩家名字 和 下注数
        std::string playerText =
                + "Balance: "
                + std::to_string(players[0]->getChips())
                + "\nBet: "
                + std::to_string(players[0]->getBetAmountALL());
        const int Player_X = ConfigGUI::PLAYER_HAND_START_X + ConfigGUI::CARD_WIDTH;
        const int Player_Y = ConfigGUI::PLAYER_HAND_Y - 2 * ConfigGUI::BOTTOM_MARGIN;
        drawText(playerText, Player_X, Player_Y, true);
    }

    //---------------------极其不规范的动画。。。-------------
    static int x = 0;
    x = (x + 1) % 30;
    if (game.getRoundAction()==PlayerAction::Think) {
        std::string dots;
        if (x < 10)dots = ".";
        else if (x < 20)dots = "..";
        else dots = "...";
        drawText(game.getCurrentPlayer()->getName() + std::string(" is Thinking") + dots, ConfigGUI::TABLE_CENTER_X,
            ConfigGUI::TABLE_CENTER_Y - 12 * ConfigGUI::OFFSET, true, 2);
    }

    // 输出Bot文本，当游戏结束的时候摊牌
    drawAICardsAndText(gameEnded || isCheatMode());

    if (isCheatMode()) {
        drawText("CHEAT MODE ON", 180, 20, true, 2);
    }

    if (gameEnded) {
        drawWinner();
    }

    // 只在用户的回合画
    if (game.isUserTurn()) {
        // 更新了call/check 的标签
        updateButtonLabels(game.getHighestBet(), players);
        updateBetFromKnob();
        drawButtonsWithTexts();
        drawSlider();

        // 画当前滑动条
        std::string sliderValueText = std::to_string(pendingInput.betAmount);
        const int SliderVal_X = ConfigGUI::SLIDER_X + ConfigGUI::SLIDER_WIDTH / 2;
        const int SliderVal_Y = ConfigGUI::SLIDER_Y - 30;
        drawText(sliderValueText, SliderVal_X, SliderVal_Y, true);
    }

    game.getfpsCounter().render(window);

    anMgr.draw(window);

    window.display();
    //std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

bool GUI::isWindowOpen() const {
    return window.isOpen();
}

bool GUI::isActionPending() const {
    return pendingInput.action == PlayerAction::None;
}

PlayerAction GUI::getPendingAction() const {
    return pendingInput.action;
}

int GUI::getBetAmount(){
    auto res = pendingInput.betAmount;
    pendingInput.betAmount = 0;
    return res;
}

void GUI::resetPendingInput(){
    pendingInput.betAmount = 0;
    pendingInput.action = PlayerAction::None;
    pendingInput.submitted = false;
}
