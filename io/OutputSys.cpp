
#include "esc_codes.hpp"

class OutputSys {
private:
    int field_width_;
    int field_height_;

    int line;
    int column;

}


OutputSys::hideCursor() {
    std::cout << TC_HIDEC;
}

OutputSys::showCursor() {
    std::cout << TC_SHOWC;
}
