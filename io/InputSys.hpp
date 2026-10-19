#ifndef INPUTSYS_HOG
#define INPUTSYS_HOG


enum class Key {
    none,
    quit,

    up,
    down,
    left,
    right,

    cancel,
    select,
    turn_end
};


class InputSys {
public:
    Key readKey();
};

#endif
