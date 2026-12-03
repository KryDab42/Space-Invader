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

        void Hit(){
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
    fire_rate = in_L/10.0f;
    points = 10.0f*in_L;


    this->setSize({in_width, in_height});
    this->setPosition({in_x, in_y});
    this->setOutlineThickness(2.f);
};

class Player : public Object
{
    public:
        Player(float in_x, float in_y, float in_width, float in_height, int L) : Object(in_x, in_y, in_width, in_height, L){};

        void MoveLeft(){
            x = x - speed;
            setPosition({x, y});
        };
        void MoveRight(){
            x = x + speed;
            setPosition({x, y});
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
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Space Invader - Krystian Dabinski - s208885");
    window.setFramerateLimit(60);



    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color(30, 30, 40));
        window.display();
    }

    return 0;
}

