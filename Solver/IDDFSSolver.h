#ifndef RUBIKS_CUBE_SOLVER_IDDFSSOLVER_H
#define RUBIKS_CUBE_SOLVER_IDDFSSOLVER_H

#include "../Model/RubiksCube.h"
#include "DFSSolver.h"
#include <vector>

/**
 * Iterative Deepening Depth-First Search (IDDFS) solver.
 * Combines DFS's O(depth) memory usage with BFS's optimality guarantee
 * by iteratively running depth-limited DFS from depth 1 up to max_search_depth.
 */
template<typename T, typename H>
class IDDFSSolver {
private:
    int max_search_depth;
    vector<RubiksCube::MOVE> moves;

public:
    T rubiksCube;

    IDDFSSolver(T _rubiksCube, int _max_search_depth = 7) {
        rubiksCube = _rubiksCube;
        max_search_depth = _max_search_depth;
    }

    vector<RubiksCube::MOVE> solve() {
        moves.clear();
        for (int i = 1; i <= max_search_depth; i++) {
            DFSSolver<T, H> dfsSolver(rubiksCube, i);
            moves = dfsSolver.solve();
            if (dfsSolver.rubiksCube.isSolved()) {
                rubiksCube = dfsSolver.rubiksCube;
                break;
            }
        }
        return moves;
    }
};

#endif // RUBIKS_CUBE_SOLVER_IDDFSSOLVER_H
