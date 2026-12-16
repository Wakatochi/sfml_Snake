#pragma once
#ifndef MAINMENUHANDLER_H
#define MAINMENUHANDLER_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

using namespace sf;

class MainMenuHandler
{
    public:
        MainMenuHandler();
        MainMenuHandler(RenderWindow* window);
        ~MainMenuHandler();
        void Update();
        void Draw();

    private:
        RenderWindow* m_gameWindow;
        Texture m_bgTexture;
        Sprite m_bgSprite;

        void loadResource();
        void handleEvent();
        void handleKeyboardEvent(const Event& event);
};

#endif
