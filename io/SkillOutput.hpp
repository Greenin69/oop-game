#ifndef SKILL_OUTPUT_HOG
#define SKILL_OUTPUT_HOG

#include "OutputSys.hpp"
#include "../Robot.hpp"
#include "../Skill.hpp"



class SkillOutput: public OutputSys {
public:
    SkillOutput(Field *field, Cursor *cursor);

    void printSkills(Robot *robot, int active_skill = -1);
    void printSkillName(SkillId id);
    void printSkillLevel(int lvl);

    void printSeparator(int skill);
    void clearSkills();
};


#endif
