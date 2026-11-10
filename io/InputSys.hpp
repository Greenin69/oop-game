#ifndef INPUTSYS_HOG
#define INPUTSYS_HOG


enum class Key {
    none,
    quit,

    up,
    down,
    left,
    right,

    skill1,
    skill2,
    skill3,
    skill4,

    upgrade_skill1,
    upgrade_skill2,
    upgrade_skill3,
    upgrade_skill4,

    view,
    cancel,
    select,
    turn_end
};


class InputSys {
public:
    Key readKey();
};

#endif
