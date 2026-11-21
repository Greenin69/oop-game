#include "GameplayState.hpp"
#include "GameCycle.hpp"



void handleSkillInput(GameCycle *context, Key key, Robot *selected_robot) {
    switch (key) {
        case Key::skill1:
            if (selected_robot->skills_[RB_SKILL_1]) {
                context->changeToSkillState(selected_robot->skills_[RB_SKILL_1]);
                return;
            }
            break;
        case Key::skill2:
            if (selected_robot->skills_[RB_SKILL_2]) {
                context->changeToSkillState(selected_robot->skills_[RB_SKILL_2]);
                return;
            }
            break;
        case Key::skill3:
            if (selected_robot->skills_[RB_SKILL_3]) {
                context->changeToSkillState(selected_robot->skills_[RB_SKILL_3]);
                return;
            }
            break;
        case Key::skill4:
            if (selected_robot->skills_[RB_SKILL_4]) {
                context->changeToSkillState(selected_robot->skills_[RB_SKILL_4]);
                return;
            }
            break;

        case Key::upgrade_skill1:
            if (selected_robot->skills_[RB_SKILL_1]) {
                selected_robot->skills_[RB_SKILL_1]->upgrade();
            }
            break;
        case Key::upgrade_skill2:
            if (selected_robot->skills_[RB_SKILL_2]) {
                selected_robot->skills_[RB_SKILL_2]->upgrade();
            }
            break;
        case Key::upgrade_skill3:
            if (selected_robot->skills_[RB_SKILL_3]) {
                selected_robot->skills_[RB_SKILL_3]->upgrade();
            }
            break;
        case Key::upgrade_skill4:
            if (selected_robot->skills_[RB_SKILL_4]) {
                selected_robot->skills_[RB_SKILL_4]->upgrade();
            }
            break;
    }
}


// Noraml State

void NormalState::handleInput(Key key) {
    switch (key) {
        case Key::select: {
            Robot *robot = context_->field_->getTile(context_->cursor_->getPosition())->getStandingRobot();
            if (robot && robot->getAffiliation() == Affiliation::player) {
                context_->changeState(new MoveState(context_, robot));
                return;
            }
            break;
        }
        case Key::view:
            context_->changeState(new HighlightEnemiesState(context_));
            break;
    }
}


void NormalState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldNormal(visable_tiles);
    context_->io_->info_out_->printTileInfo(context_->cursor_->getPosition(), visable_tiles);

    delete visable_tiles;
}


// HighlightEnemiesState

void HighlightEnemiesState::handleInput(Key key) {
    switch (key) {
        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select: {
            Robot *robot = context_->field_->getTile(context_->cursor_->getPosition())->getStandingRobot();
            if (robot && robot->getAffiliation() == Affiliation::player) {
                context_->changeState(new MoveState(context_, robot));
                return;
            }
            break;
        }
        case Key::view:
            context_->changeState(new HighlightImpassableState(context_));
            break;
    }
}


void HighlightEnemiesState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldHighlight(visable_tiles, true, false, false);
    context_->io_->info_out_->printTileInfo(context_->cursor_->getPosition(), visable_tiles);

    delete visable_tiles;
}


// HighlightImpassableState

void HighlightImpassableState::handleInput(Key key) {
    switch (key) {
        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select: {
            Robot *robot = context_->field_->getTile(context_->cursor_->getPosition())->getStandingRobot();
            if (robot && robot->getAffiliation() == Affiliation::player) {
                context_->changeState(new MoveState(context_, robot));
                return;
            }
            break;
        }
        case Key::view:
            context_->changeState(new HighlightStatusesState(context_));
            break;
    }
}


void HighlightImpassableState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldHighlight(visable_tiles, false, true, false);
    context_->io_->info_out_->printTileInfo(context_->cursor_->getPosition(), visable_tiles);

    delete visable_tiles;
}


// HighlightStatusesState

void HighlightStatusesState::handleInput(Key key) {
    switch (key) {
        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select: {
            Robot *robot = context_->field_->getTile(context_->cursor_->getPosition())->getStandingRobot();
            if (robot && robot->getAffiliation() == Affiliation::player) {
                context_->changeState(new MoveState(context_, robot));
                return;
            }
            break;
        }
        case Key::view:
            context_->changeState(new NormalState(context_));
            break;
    }
}


void HighlightStatusesState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldHighlight(visable_tiles, false, false, true);
    context_->io_->info_out_->printTileInfo(context_->cursor_->getPosition(), visable_tiles);

    delete visable_tiles;
}


// Move State

MoveState::MoveState(GameCycle *context, Robot *robot): GameplayState(context), selected_robot_(robot) {}


MoveState::~MoveState() {
    if (available_tiles_) {
        delete available_tiles_;
    }
}


void MoveState::onEnter() {
    available_tiles_ = context_->field_->findValidMoves(selected_robot_);
}


void MoveState::onExit() {
    delete available_tiles_;
    available_tiles_ = nullptr;
    context_->io_->skill_out_->clearSkills();
}


void MoveState::handleInput(Key key) {
    switch (key) {
        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select: {
            Position cursor_pos = context_->cursor_->getPosition();
            if (context_->field_->getTile(cursor_pos)->getStandingRobot() == selected_robot_) {
                context_->changeState(new AttackState(context_, selected_robot_));
                return;
            }
            if (available_tiles_->contains(cursor_pos)) {
                context_->field_->moveRobot(selected_robot_, cursor_pos, (*available_tiles_)[cursor_pos]);
                context_->changeState(new NormalState(context_));
                return;
            }
            break;
        }

        case Key::skill1:
        case Key::skill2:
        case Key::skill3:
        case Key::skill4:
        case Key::upgrade_skill1:
        case Key::upgrade_skill2:
        case Key::upgrade_skill3:
        case Key::upgrade_skill4:
            handleSkillInput(context_, key, selected_robot_);
            break;
    }
}


void MoveState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldMovement(available_tiles_, visable_tiles);
    context_->io_->info_out_->printMoveTileInfo(available_tiles_, context_->cursor_->getPosition(), selected_robot_->getAvailableAP(), visable_tiles);
    context_->io_->skill_out_->printSkills(selected_robot_);

    delete visable_tiles;
}



// Attack state


AttackState::AttackState(GameCycle *context, Robot *robot): GameplayState(context), selected_robot_(robot) {}


AttackState::~AttackState() {
    if (available_tiles_) {
        delete available_tiles_;
    }
}


void AttackState::onEnter() {
    available_tiles_ = context_->field_->findAllTilesInRange(context_->field_->getRobotPosition(selected_robot_), selected_robot_->getAttackRange());
}


void AttackState::onExit() {
    delete available_tiles_;
    available_tiles_ = nullptr;
    context_->io_->skill_out_->clearSkills();
}


void AttackState::handleInput(Key key) {
    switch (key) {
        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select: {
            Position cursor_pos = context_->cursor_->getPosition();
            if (!available_tiles_->contains(cursor_pos)) {
                break;
            }
            Robot *robot = context_->field_->getTile(cursor_pos)->getStandingRobot();
            if (robot && robot->getAffiliation() == Affiliation::enemy) {
                context_->field_->robotAttack(selected_robot_, robot);
                context_->changeState(new NormalState(context_));
                return;
            }
            else if (robot && robot->getAffiliation() == Affiliation::ally) {
                context_->field_->robotHeal(selected_robot_, robot);
                context_->changeState(new NormalState(context_));
                return;
            }
            else if (robot && robot->getAffiliation() == Affiliation::player) {
                context_->changeState(new NormalState(context_));
                return;
            }
            break;
        }

        case Key::skill1:
        case Key::skill2:
        case Key::skill3:
        case Key::skill4:
        case Key::upgrade_skill1:
        case Key::upgrade_skill2:
        case Key::upgrade_skill3:
        case Key::upgrade_skill4:
            handleSkillInput(context_, key, selected_robot_);
            break;
    }
}


void AttackState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldAttack(available_tiles_, visable_tiles);
    context_->io_->info_out_->printTileInfo(context_->cursor_->getPosition(), visable_tiles);
    context_->io_->skill_out_->printSkills(selected_robot_);

    delete visable_tiles;
}


// AOEHitState

AOEHitState::AOEHitState(GameCycle *context, Robot *robot): GameplayState(context), selected_robot_(robot) {}


AOEHitState::~AOEHitState() {
    if (available_tiles_) {
        delete available_tiles_;
    }
}


void AOEHitState::onEnter() {
    for (size_t i = 0; i < selected_robot_->skills_.size(); i++) {
        if (selected_robot_->skills_[i]->getId() == SkillId::aoe_hit) {
            skill_num_ = i;
            skill_ = selected_robot_->skills_[skill_num_];
            break;
        }
    }

    Position robot_pos = context_->field_->getRobotPosition(selected_robot_);
    int skill_range = skill_->getRange();
    available_tiles_ = context_->field_->findAllTilesInRange(robot_pos, skill_range);
}


void AOEHitState::onExit() {
    delete available_tiles_;
    available_tiles_ = nullptr;
    context_->io_->skill_out_->clearSkills();
}


void AOEHitState::handleInput(Key key) {
    switch (key) {
        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select: {
            Position cursor_pos = context_->cursor_->getPosition();
            if (available_tiles_->contains(cursor_pos)) {
                skill_->use(nullptr);
                context_->changeState(new NormalState(context_));
                return;
            }
            break;
        }

        case Key::skill1:
        case Key::skill2:
        case Key::skill3:
        case Key::skill4:
        case Key::upgrade_skill1:
        case Key::upgrade_skill2:
        case Key::upgrade_skill3:
        case Key::upgrade_skill4:
            handleSkillInput(context_, key, selected_robot_);
            break;
    }
}


void AOEHitState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldAttack(available_tiles_, visable_tiles, false);
    context_->io_->info_out_->printTileInfo(context_->cursor_->getPosition(), visable_tiles);
    context_->io_->skill_out_->printSkills(selected_robot_, skill_num_);

    delete visable_tiles;
}


// FarHitState

FarHitState::FarHitState(GameCycle *context, Robot *robot): GameplayState(context), selected_robot_(robot) {}


FarHitState::~FarHitState() {
    if (available_tiles_) {
        delete available_tiles_;
    }
}


void FarHitState::onEnter() {
    for (size_t i = 0; i < selected_robot_->skills_.size(); i++) {
        if (selected_robot_->skills_[i]->getId() == SkillId::far_hit) {
            skill_num_ = i;
            skill_ = selected_robot_->skills_[skill_num_];
            break;
        }
    }

    Position robot_pos = context_->field_->getRobotPosition(selected_robot_);
    int skill_range = skill_->getRange();
    available_tiles_ = context_->field_->findAllTilesInRange(robot_pos, skill_range);
}


void FarHitState::onExit() {
    delete available_tiles_;
    available_tiles_ = nullptr;
    context_->io_->skill_out_->clearSkills();
}


void FarHitState::handleInput(Key key) {
    switch (key) {
        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select: {
            Position cursor_pos = context_->cursor_->getPosition();
            if (!available_tiles_->contains(cursor_pos)) {
                break;
            }
            Robot *robot = context_->field_->getTile(cursor_pos)->getStandingRobot();
            if (robot && robot->getAffiliation() == Affiliation::enemy) {
                SkillTarget st;
                st.robot = {robot};
                skill_->use(&st);
                context_->changeState(new NormalState(context_));
                return;
            }
            break;
        }

        case Key::skill1:
        case Key::skill2:
        case Key::skill3:
        case Key::skill4:
        case Key::upgrade_skill1:
        case Key::upgrade_skill2:
        case Key::upgrade_skill3:
        case Key::upgrade_skill4:
            handleSkillInput(context_, key, selected_robot_);
            break;
    }
}


void FarHitState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldAttack(available_tiles_, visable_tiles, false);
    context_->io_->info_out_->printTileInfo(context_->cursor_->getPosition(), visable_tiles);
    context_->io_->skill_out_->printSkills(selected_robot_, skill_num_);

    delete visable_tiles;
}


// SelfHealState

SelfHealState::SelfHealState(GameCycle *context, Robot *robot): GameplayState(context), selected_robot_(robot) {}


SelfHealState::~SelfHealState() {}


void SelfHealState::onEnter() {
    for (size_t i = 0; i < selected_robot_->skills_.size(); i++) {
        if (selected_robot_->skills_[i]->getId() == SkillId::self_heal) {
            skill_num_ = i;
            skill_ = selected_robot_->skills_[skill_num_];
            break;
        }
    }
}


void SelfHealState::onExit() {
    context_->io_->skill_out_->clearSkills();
}


void SelfHealState::handleInput(Key key) {
    switch (key) {
        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select: {
            Position cursor_pos = context_->cursor_->getPosition();
            Robot *robot = context_->field_->getTile(cursor_pos)->getStandingRobot();
            if (robot && robot == selected_robot_) {
                skill_->use(nullptr);
                context_->changeState(new NormalState(context_));
                return;
            }
            break;
        }

        case Key::skill1:
        case Key::skill2:
        case Key::skill3:
        case Key::skill4:
        case Key::upgrade_skill1:
        case Key::upgrade_skill2:
        case Key::upgrade_skill3:
        case Key::upgrade_skill4:
            handleSkillInput(context_, key, selected_robot_);
            break;
    }
}


void SelfHealState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    context_->io_->output_->drawFieldSelfHeal(selected_robot_, visable_tiles);
    context_->io_->info_out_->printTileInfo(context_->cursor_->getPosition(), visable_tiles);
    context_->io_->skill_out_->printSkills(selected_robot_, skill_num_);

    delete visable_tiles;
}


// TeleportationState

TeleportationState::TeleportationState(GameCycle *context, Robot *robot): GameplayState(context), selected_robot_(robot) {}


TeleportationState::~TeleportationState() {
    if (available_tiles_) {
        delete available_tiles_;
    }
}


void TeleportationState::onEnter() {
    for (size_t i = 0; i < selected_robot_->skills_.size(); i++) {
        if (selected_robot_->skills_[i]->getId() == SkillId::teleportation) {
            skill_num_ = i;
            skill_ = selected_robot_->skills_[skill_num_];
            break;
        }
    }

    Position robot_pos = context_->field_->getRobotPosition(selected_robot_);
    available_tiles_ = context_->field_->findAllTilesInRange(robot_pos, skill_->getRange(), true);
}


void TeleportationState::onExit() {
    delete available_tiles_;
    available_tiles_ = nullptr;
    context_->io_->skill_out_->clearSkills();
}


void TeleportationState::handleInput(Key key) {
    switch (key) {
        case Key::cancel:
            context_->changeState(new NormalState(context_));
            return;
            break;

        case Key::select: {
            Position cursor_pos = context_->cursor_->getPosition();
            if (available_tiles_->contains(cursor_pos)) {
                SkillTarget st;
                st.pos = {cursor_pos};
                skill_->use(&st);
                context_->changeState(new NormalState(context_));
                return;
            }
            break;
        }

        case Key::skill1:
        case Key::skill2:
        case Key::skill3:
        case Key::skill4:
        case Key::upgrade_skill1:
        case Key::upgrade_skill2:
        case Key::upgrade_skill3:
        case Key::upgrade_skill4:
            handleSkillInput(context_, key, selected_robot_);
            break;
    }
}


void TeleportationState::draw() {
    std::unordered_set<Position> *visable_tiles = context_->field_->findAllVisableTiles();

    std::unordered_map<Position, int> available_tiles_map;
    for (auto it = available_tiles_->begin(); it != available_tiles_->end(); it++) {
        available_tiles_map[*it] = skill_->getSkillCost();
    }

    context_->io_->output_->drawFieldMovement(&available_tiles_map, visable_tiles);
    context_->io_->info_out_->printMoveTileInfo(&available_tiles_map, context_->cursor_->getPosition(), selected_robot_->getAvailableAP(), visable_tiles);
    context_->io_->skill_out_->printSkills(selected_robot_, skill_num_);

    delete visable_tiles;
}
