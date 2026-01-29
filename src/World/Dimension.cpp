#include "Dimension.h"
#include "World.h"
#include "Overworld.h"

template<typename T>
Dimension<T>::Dimension(const World* world)
    : world(world)
    , manager(T(world->getSeed()))
{
}

template class Dimension<Overworld>;