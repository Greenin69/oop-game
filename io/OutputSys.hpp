#ifndef OUTPUTSYS_HOG
#define OUTPUTSYS_HOG

#include <string>
#include <unordered_set>
#include <unordered_map>

#include "../Position.hpp"
#include "../Field.hpp"
#include "../Tile.hpp"
#include "../Cursor.hpp"


class OutputSys {
protected:
    Field *field_;
    int field_height_;
    int field_width_;

    Cursor *field_cursor_;

    std::unordered_set<Position> known_impassable_tiles;

public:
    OutputSys(Field *field, Cursor *cursor, bool reserve_lines = true);
    ~OutputSys();

    void drawFieldNormal(std::unordered_set<Position> *visable_tiles);
    void drawFieldHighlight(std::unordered_set<Position> *visable_tiles, bool enemies, bool impassables, bool statuses);

    void drawFieldMovement(std::unordered_map<Position, int> *highlighted_tiles, std::unordered_set<Position> *visable_tiles);
    void drawFieldAttack(std::unordered_set<Position> *highlighted_tiles, std::unordered_set<Position> *visable_tiles, bool highlight_allies = true);
    void drawFieldSelfHeal(Robot *selected_robot, std::unordered_set<Position> *visable_tiles);

    void updateTurnCounter(int turn);

private:
    void drawTile(char content, char o_frame, std::string fg_color, std::string bg_color);
    char getFrameChar(Position pos);
    bool printIfUnseenTile(std::unordered_set<Position> *visable_tiles, Position tile_pos, char frame);

    void hideCursor();
    void showCursor();

protected:
    void saveCursorPosition();
    void restoreCursorPosition();

    void moveCursorUp(int n);
    void moveCursorDown(int n);
    void moveCursorToColumn(int n);

    void eraseAfterCursor();
};

#endif
