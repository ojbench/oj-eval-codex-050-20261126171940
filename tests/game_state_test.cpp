#include "../src.hpp"
#include <cassert>
#include <cmath>

using Bullet = GameState::BulletType;
using Item = GameState::ItemType;

template <class Action>
void expectInvalid(Action action) {
    bool caught = false;
    try { action(); }
    catch (const InvalidOperation&) { caught = true; }
    assert(caught);
}

int main() {
    GameState game;
    game.reloadBullets(3, 3);
    assert(game.nextLiveBulletProbability() == 0.5);
    game.reloadItem(0, Item::Converter);
    game.reloadItem(0, Item::Magnifier);
    game.useConverter(Bullet::Live);
    assert(game.nextBlankBulletProbability() == 1.0);
    expectInvalid([&] { game.useConverter(Bullet::Blank); });
    assert(game.nextBlankBulletProbability() == 1.0);
    game.fireAtSelf(Bullet::Blank);
    assert(std::abs(game.nextLiveBulletProbability() - 0.4) < 1e-12);
    game.useMagnifier(Bullet::Live);
    expectInvalid([&] { game.useDummy(Bullet::Live); });
    assert(game.nextLiveBulletProbability() == 1.0);
    game.reloadItem(0, Item::Dummy);
    game.useDummy(Bullet::Live);
    assert(game.nextLiveBulletProbability() == 0.25);

    GameState cage;
    cage.reloadBullets(0, 2);
    cage.reloadItem(0, Item::Cage);
    cage.reloadItem(0, Item::Cage);
    cage.useCage();
    cage.fireAtSelf(Bullet::Blank);
    cage.fireAtOpponent(Bullet::Blank);
    cage.reloadBullets(10, 0);
    expectInvalid([&] { cage.useCage(); });
    cage.fireAtOpponent(Bullet::Live);
    cage.fireAtSelf(Bullet::Live);
    cage.useCage(); // The failed use preserved the second cage for this turn.
    cage.fireAtOpponent(Bullet::Live);
    cage.fireAtOpponent(Bullet::Live);
    cage.fireAtSelf(Bullet::Live);
    assert(cage.winnerId() == 0);

    GameState reverse;
    reverse.reloadBullets(1, 1);
    reverse.reloadItem(0, Item::Converter);
    reverse.reloadItem(0, Item::Converter);
    reverse.useConverter(Bullet::Blank);
    assert(reverse.nextLiveBulletProbability() == 1.0);
    reverse.useConverter(Bullet::Live);
    assert(reverse.nextBlankBulletProbability() == 1.0);
    reverse.fireAtSelf(Bullet::Blank);
    assert(reverse.nextLiveBulletProbability() == 1.0);
}
