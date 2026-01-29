#include "Chunk.h"
#include <cstring>

static inline int IDX(int x, int y, int z)
{
    return (x * Chunk::HEIGHT + y) * Chunk::SIZE + z;
}

Chunk::Chunk(int x, int z) : cx(x), cz(z)
{
    std::memset(blocks, 0, sizeof(blocks));
}

uint8_t Chunk::getBlock(int x, int y, int z) const
{
    return blocks[IDX(x, y, z)];
}

void Chunk::setBlock(int x, int y, int z, uint8_t id)
{
    blocks[IDX(x, y, z)] = id;
}