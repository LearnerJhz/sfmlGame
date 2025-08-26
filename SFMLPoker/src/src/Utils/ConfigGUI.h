#pragma once
#include <string>

class ConfigGUI {
public:

    static constexpr int FPS = 60;                       // 目标帧 60 FPS
    static constexpr float PERFPSTIME = 1.0f / FPS;      // 目标帧时间

    // 窗口宽高
    static constexpr int WINDOW_WIDTH  = 1600;
    static constexpr int WINDOW_HEIGHT = 1200;

    static constexpr int TABLE_CENTER_X = WINDOW_WIDTH / 2;
    static constexpr int TABLE_CENTER_Y = WINDOW_HEIGHT / 2;
    static constexpr int CIRCLE_RADIUS = WINDOW_HEIGHT / 2;
    static constexpr float M_PI = 3.14f;

    //static constexpr int WINDOW_WIDTH = 1600;
    //static constexpr int WINDOW_HEIGHT = 1200;

    // 牌宽高
    static constexpr int CARD_WIDTH  = 88;
    static constexpr int CARD_HEIGHT = 124;

    // Table RGB 绿色
    static constexpr int TABLE_R = 0;
    static constexpr int TABLE_G = 75;
    static constexpr int TABLE_B = 0;

    // 界面排版的 边距 卡片之间的 间距
    static constexpr int LEFT_MARGIN = 10;
    static constexpr int TOP_MARGIN  = 10;
    static constexpr int BOTTOM_MARGIN = 20;
    static constexpr int RIGHT_MARGIN = LEFT_MARGIN;
    static constexpr int CARD_SPACING = 100;
    static constexpr int CARD_SPACE_WIDTH = CARD_SPACING - CARD_WIDTH;

    // 公共牌布局
    static constexpr int COMMUNITY_CARDS_WIDTH  = 5 * CARD_WIDTH + 4 * (CARD_SPACING - CARD_WIDTH);
    static constexpr int COMMUNITY_CARD_START_X  = (WINDOW_WIDTH - COMMUNITY_CARDS_WIDTH) / 2;
    static constexpr int COMMUNITY_CARD_Y = TABLE_CENTER_Y;

    // 玩家手牌位置
    static constexpr int PLAYER_HAND_START_X = (WINDOW_WIDTH - CARD_WIDTH * 2) / 2;
    static constexpr int PLAYER_HAND_Y = WINDOW_HEIGHT - BOTTOM_MARGIN - CARD_HEIGHT;

    // pot池 文本位置
    static constexpr int POT_TEXT_X = WINDOW_WIDTH / 2;
    static constexpr int POT_TEXT_Y = COMMUNITY_CARD_Y + CARD_HEIGHT + 2 * TOP_MARGIN;

    // 机器人信息显示区域
    static constexpr int BOTS_TEXT_X = LEFT_MARGIN;
    static constexpr int BOTS_TEXT_Y = TOP_MARGIN + 2 * CARD_HEIGHT + TOP_MARGIN;
    static constexpr int OFFSET = 10;

    // 按钮设置
    static constexpr int BUTTON_WIDTH  = 60;
    static constexpr int BUTTON_HEIGHT = 30;
    static constexpr int BUTTON_SPACING = 10;

    // 三个按钮位置
    static constexpr int BUTTON_FOLD_X  = LEFT_MARGIN;
    static constexpr int BUTTON_CHECK_X  = BUTTON_FOLD_X + BUTTON_WIDTH + BUTTON_SPACING;
    static constexpr int BUTTON_CALL_X   = BUTTON_CHECK_X + BUTTON_WIDTH + BUTTON_SPACING;
    static constexpr int BUTTON_RAISE_X   = BUTTON_CALL_X + BUTTON_WIDTH + BUTTON_SPACING;
    static constexpr int BUTTON_Y       = WINDOW_HEIGHT - BOTTOM_MARGIN - BUTTON_HEIGHT;

    // 文本大小
    static constexpr int TEXT_SIZE = 20;

    // Slider 滑动条设置
    static constexpr int SLIDER_WIDTH  = PLAYER_HAND_START_X - CARD_WIDTH - BUTTON_RAISE_X - 2 * BUTTON_SPACING;
    static constexpr int SLIDER_HEIGHT = 5;

    // Slider 滑动位置
    static constexpr int SLIDER_X = BUTTON_RAISE_X + BUTTON_WIDTH + BUTTON_SPACING * 2;
    static constexpr int SLIDER_Y = BUTTON_Y + BUTTON_HEIGHT / 2 - SLIDER_HEIGHT / 2;

    // 滑动条的 knob 圆形按钮  半径为 1.5 * H
    static constexpr int KNOB_RADIUS = SLIDER_HEIGHT * 1.5;

    static constexpr int OUTLINE_THICKNESS = 2;

    // Assets 资源路径
    inline static const std::string ASSETS_FOLDER = "../assets";
    inline static const std::string CARDS_FOLDER  = ASSETS_FOLDER + "/cards";
    inline static const std::string FONTS_FOLDER  = ASSETS_FOLDER + "/fonts";
};

