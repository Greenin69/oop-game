#ifndef SKILL_HOG
#define SKILL_HOG


class Skill {
public:
    virtual void useSkill() = 0;
};


class AOEHit: public Skill {
private:
//    Robot *caster_;
    int skill_cost_;

public:
    void useSkill() override;
};


class FarHit: public Skill {
private:
//    Robot *caster_;
    int skill_cost_;

public:
    void useSkill() override;
};


class SelfHeal: public Skill {
private:
//    Robot *caster_;
    int skill_cost_;

public:
    void useSkill() override;
};


class Teleportation: public Skill {
private:
//    Robot *caster_;
    int skill_cost_;

public:
    void useSkill() override;
};

#endif
