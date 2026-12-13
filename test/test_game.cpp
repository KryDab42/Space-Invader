#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "Object.h"
#include "Missiles.h"
#include "Player.h"
#include "Enemy.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("Object: HP, trafienia i clampToBounds", "[Object]") {
    Object obj(10.f, 100.f, 40.f, 20.f, 2);

    obj.clampToBounds(800.f);
    REQUIRE_THAT(obj.getX(), WithinAbs(20.f, 1e-4f));

    obj.hit();
    REQUIRE(obj.getHP() == 1);
    REQUIRE_FALSE(obj.isDestroyed());

    obj.hit();
    REQUIRE(obj.getHP() == 0);
    REQUIRE(obj.isDestroyed());
}

TEST_CASE("Missile: ruch w gore i w dol", "[Missile]") {
    Missile m(100.f, 200.f, 10.f, 20.f, 1);

    m.moveY(true);
    REQUIRE_THAT(m.getY(), WithinAbs(190.f, 1e-4f));

    m.moveY(false);
    REQUIRE_THAT(m.getY(), WithinAbs(200.f, 1e-4f));
}

TEST_CASE("Player: cooldown strzalu i kolizja z pociskiem wroga", "[Player]") {
    Player player(400.f, 600.f, 50.f, 40.f, 2);

    player.timer(0.6f); // > fire_rate (0.5f)
    player.shoot();
    REQUIRE(player.good_missile.size() == 1);

    std::vector<Enemy> enemies;
    enemies.emplace_back(400.f, 100.f, 30.f, 30.f, 1);
    enemies[0].bad_missiles.emplace_back(400.f, 600.f, 8.f, 20.f, 1);

    player.check(enemies);
    REQUIRE(player.getHP() == 1);
    REQUIRE(enemies[0].bad_missiles[0].isDestroyed());
}

TEST_CASE("Enemy: zawracanie przy krawedzi i trafienie pociskiem gracza", "[Enemy]") {
    Enemy enemy(788.f, 100.f, 20.f, 20.f, 1);
    enemy.pattern(800.f);
    REQUIRE_THAT(enemy.getX(), WithinAbs(790.f, 1e-4f));
    REQUIRE_THAT(enemy.getY(), WithinAbs(150.f, 1e-4f));

    std::vector<Missile> missiles;
    missiles.emplace_back(790.f, 150.f, 10.f, 25.f, 1);
    enemy.check(missiles);
    REQUIRE(enemy.isDestroyed());
    REQUIRE(missiles[0].isDestroyed());
}