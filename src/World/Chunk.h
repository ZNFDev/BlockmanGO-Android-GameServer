#pragma once
#include <cstdint>

class Chunk
{
public:
    static constexpr int SIZE = 16;
    static constexpr int HEIGHT = 128;

    Chunk(int cx, int cz);

    uint8_t getBlock(int x, int y, int z) const;
    void setBlock(int x, int y, int z, uint8_t id);

    int cx, cz;

private:
    uint8_t blocks[SIZE * HEIGHT * SIZE];
};