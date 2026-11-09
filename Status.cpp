#include "Status.hpp"


// Slowdown

Slowdown::Slowdown(): id_(StatusId::slowdown), owner_(nullptr) {
    duration_ = 1;
}


StatusId Slowdown::getId() const {
    return id_;
}


void Slowdown::apply(Robot *target) {
    if (!target) return;

    owner_ = target;

    Slowdown *status = static_cast<Slowdown*>(target->getStatus(id_));
    if (status) {
        increaseDuration(status->getDuration());
        status->remove();
    }
    owner_->statuses_.push_back(this);
}


void Slowdown::remove() {
    if (!owner_) return;

    std::vector<Status*>::iterator it;
    for (it = owner_->statuses_.begin(); it != owner_->statuses_.end(); it++) {
        if ((*it)->getId() == id_) {
            break;
        }
    }

    Status *status = *it;
    owner_->statuses_.erase(it);
    delete status;
}


int Slowdown::getDuration() {
    return duration_;
}


void Slowdown::decreaseDuration(int n) {
    if (n >= 1) {
        duration_ -= n;
    }

    if (duration_ <= 0) {
        remove();
    }
}


void Slowdown::increaseDuration(int n) {
    if (n >= 1) {
        duration_ += n;
    }
}


void Slowdown::endTurnAction() {
    decreaseDuration(1);
}


// Overload

Overload::Overload(): id_(StatusId::overload), owner_(nullptr) {}


StatusId Overload::getId() const {
    return id_;
}


void Overload::apply(Robot *target) {
    if (!target) return;

    owner_ = target;

    Status *status = target->getStatus(id_);
    if (!status) {
        owner_->statuses_.push_back(this);
    }
    else {
        delete this;  // yapii suicide
    }
}


void Overload::remove() {
    if (!owner_) return;

    std::vector<Status*>::iterator it;
    for (it = owner_->statuses_.begin(); it != owner_->statuses_.end(); it++) {
        if ((*it)->getId() == id_) {
            break;
        }
    }

    Status *status = *it;
    owner_->statuses_.erase(it);
    delete status;
}


// Burn

Burn::Burn(int duration): id_(StatusId::burn), owner_(nullptr) {
    duration_ = duration;
    damage_ = 5;
}


StatusId Burn::getId() const {
    return id_;
}


void Burn::apply(Robot *target) {
    if (!target) return;

    owner_ = target;

    Burn *status = static_cast<Burn*>(target->getStatus(id_));
    if (status) {
        increaseDuration(status->getDuration());
        status->remove();
    }
    owner_->statuses_.push_back(this);
}


void Burn::remove() {
    if (!owner_) return;

    std::vector<Status*>::iterator it;
    for (it = owner_->statuses_.begin(); it != owner_->statuses_.end(); it++) {
        if ((*it)->getId() == id_) {
            break;
        }
    }

    Status *status = *it;
    owner_->statuses_.erase(it);
    delete status;
}


int Burn::getDuration() {
    return duration_;
}


void Burn::decreaseDuration(int n) {
    if (n >= 1) {
        duration_ -= n;
    }

    if (duration_ <= 0) {
        remove();
    }
}


void Burn::increaseDuration(int n) {
    if (n >= 1) {
        duration_ += n;
    }
}


void Burn::endTurnAction() {
    owner_->recieveDamage(damage_);
    decreaseDuration(1);
}

int Burn::getDamage() {
    return damage_;
}

// Shield

Shield::Shield(int hp): id_(StatusId::shield), owner_(nullptr) {
    hp_ = hp;
}


StatusId Shield::getId() const {
    return id_;
}


void Shield::apply(Robot *target) {
    if (!target) return;

    owner_ = target;

    Shield *status = static_cast<Shield*>(target->getStatus(id_));
    if (status) {
        increaseHP(status->getHP());
        status->remove();
    }
    owner_->statuses_.push_back(this);
}


void Shield::remove() {
    if (!owner_) return;

    std::vector<Status*>::iterator it;
    for (it = owner_->statuses_.begin(); it != owner_->statuses_.end(); it++) {
        if ((*it)->getId() == id_) {
            break;
        }
    }

    Status *status = *it;
    owner_->statuses_.erase(it);
    delete status;
}


int Shield::getHP() {
    return hp_;
}


void Shield::decreaseHP(int n) {
    if (n >= 1) {
        hp_ -= n;
    }

    if (hp_ <= 0) {
        remove();
    }
}


void Shield::increaseHP(int n) {
    if (n >= 1) {
        hp_ += n;
    }
}
