#ifndef RUBIKS_CUBE_SOLVER_BFSSOLVER_H
#define RUBIKS_CUBE_SOLVER_BFSSOLVER_H

#include "../Model/RubiksCube.h"
#include <queue>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cassert>

/**
 * Breadth-First Search (BFS) solver guaranteeing shortest move sequence.
 * Uses std::queue for level-order traversal and std::unordered_map to track
 * visited states and reconstruct the solution path.
 */
template<typename T, typename H>
class BFSSolver {
private:
    vector<RubiksCube::MOVE> moves;
    unordered_map<T, bool, H> visited;
    unordered_map<T, RubiksCube::MOVE, H> move_done;

    T bfs() {
        queue<T> q;
        q.push(rubiksCube);
        visited[rubiksCube] = true;

        while (!q.empty()) {
            T node = q.front();
            q.pop();

            if (node.isSolved()) {
                return node;
            }

            for (int i = 0; i < 18; i++) {
                auto curr_move = RubiksCube::MOVE(i);
                node.move(curr_move);

                if (!visited[node]) {
                    visited[node] = true;
                    move_done[node] = curr_move;
                    q.push(node);
                }

                node.invert(curr_move);
            }
        }
        return rubiksCube;
    }

public:
    T rubiksCube;

    explicit BFSSolver(T _rubiksCube) {
        rubiksCube = _rubiksCube;
    }

    vector<RubiksCube::MOVE> solve() {
        moves.clear();
        visited.clear();
        move_done.clear();

        T solved_cube = bfs();
        if (!solved_cube.isSolved()) return moves;

        T curr_cube = solved_cube;
        while (!(curr_cube == rubiksCube)) {
            RubiksCube::MOVE curr_move = move_done[curr_cube];
            moves.push_back(curr_move);
            curr_cube.invert(curr_move);
        }

        rubiksCube = solved_cube;
        reverse(moves.begin(), moves.end());
        return moves;
    }
};

#endif // RUBIKS_CUBE_SOLVER_BFSSOLVER_H
