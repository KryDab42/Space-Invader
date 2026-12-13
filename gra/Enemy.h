#pragma once
#include "Object.h"
#include "Missiles.h"


// Enemy is singular entity, marching down to end your game.
// Pattern is method regulating movement of enemy in game, bad shot creates pattern of shooting towards player
// Updates like in Player are for mengaing SFML window
class Enemy : public Object {
private:
    int dir = 1;
    
public:
    Enemy(float in_x, float in_y, float in_width, float in_height, int L);

    std::vector<Missile> bad_missiles;
    // Source - https://stackoverflow.com/a/686373
    float r = 4.0 + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/(9.5-1.0)));

    void pattern(float screen_width);

    void check(std::vector<Missile> &m);
    
    bool bad_shoot( float t);
    void update_missles(float h);
    void draw_with_missles(sf::RenderTarget &target) const;
    
};

