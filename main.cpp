#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include <vector>
#include <algorithm>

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
        float getY(){return y;};
        float getX(){return x;};
};

Object::Object(float in_x, float in_y, float in_width, float in_height, int in_L){
    destroyed = false;
    x = in_x;
    y = in_y;
    width = in_width;
    height = in_height;

    HP = in_L;
    speed = 5.0f*in_L;
    fire_rate = in_L/2.0f;
    shot_time = 0.f;
    points = 10.0f*in_L;


    this->setSize({in_width, in_height});
    this->setPosition({in_x, in_y});
    this->setOutlineThickness(2.f);
    this->setOrigin({in_width/2, in_height/2});
};

class Missile : public Object{
    public:
    Missile(float in_x, float in_y, float in_width, float in_height, int L) : Object(in_x, in_y, in_width, in_height, L){};

    void moveY(bool a){
        if(a){
        y = y - speed;
        setPosition({x, y});
        }else{
        y = y + speed;
        setPosition({x,y});}
    }
};


class Player : public Object
{
    public:
        Player(float in_x, float in_y, float in_width, float in_height, int L) : Object(in_x, in_y, in_width, in_height, L){};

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
};

class Enemy : public Object {
private:
    int dir = 1;

public:
    Enemy(float in_x, float in_y, float in_width, float in_height, int L)
        : Object(in_x, in_y, in_width, in_height, L) {}

    std::vector<Missile> bad_missiles;

    void pattern(float screen_width){
        if (destroyed) {return;}

        float half_w = width / 2.f;
        x += dir * speed;

        if (x + half_w >= screen_width) {
            x = screen_width - half_w;
            dir = -1;
            y += 25.f;
        } else if (x - half_w <= 0.f) {
            x = half_w;
            dir = 1;
            y += 25.f;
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




};



int main(){
    const float WIDTH = 1200.f;
    const float HEIGHT = 800.f; 
    
    sf::Clock clock;

    int point = 0;
    sf::Font font("arial.ttf");
    sf::Text text(font);
    std::string t1 = "SCORE: ";
    t1 += std::to_string(point);
    text.setString(t1);
    text.setCharacterSize(40);
    text.setPosition({50,10});

    

    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Space Invader - Krystian Dabinski - s208885");
    window.setFramerateLimit(60);

    Player gracz(100, 700, 50, 50, 1);


    std::vector<Enemy> starter;
    const int K = 5; // x
    const int R = 3; // y
    const float SizeY = 25.f;
    const float SizeX = 25.f;
    

    for(int y = 0;  y < R; y++){
        for(int x = 0;  x < K; x++){
            float posX = x * 5 * SizeX + 100.f;
            float posY = y * 5 * SizeY + 100.f;
            starter.emplace_back(posX, posY, SizeX, SizeY, 1);
        }
    }


    while (window.isOpen()) {

        
        float deltaTime = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) { window.close(); } }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            { gracz.MoveLeft(); } 
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) 
            { gracz.MoveRight(WIDTH); } 
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
            { gracz.shoot();  } 

        gracz.clampToBounds(WIDTH);  
        gracz.update_missles();
        gracz.timer(deltaTime);
        
        for(auto& enemy : starter){
            enemy.pattern(WIDTH); 
            enemy.check(gracz.good_missile);
            if(enemy.isDestroyed() == true){
                point += enemy.getPoints();
                std::string t1 = "SCORE: ";
                t1 += std::to_string(point);
                text.setString(t1);
            }}


        std::erase_if(starter, [](const Enemy& enemy){ return enemy.isDestroyed(); });
        std::erase_if(gracz.good_missile, [](const Missile& b){ return b.isDestroyed(); });     

        window.clear(sf::Color(30, 30, 40));
        gracz.draw_with_missles(window);
        for(auto& enemy : starter){enemy.draw(window);}
        window.draw(text);
        window.display();
    }
    return 0; 
};