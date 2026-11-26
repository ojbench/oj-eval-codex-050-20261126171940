#pragma once

#include <exception>

class InvalidOperation : public std::exception {
public:
    const char* what() const noexcept override { return "invalid operation"; }
};

struct PlayInfo {
    int dummyCount = 0;
    int magnifierCount = 0;
    int converterCount = 0;
    int cageCount = 0;
};

class GameState {
public:
    enum class BulletType { Live, Blank };
    enum class ItemType { Dummy, Magnifier, Converter, Cage };

    GameState() = default;

    void fireAtOpponent(BulletType bullet) {
        consumeBullet(bullet);
        if (bullet == BulletType::Live) --hp_[1 - current_];
        endTurn();
    }

    void fireAtSelf(BulletType bullet) {
        consumeBullet(bullet);
        if (bullet == BulletType::Live) {
            --hp_[current_];
            endTurn();
        }
    }

    void useDummy(BulletType bullet) {
        consumeItem(items_[current_].dummyCount);
        consumeBullet(bullet);
    }

    void useMagnifier(BulletType bullet) {
        consumeItem(items_[current_].magnifierCount);
        known_ = true;
        top_ = bullet;
    }

    void useConverter(BulletType bullet) {
        consumeItem(items_[current_].converterCount);
        // The converted bullet remains in the chamber and is publicly known.
        if (bullet == BulletType::Live) {
            --live_;
            ++blank_;
            top_ = BulletType::Blank;
        } else {
            --blank_;
            ++live_;
            top_ = BulletType::Live;
        }
        known_ = true;
    }

    void useCage() {
        if (cageUsed_) throw InvalidOperation();
        consumeItem(items_[current_].cageCount);
        cageUsed_ = true;
        cageActive_ = true;
    }

    void reloadBullets(int liveCount, int blankCount) {
        live_ = liveCount;
        blank_ = blankCount;
        known_ = false;
    }

    void reloadItem(int playerId, ItemType item) {
        PlayInfo& info = items_[playerId];
        switch (item) {
            case ItemType::Dummy: ++info.dummyCount; break;
            case ItemType::Magnifier: ++info.magnifierCount; break;
            case ItemType::Converter: ++info.converterCount; break;
            case ItemType::Cage: ++info.cageCount; break;
        }
    }

    double nextLiveBulletProbability() const {
        if (known_) return top_ == BulletType::Live ? 1.0 : 0.0;
        return live_ + blank_ == 0 ? 0.0 : double(live_) / (live_ + blank_);
    }

    double nextBlankBulletProbability() const {
        if (known_) return top_ == BulletType::Blank ? 1.0 : 0.0;
        return live_ + blank_ == 0 ? 0.0 : double(blank_) / (live_ + blank_);
    }

    int winnerId() const {
        if (hp_[0] <= 0) return 1;
        if (hp_[1] <= 0) return 0;
        return -1;
    }

private:
    int hp_[2] = {5, 5};
    PlayInfo items_[2];
    int current_ = 0;
    int live_ = 0;
    int blank_ = 0;
    bool known_ = false;
    BulletType top_ = BulletType::Blank;
    bool cageUsed_ = false;
    bool cageActive_ = false;

    static void consumeItem(int& count) {
        if (count == 0) throw InvalidOperation();
        --count;
    }

    void consumeBullet(BulletType bullet) {
        if (bullet == BulletType::Live) --live_;
        else --blank_;
        known_ = false;
    }

    void endTurn() {
        if (winnerId() != -1) return;
        if (cageActive_) {
            cageActive_ = false;
        } else {
            current_ = 1 - current_;
            cageUsed_ = false;
        }
    }
};
