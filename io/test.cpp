#include <iostream>

#include "esc_codes.h"

int main() {
//    for (int i = 0; i < 10; i++) {
//        std::cout << C_NEXTCOL;
//    }
    int ten = 10;
    std::cout << C_COLUMN(ten) << "Hello\n";
    return 0;
}
