#ifndef OUTPUTSYS_HOG
#define OUTPUTSYS_HOG

#include <string>
#include <unordered_set>

#include "../Field.hpp"
#include "../Tile.hpp"
#include "../Cursor.hpp"

enum class HighlightType {
    none,
    move,
    attack
};

class OutputSys {
private:
    Field *field_;
    int field_height_;
    int field_width_;

    Cursor *field_cursor_;

    unsigned int frame_;
public:
    OutputSys(Field *field, Cursor *cursor);
    ~OutputSys();

    void drawFieldNormal();
    void drawFieldMovement(std::unordered_set<Tile*> *highlighted_tiles);
    void drawFieldAttack(std::unordered_set<Tile*> *highlighted_tiles);

private:
    void drawTile(char content, char o_frame, std::string fg_color, std::string bg_color);
    char getFrameChar(Position pos);

    void hideCursor();
    void showCursor();

    void saveCursorPosition();
    void restoreCursorPosition();

    void moveCursorUp(int n);
    void moveCursorDown(int n);
    void moveCursorToColumn(int n);
};

#endif
