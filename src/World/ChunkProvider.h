#pragma once
#include "Chunk.h"
#include "Seed.h"

class ChunkProvider
{
public:
    virtual ~ChunkProvider() = default;

    virtual Chunk generateChunk(int cx, int cz) = 0;
};