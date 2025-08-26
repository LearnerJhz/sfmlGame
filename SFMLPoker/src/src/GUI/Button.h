#include <SFML/Graphics.hpp>
#include <functional>
#include <string>
#include <utility>

// 这里没有那么优雅，如果要用统一的button的话不应该有text？用继承的话后续处理就要用虚函数接口了，目前这样还行
class Button {
private:
    sf::RectangleShape shape;
    sf::Text text;
    sf::Font& font; // 共享字体引用

    std::function<void()> onClickCallback;

    bool isHovered = false;
    bool isPressed = false;
    bool wasPressedLastFrame = false; // 用于检测鼠标松开瞬间

public:
    // 构造函数：只包含基本尺寸、位置、文本和字体
    Button(sf::Vector2f size, sf::Vector2f position, const std::string& buttonText,
        sf::Font& buttonFont, sf::Color textColor = sf::Color::Black, unsigned int characterSize = 20)
        : font(buttonFont)
    {
        shape.setSize(size);
        shape.setPosition(position);
        // 不在这里设置初始颜色，由外部或 draw 方法决定

        text.setFont(font);
        text.setString(buttonText);
        text.setCharacterSize(characterSize);
        text.setFillColor(textColor);

        // 文本居中
        sf::FloatRect textBounds = text.getLocalBounds();
        text.setOrigin(textBounds.left + textBounds.width / 2.0f,
            textBounds.top + textBounds.height / 2.0f);
        text.setPosition(position.x + size.x / 2.0f,
            position.y + size.y / 2.0f);
    }

    // 更新按钮状态：鼠标位置和鼠标是否按下
    void update(const sf::Vector2f& mousePos, bool mousePressed) {
        isHovered = shape.getGlobalBounds().contains(mousePos);

        if (isHovered) {
            if (mousePressed) {
                isPressed = true;
            }
            else {
                if (isPressed && wasPressedLastFrame) {
                    if (onClickCallback) {
                        onClickCallback();
                    }
                }
                isPressed = false;
            }
        }
        else {
            isPressed = false;
        }

        wasPressedLastFrame = mousePressed;
    }

    // 绘制按钮：在这里根据状态设置颜色
    void draw(sf::RenderWindow& window) { // 注意：这里移除了 const，因为要修改 shape 的颜色
        if (isPressed) {
            shape.setFillColor(sf::Color(200, 200, 200)); // 按下时的颜色
        }
        else if (isHovered) {
            shape.setFillColor(sf::Color(150, 150, 150)); // 悬停时的颜色
        }
        else {
            shape.setFillColor(sf::Color(100, 100, 100)); // 默认/空闲时的颜色
        }

        window.draw(shape);
        window.draw(text);
    }

    // 设置点击回调函数
    void setOnClick(std::function<void()> callback) {
        onClickCallback = std::move(callback);
    }

    // 可以添加设置按钮颜色的公共方法，如果你想在外部动态改变颜色
    void setIdleColor(sf::Color color) {
        // 如果想在外部控制，可以把 idleColor 等设置为成员变量
        // 但如果颜色只在 draw 中根据状态临时设置，则不需要额外存储
    }
};