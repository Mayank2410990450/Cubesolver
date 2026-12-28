#ifndef RUBIKS_CUBE_SOLVER_NIBBLEARRAY_H
#define RUBIKS_CUBE_SOLVER_NIBBLEARRAY_H

#include <cstdint>
#include <cstddef>
#include <vector>

using namespace std;

/**
 * Compact 4-bit packed array (two entries per byte) used to store pattern
 * database heuristic distances (0..15) in half the memory of a uint8_t array.
 */
class NibbleArray {
    size_t size;
    vector<uint8_t> arr;

public:
    NibbleArray(const size_t size, const uint8_t val = 0xFF);

    uint8_t get(const size_t pos) const;

    void set(const size_t pos, const uint8_t val);

    unsigned char *data();

    const unsigned char *data() const;

    size_t storageSize() const;

    void inflate(vector<uint8_t> &dest) const;

    void reset(const uint8_t val = 0xFF);
};

#endif // RUBIKS_CUBE_SOLVER_NIBBLEARRAY_H
