#ifndef RUBIKS_CUBE_SOLVER_CORNERPATTERNDATABASE_H
#define RUBIKS_CUBE_SOLVER_CORNERPATTERNDATABASE_H

#include "../Model/RubiksCube.h"
#include "PatternDatabase.h"
#include "PermutationIndexer.h"

/**
 * Corner Pattern Database indexing all 8! * 3^7 = 88,179,840 corner states.
 * Provides an admissible heuristic h(n) for Korf's IDA* algorithm.
 */
class CornerPatternDatabase : public PatternDatabase {
    typedef RubiksCube::FACE F;

    PermutationIndexer<8> permIndexer;

public:
    CornerPatternDatabase();
    explicit CornerPatternDatabase(uint8_t init_val);

    uint32_t getDatabaseIndex(const RubiksCube &cube) const override;
};

#endif // RUBIKS_CUBE_SOLVER_CORNERPATTERNDATABASE_H
