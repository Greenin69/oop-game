#ifndef STATUSCREATOR_HOG
#define STATUSCREATOR_HOG

#include <random>
#include "Status.hpp"

class StatusCreator {
private:
    StatusId id_;
    int value_;

public:
    StatusCreator(StatusId id, int val = 0): id_(id), value_(val) {}

    StatusId getStatusId() {
        return id_;
    }

    Status * operator() () {
        switch (id_) {
            case StatusId::none:
                return nullptr;
                break;
            case StatusId::slowdown:
                return new Slowdown();
                break;
            case StatusId::overload:
                return new Overload();
                break;
            case StatusId::burn: {
                if (!value_) {
                    std::random_device rd;
                    std::mt19937 rng(rd());
                    std::uniform_int_distribution<std::mt19937::result_type> dist(1, 3);

                    return new Burn(dist(rng));
                }

                return new Burn(value_);
                break;
            }
            case StatusId::shield: {
                if (!value_) {
                    std::random_device rd;
                    std::mt19937 rng(rd());
                    std::uniform_int_distribution<std::mt19937::result_type> dist(1, 10);

                    return new Shield(dist(rng));
                }

                return new Shield(value_);
                break;
            }
        }
        return nullptr;
    }
};


#endif
