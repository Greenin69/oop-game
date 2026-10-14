#ifndef ROBOT_HOG
#define ROBOT_HOG

enum class Affiliation {
    player,
    enemy,
    ally
};


class Robot {
private:
    Affiliation affiliation_;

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
    Robot(Affiliation affiliation);

    Affiliation getAffiliation();

    bool isDead();

    void recieveDamage(int income_damage);
    void dealDamage(Robot *target);


private:
    void checkParametrs();
};

#endif
