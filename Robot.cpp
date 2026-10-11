#include "Robot.hpp"


Robot::Robot() {
}

Affiliation Robot::getAffiliation() {
    return affiliation;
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
    target->recieveDamage(damage_);
}


void Robot::checkParametrs() {
}
