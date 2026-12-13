#pragma once
#include "Object.h"

//Small class about creating bullets shooted by enemies and player
//boolean a tells missile to move up or down in SFML window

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