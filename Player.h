#pragma once
#include "Object.h"
#include "Enemy.h"

class Player : public Object
{
    public:
        Player(float in_x, float in_y, float in_width, float in_height, int L);
        
        std::vector<Missile> good_missile;
    
        void timer(float T);
        
        void shoot();
        void draw_with_missles(sf::RenderTarget &target) const;
        void update_missles();

        void check(std::vector<Enemy>& enemies);
};