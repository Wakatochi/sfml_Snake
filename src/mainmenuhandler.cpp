#include "..\header\mainmenuhandler.h"
#include "..\header\globals.h"

MainMenuHandler::MainMenuHandler()
{
    m_gameWindow = NULL;
}

MainMenuHandler::MainMenuHandler(RenderWindow* window)
{
    m_gameWindow = window;

    loadResource();
}

MainMenuHandler::~MainMenuHandler()
{

}

void MainMenuHandler::Update()
{
    m_gameWindow->setMouseCursorVisible(true);
}

void MainMenuHandler::Draw()
{
    m_gameWindow->clear();

    // Background
    m_gameWindow->draw(m_bgSprite);

    m_gameWindow->display();
}

void MainMenuHandler::loadResource()
{
    m_bgTexture.loadFromFile("Resources\\Textures\\MainTitle.png");
    m_bgSprite.setTexture(m_bgTexture, true);
    m_bgSprite.setScale(SCALE_FACTOR, SCALE_FACTOR);
}

void MainMenuHandler::handleEvent()
{

}

void MainMenuHandler::handleKeyboardEvent(const Event& event)
{

}
