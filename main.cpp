#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>


class Object : public sf::RectangleShape 
{
    protected:
        float x, y;
        float width, height;
        int HP;
        bool destroyed;
        float speed;
        float fire_rate;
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

        void position(){
            setPosition({x, y});
        }
 
};

Object::Object(float in_x, float in_y, float in_width, float in_height, int in_L){
    destroyed = false;
    x = in_x;
    y = in_y;
    width = in_width;
    height = in_height;

    HP = in_L;
    speed = 5.0f*in_L;
    fire_rate = in_L/10.0f;
    points = 10.0f*in_L;


    this->setSize({in_width, in_height});
    this->setPosition({in_x, in_y});
    this->setOutlineThickness(2.f);
    this->setOrigin({in_width/2, in_height/2});
};


class Player : public Object
{
    public:
        Player(float in_x, float in_y, float in_width, float in_height, int L) : Object(in_x, in_y, in_width, in_height, L){};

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
 
};







int main() {
    const float WIDTH = 1000.f;
    const float HEIGHT = 800.f; 
    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Space Invader - Krystian Dabinski - s208885");
    window.setFramerateLimit(60);

    Player gracz(100, 700, 100, 100, 1);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) 
                { window.close(); }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
                { gracz.MoveLeft(); } 
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) 
                { gracz.MoveRight(WIDTH); } 
            gracz.clampToBounds(WIDTH);  
        }

        window.clear(sf::Color(30, 30, 40));
        gracz.draw(window);
        window.display();
    }

    return 0;
}

