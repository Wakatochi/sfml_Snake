#pragma once
#ifndef BUTTON_H
#define BUTTON_H

class Button
{
    public:
        Button();
        ~Button();

        void setPosition(float x, float y);
        void setSize(float width, float height);

        bool isMouseOver(const sf::Vector2f& mousePos) const;
        bool isClicked(const sf::Vector2f& mousePos, bool mousePressed) const;

        void draw(sf::RenderWindow& window) const;

    private:
        sf::RectangleShape m_shape;
        sf::Text m_text;
};

#endif