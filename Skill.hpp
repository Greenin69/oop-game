#ifndef SKILL_HOG
#define SKILL_HOG

#include <unordered_set>
#include "Position.hpp"
#include "Robot.hpp"
#include "Field.hpp"


#define SK_MAX_LEVEL 3

#define SK_AOEHIT_DEF_COST 4
#define SK_AOEHIT_DEF_RANGE 1

#define SK_FARHIT_DEF_COST 4
#define SK_FARHIT_DEF_DM 1.0
#define SK_FARHIT_DEF_RANGE 7
#define SK_FARHIT_UPGRADE_DM 0.2

#define SK_SELFHEAL_DEF_COST 3
#define SK_SELFHEAL_DEF_HM 1.0
#define SK_SELFHEAL_UPGRADE_HM 0.2

#define SK_TP_DEF_COST 7
#define SK_TP_DEF_RANGE 7


enum class SkillId {
    aoe_hit,
    far_hit,
    self_heal,
    teleportation
};

union SkillTarget {
    Robot *robot;
    Position pos;
};


class Skill {
public:
    virtual ~Skill() {}

    virtual SkillId getId() const = 0;
    virtual Robot * getCaster() = 0;
    virtual int getSkillCost() = 0;
    virtual int getLevel() = 0;
    virtual int getRange() = 0;

    virtual void linkField(Field *field) = 0;
    virtual void upgrade() = 0;
    virtual void use(SkillTarget *target) = 0;
};


class AOEHit: public Skill {
private:
    const SkillId id_;
    Robot *caster_;
    Field *field_;

    int level_;
    int skill_cost_;
    int range_;

public:
    AOEHit(Robot *robot);
    SkillId getId() const override;
    Robot * getCaster() override;
    int getSkillCost() override;
    int getLevel() override;
    int getRange() override;

    void linkField(Field *field) override;
    void upgrade() override;
    void use([[maybe_unused]] SkillTarget *target) override;
};


class FarHit: public Skill {
private:
    const SkillId id_;
    Robot *caster_;
    Field *field_;

    int level_;
    int skill_cost_;
    float damage_mult_;
    int range_;

public:
    FarHit(Robot *robot);
    SkillId getId() const override;
    Robot * getCaster() override;
    int getSkillCost() override;
    int getLevel() override;
    int getRange() override;

    void linkField(Field *field) override;
    void upgrade() override;
    void use(SkillTarget *target) override;
};


class SelfHeal: public Skill {
private:
    const SkillId id_;
    Robot *caster_;

    int level_;
    int skill_cost_;
    float heal_mult_;

public:
    SelfHeal(Robot *robot);
    SkillId getId() const override;
    Robot * getCaster() override;
    int getSkillCost() override;
    int getLevel() override;
    int getRange() override;

    void linkField([[maybe_unused]] Field *field) override {}
    void upgrade() override;
    void use([[maybe_unused]] SkillTarget *target) override;
};


class Teleportation: public Skill {
private:
    const SkillId id_;
    Robot *caster_;
    Field *field_;

    int level_;
    int skill_cost_;
    int range_;

public:
    Teleportation(Robot *robot);
    SkillId getId() const override;
    Robot * getCaster() override;
    int getSkillCost() override;
    int getLevel() override;
    int getRange() override;

    void linkField(Field *field) override;
    void upgrade() override;
    void use(SkillTarget *target) override;
};

#endif
