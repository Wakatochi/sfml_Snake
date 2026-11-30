#include "../header/scorehandler.h"
#include "../header/globals.h"

ScoreHandler::ScoreHandler()
{
   m_score = 0;
   m_multiplier = 1;

   m_xPos = 25.0f;
   m_yPos = 15.0f;
}

ScoreHandler::ScoreHandler(Font& font)
{
   m_score = 0;
   m_multiplier = 1;

   m_xPos = 100.0f;
   m_yPos = 25.0f;

   m_scoreText.setFont(font);
   m_scoreText.setCharacterSize(24);
   m_scoreText.setFillColor(Color::Green);
   m_scoreText.setPosition(m_xPos, m_yPos);

   m_scoreDisplay = RectangleShape(Vector2f(200.0f, 15.0f));
   m_scoreDisplay.setFillColor(Color::Black);
   m_scoreDisplay.setPosition(m_xPos - 5.0f, m_yPos - 3.0f);

   // DEBUG INFO
   m_angle.setString(toStringf(0.0f));
   m_angle.setFont(font);
   m_angle.setCharacterSize(24);
   m_angle.setFillColor(Color::Cyan);
   m_angle.setPosition(m_xPos + 200.0f, m_yPos);
}

ScoreHandler::~ScoreHandler()
{

}

void
ScoreHandler::initText(Font& font)
{
   m_scoreText.setFont(font);
   m_scoreText.setCharacterSize(12);
   m_scoreText.setFillColor(Color::Green);
   m_scoreText.setPosition(m_xPos, m_yPos);

   m_scoreDisplay = RectangleShape(Vector2f(200.0f, 18.0f));
   m_scoreDisplay.setFillColor(Color::Black);
   m_scoreDisplay.setPosition(m_xPos - 5.0f, m_yPos - 3.0f);

   // DEBUG INFO
   m_angle.setString(toStringf(0.0f));
   m_angle.setFont(font);
   m_angle.setCharacterSize(12);
   m_angle.setFillColor(Color::Magenta);
   m_angle.setPosition(Const_Window::WINDOW_WIDTH - 100.0f, m_yPos);

   m_angleDisplay = RectangleShape(Vector2f(100.0f, 18.0f));
   m_angleDisplay.setFillColor(Color::Black);
   m_angleDisplay.setPosition(Const_Window::WINDOW_WIDTH - 105.0f, m_yPos - 3.0f);
}

void
ScoreHandler::addScore(int points)
{
   m_score = m_score + (points * m_multiplier);
}

void
ScoreHandler::resetScore()
{
   m_score = 0;
}

int
ScoreHandler::totalScore()
{
   return m_score;
}

void
ScoreHandler::Draw(RenderWindow& window)
{
   m_scoreText.setString("Score: " + toString(m_score));
   
   window.draw(m_scoreDisplay);
   window.draw(m_angleDisplay);

   window.draw(m_scoreText);
   window.draw(m_angle);
}

String
ScoreHandler::toString(int val)
{
   ostringstream os;
   os << val;
   return os.str();
}

String
ScoreHandler::toStringf(float val)
{
   ostringstream os;
   os << val;
   return os.str();
}

void
ScoreHandler::setAngle(float angle)
{
   m_angle.setString(toStringf(angle));
}