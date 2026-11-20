#include "Robot.hpp"
#include "Skill.hpp"


Robot::Robot(Affiliation affiliation, int level): affiliation_(affiliation), level_(level) {
    exp_ = 0;
    next_lvl_exp_ = RB_DEFAULT_NEXT_LVL_EXP;
    for (int i = 0; i < level_ - 1; i++) {
        next_lvl_exp_ *= RB_LVLUP_BONUS;
    }
    skill_points_ = RB_DEFAULT_SP;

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

    if (affiliation_ == Affiliation::player) {
        skills_[RB_SKILL_1] = new AOEHit(this);
        skills_[RB_SKILL_2] = new FarHit(this);
        skills_[RB_SKILL_3] = new SelfHeal(this);
        skills_[RB_SKILL_4] = new Teleportation(this);
    }
    else {
        skills_[RB_SKILL_1] = new SelfHeal(this);
        skills_[RB_SKILL_2] = new Teleportation(this);
        skills_[RB_SKILL_3] = nullptr;
        skills_[RB_SKILL_4] = nullptr;
    }
}

Robot::~Robot() {
    if (skills_[RB_SKILL_1]) delete skills_[RB_SKILL_1];
    if (skills_[RB_SKILL_2]) delete skills_[RB_SKILL_2];
    if (skills_[RB_SKILL_3]) delete skills_[RB_SKILL_3];
    if (skills_[RB_SKILL_4]) delete skills_[RB_SKILL_4];

    for (auto it = statuses_.begin(); it != statuses_.end(); it++) {
        if (*it) {
            delete *it;
        }
    }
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

int Robot::getSkillPoints() {
    return skill_points_;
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

void Robot::spendSkillPoint() {
    if (skill_points_ == 0) return;
    skill_points_--;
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
    while (exp_ >= next_lvl_exp_) {
        lvlUp();
    }
}

void Robot::lvlUp() {
    exp_ -= next_lvl_exp_;
    level_++;
    next_lvl_exp_ *= RB_LVLUP_BONUS;
    skill_points_++;

    float hp_percent = (float)cur_hp_ / max_hp_;
    max_hp_ *= RB_LVLUP_BONUS;
    cur_hp_ = max_hp_ * hp_percent;

    damage_ *= RB_LVLUP_BONUS;
}


bool Robot::isDead() {
    if (cur_hp_ <= 0) return true;
    return false;
}

void Robot::recieveDamage(int income_damage) {
    if (income_damage < 0) {
        income_damage = 0;
    }

    Shield *shield = static_cast<Shield*>(getStatus(StatusId::shield));

    int after_shield_damage = income_damage;

    if (shield) {
        after_shield_damage = income_damage - shield->getHP();
        int shield_damage;

        if (after_shield_damage <= 0) {
            shield_damage = income_damage;
            after_shield_damage = 0;
        }
        else {
            shield_damage = shield->getHP();
        }

        shield->decreaseHP(shield_damage);
    }

    cur_hp_ -= after_shield_damage;
}

void Robot::attack(Robot *target) {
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


void Robot::linkSkillsToField(Field *field) {
    for (size_t i = 0; i < skills_.size(); i++) {
        if (skills_[i]) {
            skills_[i]->linkField(field);
        }
    }
}


void Robot::applyStatus(Status *status) {
    if (!status) return;

    status->apply(this);
}


void Robot::removeStatus(StatusId id) {
    Status *status = getStatus(id);
    if (status) {
        status->remove();
    }
}


Status * Robot::getStatus(StatusId id) {
    for (size_t i = 0; i < statuses_.size(); i++) {
        if (statuses_[i]->getId() == id) {
            return statuses_[i];
        }
    }

    return nullptr;
}


bool Robot::haveStatus(StatusId id) {
    for (size_t i = 0; i < statuses_.size(); i++) {
        if (statuses_[i]->getId() == id) {
            return true;
        }
    }

    return false;
}


void Robot::endTurn() {
    restoreAP();

    for (size_t i = 0; i < statuses_.size(); i++) {
        statuses_[i]->endTurnAction();
    }
}
