#include "Robot.hpp"


Robot::Robot(Affiliation affiliation, int level): affiliation_(affiliation), level_(level) {
    exp_ = 0;
    next_lvl_exp_ = RB_DEFAULT_NEXT_LVL_EXP;
    for (int i = 0; i < level_ - 1; i++) {
        next_lvl_exp_ *= RB_LVLUP_BONUS;
    }

    max_hp_ = RB_DEFAULT_HP;
    for (int i = 0; i < level_ - 1; i++) {
        max_hp_ *= RB_LVLUP_BONUS;
    }
    cur_hp_ = max_hp_;

    max_ap_ = RB_DEFAULT_AP;
    cur_ap_ = max_ap_;

    damage_ = RB_DEFAULT_DAMAGE;
    for (int i = 0; i < level_ - 1; i++) {
        damage_ *= RB_LVLUP_BONUS;
    }

    attack_range_ = RB_DEFAULT_ATTACK_RANGE;

    visual_range_ = RB_DEFAULT_VISUAL_RANGE;
}

Affiliation Robot::getAffiliation() {
    return affiliation_;
}

int Robot::getLVL() {
    return level_;
}

int Robot::getEXP() {
    return exp_;
}
int Robot::getNextLvlExp() {
    return next_lvl_exp_;
}

int Robot::getMaxHP() {
    return max_hp_;
}
int Robot::getCurrentHP() {
    return cur_hp_;
}

int Robot::getMaxAP() {
    return max_ap_;
}
int Robot::getAvailableAP() {
    return cur_ap_;
}

int Robot::getDamage() {
    return damage_;
}

int Robot::getAttackRange() {
    return attack_range_;
}

int Robot::getVisualRange() {
    return visual_range_;
}


void Robot::spendAP(int ap) {
    if (ap <= 0) return;
    if (ap > cur_ap_) return;

    cur_ap_ -= ap;
}

void Robot::restoreAP() {
    cur_ap_ = max_ap_;
}


void Robot::giveEXP(Robot *reciever) {
    reciever->recieveEXP(RB_EXP_ON_DEATH * level_);
}

void Robot::recieveEXP(int exp) {
    exp_ += exp;
    if (exp_ >= next_lvl_exp_) {
        lvlUp();
    }
}

void Robot::lvlUp() {
    exp_ -= next_lvl_exp_;
    level_++;
    next_lvl_exp_ *= RB_LVLUP_BONUS;

    float hp_percent = (float)cur_hp_ / max_hp_;
    max_hp_ *= RB_LVLUP_BONUS;
    cur_hp_ = max_hp_ * hp_percent;

    damage_ *= RB_LVLUP_BONUS;
}


bool Robot::isDead() {
    return !cur_hp_;
}

void Robot::recieveDamage(int income_damage) {
    if (income_damage > cur_hp_) {
        income_damage = cur_hp_;
    }
    cur_hp_ -= income_damage;
}

void Robot::dealDamage(Robot *target) {
    if (cur_ap_ < RB_DEFAULT_ATTACK_COST) {
        return;
    }
    target->recieveDamage(damage_);
    spendAP(RB_DEFAULT_ATTACK_COST);
}


void Robot::recieveHeal(int income_heal) {
    int missed_hp = max_hp_ - cur_hp_;
    if (income_heal > missed_hp) {
        income_heal = missed_hp;
    }
    cur_hp_ += income_heal;
}

void Robot::heal(Robot *target) {
    if (cur_ap_ < RB_DEFAULT_ATTACK_COST) {
        return;
    }
    target->recieveHeal(damage_ / 2);
    spendAP(RB_DEFAULT_ATTACK_COST);
}


void Robot::checkParametrs() {
}
