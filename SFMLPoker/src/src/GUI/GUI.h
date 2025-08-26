#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <vector>
#include "../Core/Card.h"
#include "../Core/PlayerBase.h"
#include "../Core/Table.h"
#include "../Core/Game.h"
#include "../Utils/ConfigGUI.h"
#include "../../src/src/Animation/GUIAnimation.h"

using PlayerAction = PlayerBase::PlayerAction;

class Button;
class GUI {
public:
    GUI(Game& game);
    ~GUI();

    // 渲染GUI
    void render(Game& game, const bool gameEnded = false);
    sf::RenderWindow& getWindow() { return window; }
    sf::Font& getFont() { return font; }
    bool isWindowOpen() const;
    AnimationMgr& getAnMgr() { return anMgr; }
    bool isCheatMode()const { return cheatModeEnabled; }

    void drawText(const std::string& content, const int& Pos_X, const int& Pos_Y, bool centre = false, int multiple = 1);
    // 用户输入
    void processEvents();
    bool isActionPending() const;
    PlayerAction getPendingAction() const;
    int getBetAmount();
    void resetPendingInput();                           // 在新一轮 / 提交的时候清空

private:
    
    void drawCards(const std::vector<Card>& cards, float x, float y, float spacing);
    void drawAICardsAndText(const bool gameEnded);
    void updateButtonLabels(int currentBet, const std::vector<PlayerBase*>& players);
    void drawButtonsWithTexts();
    void setButtonNormal(sf::RectangleShape& button);     //平常状态
    void setButtonHover(sf::RectangleShape& button);      //悬浮高亮
    void setButtonClicked(sf::RectangleShape& button);    //点击效果

    void drawSlider();
    //void drawText(const std::string& content, const int& Pos_X, const int& Pos_Y, bool centre = false, int multiple = 1);
    void drawWinner();

    void handleCloseEvent();
    void handleMousePressed(const sf::Event::MouseButtonEvent& mb);
    void handleMouseReleased(const sf::Event::MouseButtonEvent& mb);
    void handleMouseMoved(const sf::Event::MouseMoveEvent& mm);

    // 设置函数
    bool loadAssets();
    bool loadAllCards(std::map<std::string, sf::Texture>& cardTextures, const std::string& folder);
    inline static const std::vector<std::string> suits = { "Clubs", "Hearts", "Spades", "Diamonds" };
    inline static const std::vector<std::string> ranks = { "2", "3", "4", "5", "6", "7", "8",
                                                    "9", "10", "J", "Q", "K", "A" };
    void setupButtons();
    void setupButtonWithText(sf::Vector2f buttonSize, sf::Color buttonColor, sf::Color outlineColor
        , sf::RectangleShape& button, sf::Text& buttonText, const std::string& text,
        const int _BUTTON_X, const int _BUTTON_Y);
    void setUpSlider(sf::Color& outlineColor);


private:

    // 作弊按下x
    bool cheatModeEnabled = false;

    // 记录按下的按钮,用于“精确”松开触发 和 高亮
    enum class ButtonType { None, Fold, Call, Check,Raise };
    ButtonType pressedButton = ButtonType::None;

    Game& game;
    AnimationMgr anMgr{};

    // SFML 窗口和图
    sf::RenderWindow window;
    sf::Texture cardBackTexture;
    sf::Sprite tableSprite;
    sf::Font font;
    sf::Text infoText;

    // 按钮
    sf::RectangleShape foldButton;
    sf::RectangleShape checkButton;
    sf::RectangleShape callButton;
    sf::RectangleShape raiseButton;

    sf::Text foldButtonText;
    sf::Text checkButtonText;
    sf::Text callButtonText;
    sf::Text raiseButtonText;

    // 滑动条和滑块
    sf::RectangleShape sliderTrack;
    sf::CircleShape sliderKnob;
    sf::Text betAmountText;         // 显示当前下注数额的文本
    bool isDraggingKnob = false;    // 当前滑块是否正被鼠标拖动中
    int sliderMin;                  // 当前滑动条允许的 最小下注额
    int sliderMax;                  // 当前滑动条允许的 最大下注额
    void updateBetFromKnob();       // 根据滑块 Knob 的位置更新下注金额


    // key = "2C", "10S", "AH"
    std::map<std::string, sf::Texture> cardTextures;

    // 资源路径
    std::string assetsFolder;
    std::string cardsFolder;
    std::string fontsFolder;

public:
    // 这是gui的部分，用户的交互行为,封装成结构体为了以后的扩展考虑
    struct PendingInput {
        int betAmount = 0;
        PlayerAction action = PlayerAction::None;
        bool submitted = false;
    }pendingInput;
};

