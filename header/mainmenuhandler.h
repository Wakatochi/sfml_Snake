#pragma once
#ifndef MAINMENUHANDLER_H
#define MAINMENUHANDLER_H

#include "button.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

using namespace sf;

class MainMenuHandler
{
    public:
        enum class MenuState
        {
            START_STATE,
            HIGHSCORES_STATE,
            SETTINGS_STATE,
            MENU_STATE
        };

        MainMenuHandler();
        MainMenuHandler(RenderWindow* window);
        ~MainMenuHandler();
        MenuState Update(const Event& event);
        void Draw();

    private:
        enum ButtonType
        {
            START,
            HIGHSCORES,
            SETTINGS,
            EXIT
        };
        
        enum ButtonState
        {
            NORMAL,
            HOVER
        };

        constexpr static int BUTTONS = 4;
        constexpr static int STATES = 2;

        bool m_buttonPressed;
        bool m_buttonReleased;

        RenderWindow* m_gameWindow;
        Texture m_bgTexture;
        Texture m_buttonTextures[BUTTONS][STATES];

        Sprite m_bgSprite;

        Button* m_buttons[BUTTONS];

        void loadResource();
        void handleEvent(const Event& event);
        void handleKeyboardEvent(const Event& event);
        void handleMouseEvent(const Event& event);
};

#endif
