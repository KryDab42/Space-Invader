#pragma once
#include "Object.h"
#include "Missiles.h"
#include "Enemy.h"
#include "Player.h"


class Player;
class Enemy;


//Main class creating all aspects of gameplay
//method Run operates a game, most of the method names are self-explenatory
class Game {
    public:
        Game();
        void run();

    private:
        void initTexts();
        void spawnEnemies(int cols, int rows);
        void processEvents();
        void update(float deltaTime);
        void render();
        void nextLVL();

        void updateScoreText();
        void updateHpText();
        void finalizeEndScreenText(sf::Text& targetText, const std::string& baseMessage);

    private:
        const float WIDTH;
        const float HEIGHT;

        bool win;
        bool lose;
        bool endTextUpdated;
        int score;

        sf::Clock clock;
        sf::Font font;
        sf::Text scoreText;
        sf::Text winText;
        sf::Text loseText;
        sf::Text hpText;
        sf::Text nextText;
        sf::RenderWindow window;
        sf::Texture bgTexture;
        sf::Sprite bgSprite;

        Player player;
        std::vector<Enemy> enemies;
};