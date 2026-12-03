#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>


class Object : public sf::RectangleShape 
{
    private:
        int HP;
        bool destroyed;
        float speed;
        float fire_rate;
        float points;
    public:
        Object(sf::Vector2f startPos, sf::Vector2f size, int L);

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

Object::Object(sf::Vector2f in_startPos, sf::Vector2f in_size, int in_L){
    HP = in_L;
    speed = in_L;
    fire_rate = in_L/10;
    points = 10*in_L;
    destroyed = false;
    this->setSize(in_size);
    this->setPosition(in_startPos);
    this->setOutlineThickness(2.f);
};








int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Space Invader - Krystian Dabinski - s208885");
    window.setFramerateLimit(60);


    Object test(sf::Vector2f(100,100), sf::Vector2f(50, 50), 1);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color(30, 30, 40));
        window.draw(test);
        window.display();
    }

    return 0;
}

