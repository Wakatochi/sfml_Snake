#include "..//header//gamehandler.h"
#include "../header/globals.h"
#include <stdlib.h>

GameHandler::GameHandler()
{
   m_nrOfPellets = 0;
   for(int i = 0; i < 10; i++)
   {
      m_pellets[i] = NULL;
   }

   m_gameWindow = NULL;

   m_gameState = GAMESTATE::GAME_INIT;
   m_input     = SnakeHandler::INPUT::NONE;
}

GameHandler::GameHandler(RenderWindow* window)
{
   Time randTime = m_currentClock.restart();
   srand((unsigned int)randTime.asMicroseconds());

   m_gameState  = GAMESTATE::GAME_INIT;
   m_input      = SnakeHandler::INPUT::NONE;

   m_gameWindow = window;

   loadResource();

   m_nrOfPellets = 3;
   for(int i = 0; i < m_nrOfPellets; i++)
   {
      m_pellets[i] = new Pellets();

      float x = static_cast<float>(rand() % Const_Window::WINDOW_WIDTH);
      float y = static_cast<float>(rand() % Const_Window::WINDOW_HEIGHT - 35.0f) + 35.0f;
      m_pellets[i]->setPos(x, y);
   }

   for(int i = m_nrOfPellets; i < 10; i++)
   {
      m_pellets[i] = NULL;
   }

   // m_scoreHandler.initText(m_font);

   m_gameState = GAMESTATE::GAME_RUN;
//   m_music.play();
}

GameHandler::~GameHandler()
{
   for(int i = 0; i < 10; i++)
   {
      if(m_pellets[i] != NULL)
      {
         delete m_pellets[i];
      }
   }
}

void
GameHandler::Update(const Event& event)
{
   Time dt = m_currentClock.restart();
   switch(m_gameState)
   //while(m_gameState == GAMESTATE::GAME_RUN)
   {
      case GAMESTATE::GAME_RUN:
         if(m_music.getStatus() == sf::Sound::Stopped)
         {
            m_music.play();
         }

         m_input = SnakeHandler::INPUT::NONE;
         HandleEvent(event);

         m_snakeHand.Update(dt.asSeconds(), (int)m_input);
         m_scorePanel.setAngle(m_snakeHand.getAngle());

         CheckCollition();

         Draw();
         break;

      case GAMESTATE::GAME_PAUSE:
         HandleEvent(event);

         Draw();
         break;

      case GAMESTATE::GAME_DYING:
         while(m_sound.getStatus() == sf::Sound::Playing)
         {
            // Do nothing
         }

         m_snakeHand.resetSnake();
         m_music.play();
         m_gameState = GAMESTATE::GAME_RUN;
         break;

      case GAMESTATE::GAME_INIT:
      case GAMESTATE::GAME_MENU:
      case GAMESTATE::GAME_QUIT:
      default:
          break;
   }
}

void
GameHandler::Draw()
{
   m_gameWindow->clear();

   // Background
   m_gameWindow->draw(m_bgSprite);
   
   // Pellets and obsticle
   for(int i = 0; i < m_nrOfPellets; i++)
   {
      m_pellets[i]->Draw(*m_gameWindow);
   }

   // Snake
   m_snakeHand.Draw(*m_gameWindow);

   // Score
   m_scorePanel.Draw(*m_gameWindow);

   m_gameWindow->display();
}

void
GameHandler::loadResource()
{
   m_bgTexture.loadFromFile("Resources\\Textures\\bg_earth.png");
   m_bgSprite.setTexture(m_bgTexture);
   m_bgSprite.setScale(SCALE_FACTOR, SCALE_FACTOR);

   m_pelletsBuffer.loadFromFile("Resources\\Sound\\notification.flac");
   m_sound.setBuffer(m_pelletsBuffer);

   m_gameOverBuffer.loadFromFile("Resources\\Sound\\game-over.flac");

   m_music.openFromFile("Resources\\Sound\\Life_Stream.flac");
   m_music.setLoop(true);
}

void
GameHandler::HandleEvent(const Event& event)
{
   switch(event.type)
   {
      case Event::KeyPressed:
         HandleKeyboardEvent(event);
         break;

      default:
         break;
   }
}

void
GameHandler::HandleKeyboardEvent(const Event& event)
{
   switch(event.key.code)
   {
      case Keyboard::Escape:
         if(m_gameState == GAMESTATE::GAME_RUN || m_gameState == GAMESTATE::GAME_DYING)
         {
            m_gameState = GAMESTATE::GAME_PAUSE;
         }
         // temporary solution to close the game when paused, since there is no menu implemented yet.
         else if(m_gameState == GAMESTATE::GAME_PAUSE)
         {
            m_gameWindow->close();
            m_gameState = GAMESTATE::GAME_QUIT;
         }
         break;

      case Keyboard::Left:
         m_input = SnakeHandler::INPUT::LEFT;
         break;

      case Keyboard::Right:
         m_input = SnakeHandler::INPUT::RIGHT;
         break;

      case Keyboard::Up:
         m_input = SnakeHandler::INPUT::UP;
         break;

      case Keyboard::Down:
         m_input = SnakeHandler::INPUT::DOWN;
         break;

      default:
         break;
   }
}

bool
GameHandler::CheckCollition()
{
   Snake head = m_snakeHand.getSnakeHead();

   for(int i = 0; i < m_nrOfPellets; i++)
   {
      if(CircleCollition(head, m_pellets[i]->getXpos(), m_pellets[i]->getYpos(), m_pellets[i]->getRadius()))
      {
         m_sound.setBuffer(m_pelletsBuffer);
         m_sound.play();

         m_scorePanel.addPoints(m_pellets[i]->getValue());

         m_snakeHand.addBody();
         m_snakeHand.addSpeed(1.0f);

         // Spawn new pellets
         float x = static_cast<float>(rand() % Const_Window::WINDOW_WIDTH);
         float y = static_cast<float>(rand() % Const_Window::WINDOW_HEIGHT - 35.0f) + 35.0f;
         m_pellets[i]->setPos(x, y);

         return true;
      }
   }

   for(int i = (int)SnakeHandler::INDEX::INDEX_COLISION; i < m_snakeHand.getLength(); i++)
   {
      if(CircleCollition(head, m_snakeHand.getSnakeBody(i).getXpos(), m_snakeHand.getSnakeBody(i).getYpos(), m_snakeHand.getSnakeBody(i).getRadius()))
      {
         m_gameState = GAMESTATE::GAME_DYING;

         m_music.stop();

         m_sound.setBuffer(m_gameOverBuffer);
         m_sound.play();

         m_scorePanel.resetScore();

         m_snakeHand.die();
      }
   }
   return false;
}

bool
GameHandler::CircleCollition(Snake head, float xPos, float yPos, float radius)
{
   float totRad = powf(head.getRadius() + radius, 2.0f);

   float deltaX = head.getXpos() - xPos;
   float deltaY = head.getYpos() - yPos;
   float absLen = powf(deltaX, 2.0f) + powf(deltaY, 2.0f);

   if(absLen < totRad)
   {
      return true;
   }

   return false;
}
