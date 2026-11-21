#ifndef ROBOT_HOG
#define ROBOT_HOG

#include <array>
#include <vector>

#define RB_DEFAULT_NEXT_LVL_EXP 100

#define RB_DEFAULT_HP 100
#define RB_DEFAULT_AP 10

#define RB_DEFAULT_DAMAGE 30
#define RB_DEFAULT_ATTACK_RANGE 3
#define RB_DEFAULT_ATTACK_COST 2

#define RB_DEFAULT_VISUAL_RANGE 12

#define RB_EXP_ON_DEATH 50
#define RB_LVLUP_BONUS 1.2
#define RB_DEFAULT_SP 1

#define RB_SKILL_1 0
#define RB_SKILL_2 1
#define RB_SKILL_3 2
#define RB_SKILL_4 3


class Skill;
class Status;
enum class StatusId;
class Field;

#include "Status.hpp"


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
    int skill_points_;

public:
    std::array<Skill*, 4> skills_;
    std::vector<Status*> statuses_;

    Robot(Affiliation affiliation, int level = 1);
    ~Robot();

    Affiliation getAffiliation();
    int getLVL();
    int getEXP();
    int getNextLvlExp();
    int getSkillPoints();
    int getMaxHP();
    int getCurrentHP();
    int getMaxAP();
    int getAvailableAP();
    int getDamage();
    int getAttackRange();
    int getVisualRange();

    void spendSkillPoint();

    void spendAP(int ap);
    void restoreAP();

    void giveEXP(Robot *reciever);
    void recieveEXP(int exp);
    void improveStats();
    void lvlUp();

    bool isDead();
    void recieveDamage(int income_damage);
    void attack(Robot *target);

    void recieveHeal(int income_heal);
    void heal(Robot *target);

    void linkSkillsToField(Field *field);

    void applyStatus(Status *status);
    void removeStatus(StatusId id);
    Status * getStatus(StatusId id);
    bool haveStatus(StatusId id);

    void endTurn();
};

#endif
