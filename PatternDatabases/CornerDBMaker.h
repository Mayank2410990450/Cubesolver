#ifndef RUBIKS_CUBE_SOLVER_CORNERDBMAKER_H
#define RUBIKS_CUBE_SOLVER_CORNERDBMAKER_H

#include "CornerPatternDatabase.h"
#include "../Model/RubiksCubeBitboard.h"
#include <string>

using namespace std;

/**
 * Generates the Corner Pattern Database via BFS from the solved cube state
 * up to depth 8 (or configured limit) and writes it to disk.
 */
class CornerDBMaker {
private:
    string fileName;
    CornerPatternDatabase cornerDB;

public:
    explicit CornerDBMaker(string _fileName);
    CornerDBMaker(string _fileName, uint8_t init_val);

    bool bfsAndStore(int maxDepth = 8);
};

#endif // RUBIKS_CUBE_SOLVER_CORNERDBMAKER_H
