#include "CornerDBMaker.h"
#include <queue>
#include <iostream>

CornerDBMaker::CornerDBMaker(string _fileName)
    : fileName(move(_fileName)) {}

CornerDBMaker::CornerDBMaker(string _fileName, uint8_t init_val)
    : fileName(move(_fileName)), cornerDB(init_val) {}

bool CornerDBMaker::bfsAndStore(int maxDepth) {
    RubiksCubeBitboard cube;
    queue<RubiksCubeBitboard> q;
    q.push(cube);
    cornerDB.setNumMoves(cube, 0);

    int curr_depth = 0;
    while (!q.empty()) {
        int n = static_cast<int>(q.size());
        curr_depth++;
        if (curr_depth > maxDepth) break;

        for (int counter = 0; counter < n; counter++) {
            RubiksCubeBitboard node = q.front();
            q.pop();

            for (int i = 0; i < 18; i++) {
                auto curr_move = RubiksCube::MOVE(i);
                node.move(curr_move);

                if (static_cast<int>(cornerDB.getNumMoves(node)) > curr_depth) {
                    cornerDB.setNumMoves(node, static_cast<uint8_t>(curr_depth));
                    q.push(node);
                }

                node.invert(curr_move);
            }
        }
    }

    cornerDB.toFile(fileName);
    return true;
}
