#pragma once
#include "Chunk.h"


template<typename T>
class ChunkManager {
public:
    explicit ChunkManager(T provider)
        : m_provider(provider) {
    }

    Chunk generateChunk(int cx, int cz) {
        return m_provider.generateChunk(cx, cz);
    }

private:
    T m_provider;
};