#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>

//Object is main, parent class for the other types of entities in the game
//It bases all the essentials - HP, Speed, Position, width and height
//Its methods are past down and developed by child-classes (or universal as getters)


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

        void hit();
        void draw(sf::RenderTarget &target) const;
        void MoveLeft();
        void MoveRight(float w);
        void clampToBounds(float screen_width);

        bool isDestroyed() const {return destroyed;};
        float getPoints(){return points;};
        float getY() const {return y;};
        float getX(){return x;};
        int getHP(){return HP;};
};