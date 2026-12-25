#include <stdexcept>
#include <queue>

#include "Field.hpp"


Field::Field(int width, int height): width_(width), height_(height) {
    if (height_ < 15 || width_ < 15) {
        throw std::range_error("Minimal size of field: 10x10");
    }
    if (height_ > 35 || width_ > 50) {
        throw std::range_error("Maximal size of field: 50x35");
    }

    field_ = new Tile*[height_];
    for (int i = 0; i < height_; i++) {
        field_[i] = new Tile[width_];
    }
}


Field::~Field() {
    for (int i = 0; i < height_; i++) {
        delete[] field_[i];
    }
    delete[] field_;
}


int Field::getHeight() {
    return height_;
}


int Field::getWidth() {
    return width_;
}


Tile * Field::getTile(Position pos) {
    if (pos.x >= 0 && pos.x < width_ && pos.y >= 0 && pos.y < height_) {
        return &(field_[pos.y][pos.x]);
    }
    return nullptr;
}


Tile * Field::getTile(int x, int y) {
    if (x >= 0 && x < width_ && y >= 0 && y < height_) {
        return &(field_[y][x]);
    }
    return nullptr;
}

void Field::spawnRobot(Robot *robot, Position pos) {
    Tile *tile = getTile(pos);
    if (tile) {
        tile->setStandingRobot(robot);
        robots_on_field_[robot] = pos;
        robot->linkSkillsToField(this);
    }
}


void Field::removeRobot(Robot *robot) {
    if (!robot) return;

    Position pos = getRobotPosition(robot);
    if (pos.x != -1) {
        Tile *tile = getTile(pos);
        tile->setStandingRobot(nullptr);
        robots_on_field_.erase(robot);
    }
}


Position Field::getRobotPosition(Robot *robot) {
    auto search = robots_on_field_.find(robot);
    if (search != robots_on_field_.end()) {
        return search->second;
    }
    return Position{-1, -1};
}


void Field::moveRobot(Robot *robot, Position to, int move_cost, bool teleportation) {
    if (!teleportation && robot->haveStatus(StatusId::slowdown)) {
        return;
    }

    Tile *from_tile = getTile(getRobotPosition(robot));
    Tile *to_tile = getTile(to);

    if (from_tile && to_tile) {
        from_tile->setStandingRobot(nullptr);
        to_tile->setStandingRobot(robot);

        robots_on_field_[robot] = to;

        for (size_t i = 0; i < to_tile->statuses_.size(); i++) {
            robot->applyStatus(to_tile->statuses_[i]());
        }

        robot->spendAP(move_cost);
    }
}


void Field::robotAttack(Robot *attacker, Robot *victim) {
    if (!attacker || !victim) return;

    attacker->attack(victim);
    if (victim->isDead()) {
        victim->giveEXP(attacker);
        removeRobot(victim);
    }
}


void Field::robotHeal(Robot *healer, Robot *patient) {
    if (!healer || !patient) return;

    healer->heal(patient);
}


void Field::restoreRobotsAP() {
    std::vector <Robot*> to_remove;

    for (auto iter = robots_on_field_.begin(); iter != robots_on_field_.end(); iter++) {
        Robot *robot = iter->first;
        robot->endTurn();
        if (robot->isDead()) {
            to_remove.push_back(robot);
        }
    }

    for (size_t i = 0; i < to_remove.size(); i++) {
        removeRobot(to_remove[i]);
    }
}


std::unordered_map<Position, int> * Field::findValidMoves(Robot *robot) {
    if (!robot) return nullptr;

    std::unordered_map<Position, int> *valid_moves = new std::unordered_map<Position, int>;

    int robot_ap = robot->getAvailableAP();
    Position start_pos = getRobotPosition(robot);

    std::queue<Position> queue;
    queue.push(start_pos);

    (*valid_moves)[start_pos] = 0;

    int dx[] = {1, -1, 0, 0};
    int dy[] = {0, 0, 1, -1};

    while (!queue.empty()) {
        Position curent = queue.front();
        queue.pop();
        int curent_cost = (*valid_moves)[curent];

        for (int i = 0; i < 4; i++) {
            Position next = {curent.x + dx[i], curent.y + dy[i]};
            if (next.x < 0 || next.x >= width_ || next.y < 0 || next.y >= height_) {
                continue;
            }

            Tile *next_tile = getTile(next);
            if (next_tile->getStandingRobot() || next_tile->getAPCost() == 0) {
                continue;
            }

            int next_cost = curent_cost + next_tile->getAPCost();
            if (next_cost > robot_ap) {
                continue;
            }

            auto search = valid_moves->find(next);
            if (search == valid_moves->end() || next_cost < (*valid_moves)[next]) {
                (*valid_moves)[next] = next_cost;
                queue.push(next);
            }
        }
    }
    return valid_moves;
}


// struct-helper for findAllTilesInRange
struct PosRange {
    Position pos;
    int range;

    bool operator== (const PosRange &other) const {
        return pos == other.pos && range == other.range;
    }
};

template<>
struct std::hash<PosRange> {
    std::size_t operator() (const PosRange &pr) const noexcept {
        std::size_t h1 = std::hash<Position>{}(pr.pos);
        std::size_t h2 = std::hash<int>{}(pr.range);
        return h1 ^ (h2 << 1);
    }
};


std::unordered_set<Position> * Field::findAllTilesInRange(Position pos, int range, bool move_tiles) {
    std::unordered_set<Position> *tiles_in_range = new std::unordered_set<Position>;

    std::queue<PosRange> queue;
    queue.push(PosRange{pos, 0});

    tiles_in_range->insert(pos);

    int dx[] = {1, -1, 0, 0};
    int dy[] = {0, 0, 1, -1};

    while (!queue.empty()) {
        PosRange current = queue.front();
        queue.pop();
        Position cur_pos = current.pos;

        for (int i = 0; i < 4; i++) {
            Position next_pos = {cur_pos.x + dx[i], cur_pos.y + dy[i]};
            if (next_pos.x < 0 || next_pos.x >= width_ || next_pos.y < 0 || next_pos.y >= height_) {
                continue;
            }

            if (move_tiles) {
                Tile *next_tile = getTile(next_pos);
                if (next_tile->getStandingRobot() || next_tile->getAPCost() == 0) {
                    continue;
                }
            }

            int next_range = current.range + 1;
            if (next_range > range) {
                continue;
            }

            if (!tiles_in_range->contains(next_pos)) {
                tiles_in_range->insert(next_pos);
                queue.push(PosRange{next_pos, next_range});
            }
        }
    }
    return tiles_in_range;
}


std::unordered_set<Position> * Field::findAllVisableTiles() {
    std::unordered_set<Position> *visable_tiles = new std::unordered_set<Position>;

    std::vector<Affiliation> affs = {Affiliation::player, Affiliation::ally};
    std::vector<Robot*> *ally_robots = getVectorOfRobots(&affs);

    for (size_t i = 0; i < ally_robots->size(); i++) {
        Robot *robot = (*ally_robots)[i];
        std::unordered_set<Position> *robot_visable_tiles =
            findAllTilesInRange(getRobotPosition(robot), robot->getVisualRange());
        visable_tiles->merge(*robot_visable_tiles);
        delete robot_visable_tiles;
    }
    return visable_tiles;
}


std::vector<Robot*> * Field::getVectorOfRobots(std::vector<Affiliation> *affs) {
    std::vector<Robot*> *robots = new std::vector<Robot*>;

    for (auto it = robots_on_field_.begin(); it != robots_on_field_.end(); it++) {
        Robot *robot = it->first;

        for (size_t i = 0; i < affs->size(); i++) {
            if (robot->getAffiliation() == (*affs)[i]) {
                robots->push_back(robot);
            }
        }
    }

    return robots;
}

