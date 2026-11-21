#include "Skill.hpp"


// AOEHit

AOEHit::AOEHit(Robot *robot): id_(SkillId::aoe_hit), caster_(robot), field_(nullptr) {
    level_ = 0;
    skill_cost_ = SK_AOEHIT_DEF_COST;
    range_ = SK_AOEHIT_DEF_RANGE;
}

SkillId AOEHit::getId() const {
    return id_;
}

Robot * AOEHit::getCaster() {
    return caster_;
}

int AOEHit::getSkillCost() {
    return skill_cost_;
}

int AOEHit::getLevel() {
    return level_;
}

int AOEHit::getRange() {
    return range_;
}

void AOEHit::linkField(Field *field) {
    field_ = field;
}

void AOEHit::upgrade() {
    if (caster_->getSkillPoints() == 0) {
        return;
    }

    if (level_ == 0) {
        level_++;
    }
    else if (level_ < SK_MAX_LEVEL) {
        level_++;
        range_++;
    }

    caster_->spendSkillPoint();
}

void AOEHit::use(SkillTarget *target) {
    if (caster_->getAvailableAP() < skill_cost_) {
        return;
    }
    if (caster_->haveStatus(StatusId::overload)) {
        caster_->removeStatus(StatusId::overload);
        caster_->spendAP(skill_cost_);
        return;
    }

    std::unordered_set<Position> *attack_tiles;
    attack_tiles = field_->findAllTilesInRange(field_->getRobotPosition(caster_), getRange());

    for (auto it = attack_tiles->begin(); it != attack_tiles->end(); it++) {
        Robot *target = field_->getTile(*it)->getStandingRobot();
        if (target && target->getAffiliation() == Affiliation::enemy) {
            target->recieveDamage(caster_->getDamage());

            StatusCreator ol(StatusId::overload);
            target->applyStatus(ol());

            if (target->isDead()) {
                target->giveEXP(caster_);
                field_->removeRobot(target);
            }
        }
    }

    caster_->spendAP(skill_cost_);
    delete attack_tiles;
}


// FarHit

FarHit::FarHit(Robot *robot): id_(SkillId::far_hit), caster_(robot), field_(nullptr) {
    level_ = 0;
    skill_cost_ = SK_FARHIT_DEF_COST;
    damage_mult_ = SK_FARHIT_DEF_DM;
    range_ = SK_FARHIT_DEF_RANGE;
}

SkillId FarHit::getId() const {
    return id_;
}

Robot * FarHit::getCaster() {
    return caster_;
}

int FarHit::getSkillCost() {
    return skill_cost_;
}

int FarHit::getLevel() {
    return level_;
}

int FarHit::getRange() {
    return range_;
}

void FarHit::linkField(Field *field) {
    field_ = field;
}

void FarHit::upgrade() {
    if (caster_->getSkillPoints() == 0) {
        return;
    }

    if (level_ == 0) {
        level_++;
    }
    else if (level_ < SK_MAX_LEVEL) {
        level_++;
        damage_mult_ += SK_FARHIT_UPGRADE_DM;
    }

    caster_->spendSkillPoint();
}

void FarHit::use(SkillTarget *target) {
    if (!target) return;
    if (caster_->getAvailableAP() < skill_cost_) {
        return;
    }
    if (caster_->haveStatus(StatusId::overload)) {
        caster_->removeStatus(StatusId::overload);
        caster_->spendAP(skill_cost_);
        return;
    }

    int res_damage = caster_->getDamage() * damage_mult_;
    target->robot->recieveDamage(res_damage);

    StatusCreator burn(StatusId::burn);
    target->robot->applyStatus(burn());

    if (target->robot->isDead()) {
        target->robot->giveEXP(caster_);
        field_->removeRobot(target->robot);
    }

    caster_->spendAP(skill_cost_);
}


// SelfHeal

SelfHeal::SelfHeal(Robot *robot): id_(SkillId::self_heal), caster_(robot) {
    level_ = 0;
    skill_cost_ = SK_SELFHEAL_DEF_COST;
    heal_mult_ = SK_SELFHEAL_DEF_HM;
}

SkillId SelfHeal::getId() const {
    return id_;
}

Robot * SelfHeal::getCaster() {
    return caster_;
}

int SelfHeal::getSkillCost() {
    return skill_cost_;
}

int SelfHeal::getLevel() {
    return level_;
}

int SelfHeal::getRange() {
    return 0;
}

void SelfHeal::upgrade() {
    if (caster_->getSkillPoints() == 0) {
        return;
    }

    if (level_ == 0) {
        level_++;
    }
    else if (level_ < SK_MAX_LEVEL) {
        level_++;
        heal_mult_ += SK_SELFHEAL_UPGRADE_HM;
    }

    caster_->spendSkillPoint();
}

void SelfHeal::use(SkillTarget *target) {
    if (caster_->getAvailableAP() < skill_cost_) {
        return;
    }
    if (caster_->haveStatus(StatusId::overload)) {
        caster_->removeStatus(StatusId::overload);
        caster_->spendAP(skill_cost_);
        return;
    }

    int res_heal = (caster_->getDamage() / 2) * heal_mult_;
    int overheal = res_heal - (caster_->getMaxHP() - caster_->getCurrentHP());

    caster_->recieveHeal(res_heal);
    if (overheal > 0) {
        StatusCreator shield(StatusId::shield, overheal);
        caster_->applyStatus(shield());
    }
    caster_->spendAP(skill_cost_);
}


// Teleportation

Teleportation::Teleportation(Robot *robot): id_(SkillId::teleportation), caster_(robot), field_(nullptr) {
    level_ = 0;
    skill_cost_ = SK_TP_DEF_COST;
    range_ = SK_TP_DEF_RANGE;
}

SkillId Teleportation::getId() const {
    return id_;
}

Robot * Teleportation::getCaster() {
    return caster_;
}

int Teleportation::getSkillCost() {
    return skill_cost_;
}

int Teleportation::getLevel() {
    return level_;
}

int Teleportation::getRange() {
    return range_;
}

void Teleportation::linkField(Field *field) {
    field_ = field;
}

void Teleportation::upgrade() {
    if (caster_->getSkillPoints() == 0) {
        return;
    }

    if (level_ == 0) {
        level_++;
    }
    else if (level_ < SK_MAX_LEVEL) {
        level_++;
        skill_cost_--;
    }

    caster_->spendSkillPoint();
}

void Teleportation::use(SkillTarget *target) {
    if (!target) return;
    if (caster_->getAvailableAP() < skill_cost_) {
        return;
    }
    if (caster_->haveStatus(StatusId::overload)) {
        caster_->removeStatus(StatusId::overload);
        caster_->spendAP(skill_cost_);
        return;
    }

    field_->moveRobot(caster_, target->pos, skill_cost_, true);
}
