#pragma once
#ifndef BUTTON_H
#define BUTTON_H

#include <SFML/Graphics.hpp>
using namespace sf;

class Button
{
    public:
        Button();
        Button(Texture& texture);
        ~Button();

        void setPosition(float x, float y);
        void setSize(float width, float height);
        void setScale(float scale);
        void setTexture(Texture& texture);

        bool isMouseOver(const Vector2f& mousePos) const;
        bool isClicked(const Vector2f& mousePos, bool mousePressed) const;

        void draw(RenderWindow& window);

    private:
        Sprite m_sprite;
        float m_xPos;
        float m_yPos;
};

#endif