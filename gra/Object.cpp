#include "Object.h"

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

void Object::hit(){
            if(destroyed){}
            else{
                HP = HP - 1;
                if(HP <= 0){
                    destroyed = true;
                }
            }
        }

void Object::draw(sf::RenderTarget &target) const
        { if(!destroyed){
            target.draw(*this);
        }}
void Object::MoveLeft(){
            if(x > 0){
            x = x - speed;
            setPosition({x, y});}else{x = 0;};
        };
 void Object::MoveRight(float w){
            if(x < w){
            x = x + speed;
            setPosition({x, y});}else{x = w;}
        };
void Object::clampToBounds(float screen_width){
            if (x - width/2 <= 0){
                x = width/2;
                setPosition({x, y});
            };
            if (x + width/2 >= screen_width){
                x = screen_width-width/2;
                setPosition({x, y});
            };
        }
 