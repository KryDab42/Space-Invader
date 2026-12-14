#include "Game.h"

Game::Game()
    : WIDTH(1200.f),
      HEIGHT(800.f),
      win(false),
      lose(false),
      halt(false),
      endTextUpdated(false),
      score(0),
      font("assets/arial.ttf"),
      scoreText(font),
      winText(font),
      loseText(font),
      hpText(font),
      nextText(font),
      menuText(font),
      newgameText(font),
      exitText(font),
      pauseText(font),
      window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}),
             "Space Invader - Krystian Dabinski - s208885"),
      player(100.f, 700.f, 50.f, 50.f, 3),
      bgSprite(bgTexture) 
      
    {
    window.setFramerateLimit(60);
    if (bgTexture.loadFromFile("assets/sky.jpg")) {
        bgTexture.setSmooth(true);
        bgSprite.setTexture(bgTexture, true);
        auto texSize = bgTexture.getSize();
        if (texSize.x > 0 && texSize.y > 0) {
            bgSprite.setScale({
                WIDTH / static_cast<float>(texSize.x),
                HEIGHT / static_cast<float>(texSize.y)
            });
        }
    }
    initTexts();
    spawnEnemies(6, 4);
    }


void Game::nextLVL(){
    win = false;
    lose = false;
    spawnEnemies(7,5);
    run();
}

void Game::run() {
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        processEvents();
        update(deltaTime, halt);
        render();
    }
}

void Game::menu(){
    while (window.isOpen()) {
        halt = true;
        window.clear(sf::Color(30, 30, 40));
        window.draw(bgSprite);
        window.draw(menuText);
        window.draw(newgameText);
        window.draw(exitText);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
            halt = false; run();}
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
            window.close(); }
        window.display();
    };

}

void Game::pause(){
    while (window.isOpen()) {
        window.clear(sf::Color(30, 30, 40));
        window.draw(bgSprite);
        window.draw(pauseText);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
            run();}
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
            window.close(); }
        window.display();
    };

}

void Game::initTexts() {

    menuText.setCharacterSize(100);
    menuText.setPosition({200.f, HEIGHT / 2.f-200.f});
    menuText.setString("SPACE INVADER");

    newgameText.setCharacterSize(50);
    newgameText.setPosition({400.f, HEIGHT / 2.f});
    newgameText.setString("New Game - ENTER");

    exitText.setCharacterSize(50);
    exitText.setPosition({400.f, HEIGHT / 2.f + 100});
    exitText.setString("Exit - ESCAPE");

    pauseText.setCharacterSize(50);
    pauseText.setPosition({400.f, HEIGHT / 2.f - 100});
    pauseText.setString("            PAUSE\nPress Enter to continue\nPress Escape to exit");
 
    scoreText.setCharacterSize(40);
    scoreText.setPosition({50.f, 10.f});
    updateScoreText();

    winText.setCharacterSize(50);
    winText.setPosition({100.f, HEIGHT / 2.f-100.f});
    winText.setString("You have slain your enemies! Your score: ");

    loseText.setCharacterSize(50);
    loseText.setPosition({100.f, HEIGHT / 2.f-100.f});
    loseText.setString("Enemies have overrun you! \nTry once more. \nYour score: ");

    nextText.setCharacterSize(30);
    nextText.setPosition({400.f, HEIGHT / 2.f });
    nextText.setString("Do you want to continue?\nPress ENTER to start next level!");

    hpText.setCharacterSize(40);
    hpText.setPosition({1000.f, 10.f});
    updateHpText();
}

void Game::spawnEnemies(int cols, int rows) {
    const float sizeX = 25.f;
    const float sizeY = 25.f;

    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x) {
            float posX = x * 5.f * sizeX + 100.f;
            float posY = y * 3.f * sizeY + 50.f;
            enemies.emplace_back(posX, posY, sizeX, sizeY, 1);
        }
    }
}

void Game::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
    }

    if (!win && !lose) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            player.MoveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            player.MoveRight(WIDTH);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
            player.shoot();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Backspace)) {
            pause(); }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)){
            window.close();
        }
    }
}

void Game::update(float deltaTime, bool pause) {
    if(!pause){
    
    player.clampToBounds(WIDTH);
    player.update_missles();
    player.timer(deltaTime);

    if (!win && !lose) {
        for (auto& enemy : enemies) {
            enemy.pattern(WIDTH);
            enemy.bad_shoot(deltaTime);
            enemy.update_missles(HEIGHT);

            if (enemy.getY() > player.getY()) {
                lose = true;
            }

            enemy.check(player.good_missile);
            if (enemy.isDestroyed()) {
                score += enemy.getPoints();
                updateScoreText();
            }
        }
    }

    int prevHP = player.getHP();
    player.check(enemies);
    if (player.getHP() != prevHP) {
        updateHpText();
    }

    if (player.isDestroyed()) {
        lose = true;
    }

    std::erase_if(enemies, [](const Enemy& enemy) { return enemy.isDestroyed(); });
    std::erase_if(player.good_missile, [](const Missile& b) {
        return b.isDestroyed() || b.getY() < -50.f;
    });

    if ((!lose && enemies.empty()) || win) {
        win = true;
        finalizeEndScreenText(winText, "You have slain your enemies! Your score: ");
    } else if (lose || player.isDestroyed()) {
        lose = true;
        finalizeEndScreenText(loseText, "Enemies have overrun you! \nTry once more. \nYour score: ");
    }
    }
}

void Game::render() {
    window.clear(sf::Color(30, 30, 40));
    window.draw(bgSprite);

    player.draw_with_missles(window);
    for (auto& enemy : enemies) {
        enemy.draw_with_missles(window);
    }

    window.draw(hpText);
    window.draw(scoreText);

    if (win) {
        window.draw(winText);
        window.draw(nextText);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)){
            nextLVL();
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)){
            window.close();
        }
    } else if (lose) {
        window.draw(loseText);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)){
            menu();
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)){
            window.close();
        }
    }

    window.display();
}

void Game::updateScoreText() {
    scoreText.setString("SCORE: " + std::to_string(score));
}

void Game::updateHpText() {
    hpText.setString("HP: " + std::to_string(player.getHP()));
}

void Game::finalizeEndScreenText(sf::Text& targetText, const std::string& baseMessage) {
    if (!endTextUpdated) {
        targetText.setString(baseMessage + std::to_string(score));
        endTextUpdated = true;
    }
}