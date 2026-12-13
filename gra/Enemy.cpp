#include "Enemy.h"


Enemy::Enemy(float in_x, float in_y, float in_width, float in_height, int L)
        : Object(in_x, in_y, in_width, in_height, L) 
        {speed = 3.0f; 
        setFillColor(sf::Color(250, 40, 49));}

void Enemy::pattern(float screen_width){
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

void Enemy::check(std::vector<Missile> &m){
        if(destroyed){return;};
        for(Missile& Missile : m){ 
            if(x + width/2 > Missile.getX()  && x - width/2 < Missile.getX() && Missile.getY() > y - height/2 && Missile.getY() < y + height/2){
                Missile.hit();
                this->hit();
                break;
            }
        }
    }


bool Enemy::bad_shoot( float t){
        if(destroyed){return false;}
        shot_time += t;
        if(shot_time >= r){
            shot_time = 0.0;
            bad_missiles.emplace_back(x, y + height / 2.f, 8.f, 20.f, 1);
            return true;
        }
        return false;
    }

void Enemy::update_missles(float h) {
            for (auto& missile : bad_missiles) {
                missile.moveY(false);
            std::erase_if(bad_missiles, [h](const Missile& m) {
                return m.isDestroyed() || m.getY() > h + 50.f;});   
        }
    }

void Enemy::draw_with_missles(sf::RenderTarget &target) const{
        Object::draw(target);
        for (const auto& missile : bad_missiles){
            missile.draw(target);
        }
    }
    
