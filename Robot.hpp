#ifndef ROBOT_HOG
#define ROBOT_HOG

#define RB_DEFAULT_NEXT_LVL_EXP 100

#define RB_DEFAULT_HP 100
#define RB_DEFAULT_AP 10

#define RB_DEFAULT_DAMAGE 30
#define RB_DEFAULT_ATTACK_RANGE 5
#define RB_DEFAULT_ATTACK_COST 2

#define RB_DEFAULT_VISUAL_RANGE 10

#define RB_EXP_ON_DEATH 50
#define RB_LVLUP_BONUS 1.2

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

    int damage_;
    int attack_range_;

    int visual_range_;

    int level_;
    int exp_;
    int next_lvl_exp_;


public:
    Robot(Affiliation affiliation, int level = 1);

    Affiliation getAffiliation();
    int getLVL();
    int getEXP();
    int getNextLvlExp();
    int getMaxHP();
    int getCurrentHP();
    int getMaxAP();
    int getAvailableAP();
    int getDamage();
    int getAttackRange();
    int getVisualRange();

    void spendAP(int ap);
    void restoreAP();

    void giveEXP(Robot *reciever);
    void recieveEXP(int exp);
    void lvlUp();

    bool isDead();
    void recieveDamage(int income_damage);
    void dealDamage(Robot *target);

    void recieveHeal(int income_heal);
    void heal(Robot *target);

private:
    void checkParametrs();
};

#endif
