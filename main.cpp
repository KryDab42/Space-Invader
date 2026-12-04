#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include <vector>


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
                if(HP < 0){
                    destroyed = true;
                }
            }
        }
        void draw(sf::RenderTarget &target) const
        { if(!destroyed){
            target.draw(*this);
        }}
 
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

class Missle : public Object{
    public:
    Missle(float in_x, float in_y, float in_width, float in_height, int L) : Object(in_x, in_y, in_width, in_height, L){};

    void move(){
        y = y - speed;
        setPosition({x, y});
    }
};


class Player : public Object
{
    public:
        Player(float in_x, float in_y, float in_width, float in_height, int L) : Object(in_x, in_y, in_width, in_height, L){};
        
        std::vector<Missle> good_missle;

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
                setPosition({0 + width/2, y});
            };
             if (x + width/2 >= screen_width){
                setPosition({screen_width - width/2, y});
            };
        }
        void timer(float T){
            shot_time += T;
        }
        void shoot(){
            if(fire_rate < shot_time){
                good_missle.emplace_back(x,y,20.f,50.f,1);
                shot_time = 0.f;}
        }
        void draw_with_missles(sf::RenderTarget &target) const{
            Object::draw(target);
            for (const auto& missle : good_missle){
                missle.draw(target);
            }
        }
        void update_missles() {
        for (auto& missle : good_missle) {
            missle.move();
        }
    }
};






int main() {
    const float WIDTH = 1000.f;
    const float HEIGHT = 800.f; 
    
    sf::Clock clock;

    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Space Invader - Krystian Dabinski - s208885");
    window.setFramerateLimit(60);

    Player gracz(100, 700, 100, 100, 1);

    while (window.isOpen()) {

        int point = 0;
        //Wprowadz max score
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


        window.clear(sf::Color(30, 30, 40));
        gracz.draw_with_missles(window);
        window.display();
    }

    return 0;
}

