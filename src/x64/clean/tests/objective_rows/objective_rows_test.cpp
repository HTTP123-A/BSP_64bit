// objective_rows_test.cpp - runs own/menu/objective_rows.h on the cases that run.py writes to stdin, one a line, and prints the answers; run.py
// judges them.  objective_rows_test [name of a plant]
//   P line top height listsBelowTop n h1 .. hn m h1 .. hm    pause menu    -> changes top height
//   R text line                                              result page   -> height of the row
//   G gap more groups                                                      -> gap
#define OBJECTIVE_ROWS_PLANTS
#include "../../own/menu/objective_rows.h"
#include <cstdio>
#include <cstring>

static const char* thePlant = "";
bool objective_rows::planted(const char* name) { return std::strcmp(name, thePlant) == 0; }

int main(int count, char** words) {
    namespace rules = objective_rows;
    if (count > 1) thePlant = words[1];
    char kind;
    while (std::scanf(" %c", &kind) == 1) {
        if (kind == 'P') {
            float line, top, height, lists, heights[2][8];
            int rows[2];
            if (std::scanf("%f %f %f %f", &line, &top, &height, &lists) != 4) return 2;
            for (int k = 0; k < 2; ++k) {
                if (std::scanf("%d", &rows[k]) != 1 || rows[k] > 8) return 2;
                for (int i = 0; i < rows[k]; ++i) if (std::scanf("%f", &heights[k][i]) != 1) return 2;
            }
            const rules::PauseFrame f = rules::pauseFrame({heights[0], rows[0]}, {heights[1], rows[1]}, line, top, height, lists);
            std::printf("%d %.9g %.9g\n", f.changes, static_cast<double>(f.top), static_cast<double>(f.height));
        } else if (kind == 'R') {
            float text, line;
            if (std::scanf("%f %f", &text, &line) != 2) return 2;
            std::printf("%.9g\n", static_cast<double>(rules::scoreRowHeight(text, line)));
        } else if (kind == 'G') {
            float gap, more;
            int groups;
            if (std::scanf("%f %f %d", &gap, &more, &groups) != 3) return 2;
            std::printf("%.9g\n", static_cast<double>(rules::scoreGap(gap, more, groups)));
        } else return 2;
    }
}
