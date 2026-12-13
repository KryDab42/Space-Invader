#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>

class Object : public sf::RectangleShape 
{
    protected:
        float x, y;
        float width, height;
        int HP;
        bool destroyed;
        float speed;
        float fire_rate;
        float shot_time;
        float points;

    public:
        Object(float x, float y, float width, float height, int L);

        void hit(){
            if(destroyed){}
            else{
                HP = HP - 1;
                if(HP <= 0){
                    destroyed = true;
                }
            }
        }
        void draw(sf::RenderTarget &target) const
        { if(!destroyed){
            target.draw(*this);
        }}
         void MoveLeft(){
            if(x > 0){
            x = x - speed;
            setPosition({x, y});}else{x = 0;};
        };
        void MoveRight(float w){
            if(x < w){
            x = x + speed;
            setPosition({x, y});}else{x = w;}
        };
        void clampToBounds(float screen_width){
            if (x - width/2 <= 0){
                x = width/2;
                setPosition({x, y});
            };
             if (x + width/2 >= screen_width){
                x = screen_width-width/2;
                setPosition({x, y});
            };
        }
        bool isDestroyed() const {return destroyed;};
        float getPoints(){return points;};
        float getY() const {return y;};
        float getX(){return x;};
        int getHP(){return HP;};
};

Object::Object(float in_x, float in_y, float in_width, float in_height, int in_L){
    destroyed = false;
    x = in_x;
    y = in_y;
    width = in_width;
    height = in_height;

    HP = in_L;
    speed = 5.0f;
    fire_rate = 0.5f;
    shot_time = 0.f;
    points = 10.0f;


    this->setSize({in_width, in_height});
    this->setPosition({in_x, in_y});
    this->setOutlineThickness(2.f);
    this->setOrigin({in_width/2, in_height/2});
};

class Missile : public Object{
    public:
    Missile(float in_x, float in_y, float in_width, float in_height, int L) : Object(in_x, in_y, in_width, in_height, L){speed = 10.f;};

    void moveY(bool a){
        if(a){
        y = y - speed;
        setPosition({x, y});
        }else{
        y = y + speed;
        setPosition({x,y});}
    }
};

class Enemy : public Object {
private:
    int dir = 1;
    

public:
    Enemy(float in_x, float in_y, float in_width, float in_height, int L)
        : Object(in_x, in_y, in_width, in_height, L) {speed = 3.0f;}

    std::vector<Missile> bad_missiles;
    // Source - https://stackoverflow.com/a/686373
    float r = 4.0 + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/(9.5-1.0)));

    void pattern(float screen_width){
        if (destroyed) {return;}

        float half_w = width / 2.f;
        x += dir * speed;

        if (x + half_w >= screen_width) {
            x = screen_width - half_w;
            dir = -1;
            y += 50.f;
        } else if (x - half_w <= 0.f) {
            x = half_w;
            dir = 1;
            y += 50.f;
        }
        setPosition({x, y});
    };

    void check(std::vector<Missile> &m){
        if(destroyed){return;};
        for(Missile& Missile : m){ 
            if(x + width/2 > Missile.getX()  && x - width/2 < Missile.getX() && Missile.getY() > y - height/2 && Missile.getY() < y + height/2){
                Missile.hit();
                this->hit();
                break;
            }
        }
    }
    
    bool bad_shoot( float t){
        if(destroyed){return false;}
        shot_time += t;
        if(shot_time >= r){
            shot_time = 0.0;
            bad_missiles.emplace_back(x, y + height / 2.f, 8.f, 20.f, 1);
            return true;
        }
        return false;
    }
    void update_missles(float h) {
            for (auto& missile : bad_missiles) {
                missile.moveY(false);
            std::erase_if(bad_missiles, [h](const Missile& m) {
                return m.isDestroyed() || m.getY() > h + 50.f;});   
        }
    }
    void draw_with_missles(sf::RenderTarget &target) const{
        Object::draw(target);
        for (const auto& missile : bad_missiles){
            missile.draw(target);
        }
    }
    
};



class Player : public Object
{
    public:
        Player(float in_x, float in_y, float in_width, float in_height, int L) : Object(in_x, in_y, in_width, in_height, L){speed = 10.0f;};
        
        std::vector<Missile> good_missile;
    
        void timer(float T){
            shot_time += T;
        }
        void shoot(){
            if(fire_rate < shot_time){
                good_missile.emplace_back(x,y,10.f,25.f,1);
                shot_time = 0.f;}
        }
        void draw_with_missles(sf::RenderTarget &target) const{
            Object::draw(target);
            for (const auto& missile : good_missile){
                missile.draw(target);
            }
        }
        void update_missles() {
            for (auto& missile : good_missile) {
                missile.moveY(true);
        }}

        void check(std::vector<Enemy>& enemies){
            if(destroyed) { return; }

            for (Enemy& enemy : enemies) {
                for (Missile& missile : enemy.bad_missiles) {
                    if (missile.isDestroyed()) { continue; }

                    if (x + width / 2.f > missile.getX() && x - width / 2.f < missile.getX() &&
                        missile.getY() > y - height / 2.f && missile.getY() < y + height / 2.f)
                    {
                        missile.hit();
                        this->hit();
                        if(destroyed) {return;}
                    }
                }
            }
        }
};










int main(){
    const float WIDTH = 1200.f;
    const float HEIGHT = 800.f; 
    bool WIN = false;
    bool LOSE = false;

    sf::Clock clock;

    int point = 0;
    sf::Font font("arial.ttf");
    sf::Text text1(font);

    std::string t1 = "SCORE: ";
    t1 += std::to_string(point);
    text1.setString(t1);
    text1.setCharacterSize(40);
    text1.setPosition({50,10});

    sf::Text textWIN(font);
    std::string t2 = "You has slain your enemies! Your score: ";
    textWIN.setString(t2);
    textWIN.setCharacterSize(50);
    textWIN.setPosition({100,HEIGHT/2});

    sf::Text textLOSE(font);
    std::string t3 = "Enemies has overrun you! \nTry once more. \nYour score:";
    textLOSE.setString(t3);
    textLOSE.setCharacterSize(50);
    textLOSE.setPosition({100,HEIGHT/2});

    sf::Text textHP(font);
    std::string t4 = "HP: ";
    textHP.setString(t4);
    textHP.setCharacterSize(50);
    textHP.setPosition({1000,10});


    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Space Invader - Krystian Dabinski - s208885");
    window.setFramerateLimit(60);

    Player gracz(100, 700, 50, 50, 3);


    std::vector<Enemy> starter;
    const int K = 5; // x
    const int R = 4; // y
    const float SizeY = 25.f;
    const float SizeX = 25.f;
    

    for(int y = 0;  y < R; y++){
        for(int x = 0;  x < K; x++){
            float posX = x * 5 * SizeX + 100.f;
            float posY = y * 3 * SizeY + 50.f;
            starter.emplace_back(posX, posY, SizeX, SizeY, 1);
        }
    }


    while (window.isOpen()) {

        float deltaTime = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) { window.close(); } }
        if(!WIN && !LOSE){
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
                { gracz.MoveLeft(); } 
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) 
                { gracz.MoveRight(WIDTH); } 
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
                { gracz.shoot();  }} 

        gracz.clampToBounds(WIDTH);
        gracz.update_missles();
        gracz.timer(deltaTime);
        
        for(auto& enemy : starter){
            enemy.pattern(WIDTH);
            enemy.bad_shoot(deltaTime);
            enemy.update_missles(HEIGHT);
            if(enemy.getY() > gracz.getY()){
                LOSE = true;
            }
            enemy.check(gracz.good_missile);
            if(enemy.isDestroyed() == true){
                point += enemy.getPoints();
                std::string t1 = "SCORE: ";
                t1 += std::to_string(point);
                text1.setString(t1);
        }}


        int prevHP = gracz.getHP();
        gracz.check(starter); 
        if(gracz.getHP() != prevHP){
            std::string t4 = "HP: ";
            t4 += std::to_string(gracz.getHP());
            textHP.setString(t4);
        }
        if (gracz.isDestroyed()) { LOSE = true; } 

        std::erase_if(starter, [](const Enemy& enemy){ return enemy.isDestroyed(); });
        std::erase_if(gracz.good_missile, [](const Missile& b){ return b.isDestroyed(); }); 
        std::erase_if(gracz.good_missile, [](const Missile& b) { return b.getY() < -50.f; });
           

        window.clear(sf::Color(30, 30, 40));
        gracz.draw_with_missles(window);
        for(auto& enemy : starter){enemy.draw_with_missles(window);}

        window.draw(textHP);
        window.draw(text1);
        

        bool flag = false;
        if ((!LOSE && starter.empty()) || WIN) {
                WIN = true;
                if(!flag){
                    t2 += std::to_string(point);
                    textWIN.setString(t2);
                    flag = true;
                }
                window.draw(textWIN);
            } else if (LOSE || gracz.isDestroyed()) {
                LOSE = true;
                WIN = true;
                if(!flag){
                    t3 += std::to_string(point);
                    textLOSE.setString(t3);
                    flag = true;
                }
                window.draw(textLOSE);
            }

        window.display();
    }
    return 0; 
};