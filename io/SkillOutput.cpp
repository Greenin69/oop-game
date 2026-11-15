#include <iostream>
#include <string>
#include "SkillOutput.hpp"
#include "esc_codes.hpp"

#define SOS_SKILL_WIDTH 11

SkillOutput::SkillOutput(Field *field, Cursor *cursor): OutputSys::OutputSys(field, cursor, false) {
    restoreCursorPosition();
    for (int i = 0; i < 3; i++) {
        std::cout << '\n';
    }
    moveCursorUp(3);
    saveCursorPosition();
}


void SkillOutput::printSkills(Robot *robot, int active_skill) {
    if (!robot) return;

    for (int i = 0; i < robot->skills_.size(); i++) {
        if (!robot->skills_[i]) {
            continue;
        }

        if (active_skill == i) {
            std::cout << TC_GREEN_BG;
        }

        moveCursorToColumn(SOS_SKILL_WIDTH * i);

        std::cout << "skill " << i+1 << "  ";
        moveCursorDown(1);
        moveCursorToColumn(SOS_SKILL_WIDTH * i);

        printSkillName(robot->skills_[i]->getId());
        moveCursorDown(1);
        moveCursorToColumn(SOS_SKILL_WIDTH * i);
        
        printSkillLevel(robot->skills_[i]->getLevel());

        std::cout << TC_DEFAULT_BG;
        printSeparator(i + 1);
        restoreCursorPosition();
    }
}


void SkillOutput::printSkillName(SkillId id) {
    std::string name;

    switch (id) {
        case SkillId::aoe_hit:
            name = "AOE hit  ";
            break;
        case SkillId::far_hit:
            name = "Far hit  ";
            break;
        case SkillId::self_heal:
            name = "Heal     ";
            break;
        case SkillId::teleportation:
            name = "Tp       ";
            break;
    }

    std::cout << name;
}


void SkillOutput::printSkillLevel(int lvl) {
    std::string skill_lvl = "";

    if (lvl == SK_MAX_LEVEL) {
        skill_lvl = "MAX";
    }
    else {
        skill_lvl =  static_cast<char>(lvl + '0');
        skill_lvl += "  ";
    }

    std::cout << "lvl: " << skill_lvl << " ";
}

void SkillOutput::printSeparator(int skill) {
    restoreCursorPosition();
    for (int i = 0; i < 3; i++) {
        moveCursorToColumn(SOS_SKILL_WIDTH * skill - 2);
        std::cout << "| ";
        moveCursorDown(1);
    }
}

void SkillOutput::clearSkills() {
    restoreCursorPosition();

    for (int i = 0; i < 3; i++) {
        eraseAfterCursor();
        moveCursorDown(1);
    }

    restoreCursorPosition();
}
