#include "../header/button.h"

Button::Button()
{
    m_xPos = 0.0f;
    m_yPos = 0.0f;
}

Button::Button(Texture& texture)
{
    m_sprite.setTexture(texture);

    m_xPos = 0.0f;
    m_yPos = 0.0f;
}

Button::~Button()
{
}

void
Button::setPosition(float x, float y)
{
    m_xPos = x;
    m_yPos = y;
}

void
Button::setSize(float width, float height)
{
    float widthScale = width / m_sprite.getLocalBounds().width;
    float heightScale = height / m_sprite.getLocalBounds().height;

    m_sprite.setScale(widthScale, heightScale);
}

void
Button::setScale(float scale)
{
    m_sprite.setScale(scale, scale);
}

void
Button::setTexture(Texture& texture)
{
    m_sprite.setTexture(texture);
}   

bool
Button::isMouseOver(const Vector2f& mousePos) const
{
    return m_sprite.getGlobalBounds().contains(mousePos);
}

bool
Button::isClicked(const Vector2f& mousePos, bool mousePressed) const
{
    return isMouseOver(mousePos) && mousePressed;
}

void
Button::draw(RenderWindow& window)
{
    m_sprite.setPosition(m_xPos, m_yPos);
    window.draw(m_sprite);
}