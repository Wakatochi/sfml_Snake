#include "..\header\mainmenuhandler.h"
#include "..\header\globals.h"

MainMenuHandler::MainMenuHandler()
{
    m_gameWindow = NULL;
    m_buttonPressed = false;
    m_buttonReleased = false;

    for(int i = 0; i < BUTTONS; i++)
    {
        m_buttons[i] = NULL;
    }
}

MainMenuHandler::MainMenuHandler(RenderWindow* window)
{
    m_gameWindow = window;
    m_buttonPressed = false;

    loadResource();

    m_buttons[ButtonType::START] = new Button(m_buttonTextures[ButtonType::START][ButtonState::NORMAL]);
    m_buttons[ButtonType::START]->setScale(0.5f);
    m_buttons[ButtonType::START]->setPosition(100.0f, 300.0f);

    m_buttons[ButtonType::HIGHSCORES] = new Button(m_buttonTextures[ButtonType::HIGHSCORES][ButtonState::NORMAL]);
    m_buttons[ButtonType::HIGHSCORES]->setScale(0.5f);
    m_buttons[ButtonType::HIGHSCORES]->setPosition(100.0f, 400.0f);

    m_buttons[ButtonType::SETTINGS] = new Button(m_buttonTextures[ButtonType::SETTINGS][ButtonState::NORMAL]);
    m_buttons[ButtonType::SETTINGS]->setScale(0.5f);
    m_buttons[ButtonType::SETTINGS]->setPosition(100.0f, 500.0f);

    m_buttons[ButtonType::EXIT] = new Button(m_buttonTextures[ButtonType::EXIT][ButtonState::NORMAL]);
    m_buttons[ButtonType::EXIT]->setScale(0.5f);
    m_buttons[ButtonType::EXIT]->setPosition(100.0f, 600.0f);
}

MainMenuHandler::~MainMenuHandler()
{
    for(int i = 0; i < BUTTONS; i++)
    {
        delete m_buttons[i];
    }
}

MainMenuHandler::MenuState
MainMenuHandler::Update(const Event& event)
{
    m_gameWindow->setMouseCursorVisible(true);
    m_buttonReleased = false;

    int buttunPressed = -1;
    handleEvent(event);

    for(int i = 0; i < BUTTONS; i++)
    {
        if(m_buttons[i]->isMouseOver(m_gameWindow->mapPixelToCoords(Mouse::getPosition(*m_gameWindow))))
        {
            m_buttons[i]->setTexture(m_buttonTextures[i][ButtonState::HOVER]);
            //if(Mouse::isButtonPressed(Mouse::Left))
            if(m_buttonReleased)
            {
                // Handle button press event
                // Create fallback functions
                buttunPressed = i;
            }
        }
        else
        {
            m_buttons[i]->setTexture(m_buttonTextures[i][ButtonState::NORMAL]);
        }
    }

    switch(buttunPressed)
    {
        case ButtonType::START:
            return MenuState::START_STATE;

        case ButtonType::HIGHSCORES:
            return MenuState::HIGHSCORES_STATE;

        case ButtonType::SETTINGS:
            return MenuState::SETTINGS_STATE;

        case ButtonType::EXIT:
            m_gameWindow->close();

        default:
            return MenuState::MENU_STATE;
            break;
    }
}

void MainMenuHandler::Draw()
{
    m_gameWindow->clear();

    // Background
    m_gameWindow->draw(m_bgSprite);

    for(int i = 0; i < BUTTONS; i++)
    {
        m_buttons[i]->draw(*m_gameWindow);
    }

    m_gameWindow->display();
}

void MainMenuHandler::loadResource()
{
    m_bgTexture.loadFromFile("Resources\\Textures\\MainTitle.png");
    m_bgSprite.setTexture(m_bgTexture, true);
    m_bgSprite.setScale(SCALE_FACTOR, SCALE_FACTOR);

    m_buttonTextures[ButtonType::START][ButtonState::NORMAL].loadFromFile("Resources\\Textures\\buttons\\playButton.png");
    m_buttonTextures[ButtonType::START][ButtonState::HOVER].loadFromFile("Resources\\Textures\\buttons\\playButtonHover.png");
    
    m_buttonTextures[ButtonType::HIGHSCORES][ButtonState::NORMAL].loadFromFile("Resources\\Textures\\buttons\\leaderboardButton.png");
    m_buttonTextures[ButtonType::HIGHSCORES][ButtonState::HOVER].loadFromFile("Resources\\Textures\\buttons\\leaderboardButtonHover.png");
    
    m_buttonTextures[ButtonType::SETTINGS][ButtonState::NORMAL].loadFromFile("Resources\\Textures\\buttons\\settingsButton.png");
    m_buttonTextures[ButtonType::SETTINGS][ButtonState::HOVER].loadFromFile("Resources\\Textures\\buttons\\settingsButtonHover.png");
    
    m_buttonTextures[ButtonType::EXIT][ButtonState::NORMAL].loadFromFile("Resources\\Textures\\buttons\\quitButton.png");
    m_buttonTextures[ButtonType::EXIT][ButtonState::HOVER].loadFromFile("Resources\\Textures\\buttons\\quitButtonHover.png");
}

void
MainMenuHandler::handleEvent(const Event& event)
{
   switch(event.type)
   {
      case Event::KeyPressed:
         handleKeyboardEvent(event);
         break;

      case Event::MouseButtonReleased:
         handleMouseEvent(event);
         break;

      default:
         break;
   }
}

void
MainMenuHandler::handleMouseEvent(const Event& event)
{
    switch(event.mouseButton.button)
    {
        case Mouse::Left:
           m_buttonReleased = true;
           break;

        default:
            break;
    }
}

void
MainMenuHandler::handleKeyboardEvent(const Event& event)
{
    switch(event.key.code)
    {
        case Keyboard::Escape:
            m_gameWindow->close();
            break;

        default:
            break;
    }
}