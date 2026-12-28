#ifndef RUBIKS_CUBE_SOLVER_DFSSOLVER_H
#define RUBIKS_CUBE_SOLVER_DFSSOLVER_H

#include "../Model/RubiksCube.h"
#include <vector>

/**
 * Depth-First Search (DFS) solver with configurable max depth bound.
 * Uses move pruning (skips consecutive moves on the same face) to cut
 * the branching factor from 18 to 15.
 */
template<typename T, typename H>
class DFSSolver {
private:
    vector<RubiksCube::MOVE> moves;
    int max_search_depth;

    bool dfs(int dep, int lastFace) {
        if (rubiksCube.isSolved()) return true;
        if (dep > max_search_depth) return false;

        for (int i = 0; i < 18; i++) {
            int face = i / 3;
            if (face == lastFace) continue;

            auto curMove = RubiksCube::MOVE(i);
            rubiksCube.move(curMove);
            moves.push_back(curMove);

            if (dfs(dep + 1, face)) return true;

            moves.pop_back();
            rubiksCube.invert(curMove);
        }
        return false;
    }

public:
    T rubiksCube;

    DFSSolver(T _rubiksCube, int _max_search_depth = 8) {
        rubiksCube = _rubiksCube;
        max_search_depth = _max_search_depth;
    }

    vector<RubiksCube::MOVE> solve() {
        moves.clear();
        dfs(1, -1);
        return moves;
    }
};

#endif // RUBIKS_CUBE_SOLVER_DFSSOLVER_H
