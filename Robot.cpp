enum class Affiliation {
    player;
    enemy;
    ally;
};

class Robot {
private:
    Affiliation affiliation;

    int max_hp_;
    int cur_hp_;

    int max_ap_;
    int cur_ap_;

    int level_;
    int exp_;
    int exp_to_next_lvl_;

    int damage_;
    int attack_range_;

public:
    Robot() {
    }

    bool isDead() {
        return !cur_hp_;
    }

    void recieveDamage(int income_damage) {
        if (income_damage > cur_hp_) {
            income_damage = cur_hp_;
        }
        cur_hp_ -= income_damage;
    }

    void dealDamage(Robot *target) {
        target->recieveDamage(damage_);
    }


private:
    checkParametrs() {
    }
}
