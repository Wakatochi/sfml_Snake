#include "..\header\mainhandler.h"
#include "..\header\globals.h"

MainHandler::MainHandler()
{
   m_state = MAINSTATE::MAIN_INIT;

   initWindow();

   m_mainMenu = new MainMenuHandler(m_MainWindow);
   m_game = new GameHandler(m_MainWindow);

   m_state = MAINSTATE::MAIN_MENU;
}

MainHandler::~MainHandler()
{
   delete m_mainMenu;
   delete m_game;
   
   if(m_MainWindow != NULL)
   {
      delete m_MainWindow;
      m_MainWindow = NULL;
   }
}

void
MainHandler::initWindow()
{
   m_MainWindow = new RenderWindow(VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Snake");
   m_MainWindow->setPosition(Vector2i(WINDOW_POSITION_X, WINDOW_POSITION_Y));
}

void
MainHandler::updateMenu()
{
    MainMenuHandler::MenuState state = m_mainMenu->Update(m_event);
    m_mainMenu->Draw();

    switch(state)
    {
        case MainMenuHandler::MenuState::START_STATE:
            m_state = MAINSTATE::MAIN_GAME;
            break;

        case MainMenuHandler::MenuState::HIGHSCORES_STATE:
            // Handle high scores state
            break;

        case MainMenuHandler::MenuState::SETTINGS_STATE:
            // Handle settings state
            break;

        case MainMenuHandler::MenuState::MENU_STATE:
        default:
            // Do nothing, remain in menu state
            break;
    }
}

void
MainHandler::updateGame()
{
   m_game->Update(m_event);
//   m_game->Draw();
}

int
MainHandler::Run()
{
   while(m_MainWindow->isOpen())
   {
      bool noEvent = true;
      while(m_MainWindow->pollEvent(m_event))
      {
          noEvent = false;
          switch(m_event.type)
          {
              case Event::Closed:
                  this->m_MainWindow->close();
                  break;

              default:
                  break;
          }

          switch(m_state)
          {
              case MAINSTATE::MAIN_MENU:
                  updateMenu();
                  break;

              case MAINSTATE::MAIN_GAME:
                  updateGame();
                  break;

              default:
                  break;
          }
      }

      if(noEvent)
      {
          switch(m_state)
          {
              case MAINSTATE::MAIN_MENU:
                  updateMenu();
                  break;

              case MAINSTATE::MAIN_GAME:
                  updateGame();
                  break;

              default:
                  break;
          }
      }
   }

   return 1;
}
