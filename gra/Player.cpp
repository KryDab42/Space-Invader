#include "Player.h"

Player::Player(float in_x, float in_y, float in_width, float in_height, int L) : Object(in_x, in_y, in_width, in_height, L)
{speed = 10.0f; setFillColor(sf::Color(144, 238, 144));};

void Player::timer(float T){
            shot_time += T;
        }

void Player::shoot(){
            if(fire_rate < shot_time){
                good_missile.emplace_back(x,y,10.f,25.f,1);
                shot_time = 0.f;}
        }
void Player::draw_with_missles(sf::RenderTarget &target) const{
            Object::draw(target);
            for (const auto& missile : good_missile){
                missile.draw(target);
            }
        }
void Player::update_missles() {
            for (auto& missile : good_missile) {
                missile.moveY(true);
        }}
void Player::check(std::vector<Enemy>& enemies){
            if(destroyed) { return; }

            for (Enemy& enemy : enemies) {
                for (Missile& missile : enemy.bad_missiles) {
                    if (missile.isDestroyed()) { continue; }

                    if (x + width / 2.f > missile.getX() && x - width / 2.f < missile.getX() &&
                        missile.getY() > y - height / 2.f && missile.getY() < y + height / 2.f)
                    {
                        missile.hit();
                        this->hit();
                        if(destroyed) {return;}
                    }
                }
            }
        };

