#include "Entity.h"
//#include "World.h"
#include "Log/Logger.h"

std::atomic<int32_t> Entity::NEXT_ENTITY_ID {1};

Entity::Entity(/*World* w*/)
//    : world(w)
{
    entityId = NEXT_ENTITY_ID.fetch_add(1);

    position.set(0, 0, 0);
    prevPosition = position;
    motion.set(0, 0, 0);

    yaw = pitch = prevYaw = prevPitch = 0.0f;

    width = 0.6f;
    height = 1.8f;
    stepHeight = 0.5f;

    onGround = false;
    noClip = false;
    isDead = false;
    velocityChanged = false;

    fallDistance = 0.0f;
    fireTicks = 0;

    ticksExisted = 0;

    posDirty = rotDirty = velDirty = true;

    updateBoundingBox();
    

    LogDebug("Entity kreated id=%d", entityId);
}

Entity::~Entity()
{
    LogDebug("Entity distroyed id=%d", entityId);
}

void Entity::tick()
{
    if (isDead)
        return;

    ticksExisted++;

    prevPosition = position;
    prevYaw = yaw;
    prevPitch = pitch;

    onUpdate();

    applyGravity();

    //moveEntity(motion.x, motion.y, motion.z);

    applyFriction();

    if (fireTicks > 0)
        fireTicks--;
}

void Entity::onUpdate()
{
}

void Entity::moveEntity(double dx, double dy, double dz)
{
    if (noClip)
    {
        position.x += dx;
        position.y += dy;
        position.z += dz;
        posDirty = true;
        updateBoundingBox();
        return;
    }

    // Store original position
    Vec3 originalPos = position;
    
    // Apply movement
    position.x += dx;
    position.y += dy;
    position.z += dz;

    // Simple ground check (flat world at y=0)
    const double GROUND_LEVEL = 0.0;
    if (position.y < GROUND_LEVEL)
    {
        position.y = GROUND_LEVEL;
        motion.y = 0.0;
        onGround = true;
        fallDistance = 0.0f;
        isCollidedVertically = true;
    }
    else
    {
        onGround = (position.y == GROUND_LEVEL);
        isCollidedVertically = false;
        if (dy < 0.0)
        {
            fallDistance += (float)(-dy);
        }
    }

    // No horizontal collision yet (world has no blocks)
    isCollidedHorizontally = false;
    isCollided = isCollidedVertically;

    posDirty = true;
    updateBoundingBox();
}

// Helper to get collision boxes (placeholder for future)
std::vector<AABB> Entity::getCollidingBoxes(const AABB& testBox)
{
    std::vector<AABB> boxes;
    
    // TODO: When you add chunks/blocks, query them here
    // For now, return empty (no world collision)
    
    return boxes;
}

bool Entity::checkBlockCollision(int x, int y, int z)
{
    // TODO: Implement when you have a block system
    // For now, simple ground check
    if (y < 0) return true;  // Bedrock floor
    
    return false;
}


void Entity::moveFlying(float strafe, float forward, float friction)
{
    float mag = strafe * strafe + forward * forward;
    if (mag < 1.0E-4F)
        return;

    mag = std::sqrt(mag);
    mag = friction / mag;

    strafe *= mag;
    forward *= mag;

    float sinYaw = std::sin(yaw * 0.017453292F);
    float cosYaw = std::cos(yaw * 0.017453292F);

    motion.x += strafe * cosYaw - forward * sinYaw;
    motion.z += forward * cosYaw + strafe * sinYaw;

    velDirty = true;
}

void Entity::applyGravity()
{
    if (!onGround)
    {
        motion.y -= 0.08;
        motion.y *= 0.98;
    }
}

void Entity::applyFriction()
{
    motion.x *= 0.91;
    motion.z *= 0.91;

    if (onGround)
    {
        motion.x *= 0.6;
        motion.z *= 0.6;
    }
}

void Entity::jump()
{
    if (onGround)
    {
        motion.y = 0.42;
        onGround = false;
        velDirty = true;
    }
}

void Entity::addVelocity(double x, double y, double z)
{
    motion.x += x;
    motion.y += y;
    motion.z += z;
    velocityChanged = true;
    velDirty = true;
}

void Entity::setVelocity(double x, double y, double z)
{
    motion.set(x, y, z);
    velocityChanged = true;
    velDirty = true;
}

void Entity::setPosition(double x, double y, double z)
{
    position.set(x, y, z);
    posDirty = true;
    updateBoundingBox();
}

void Entity::setSize(float w, float h)
{
    width = w;
    height = h;
    updateBoundingBox();
}

void Entity::updateBoundingBox()
{
    double hw = width / 2.0;

    boundingBox.minX = position.x - hw;
    boundingBox.minY = position.y;
    boundingBox.minZ = position.z - hw;

    boundingBox.maxX = position.x + hw;
    boundingBox.maxY = position.y + height;
    boundingBox.maxZ = position.z + hw;
}

bool Entity::canBeCollidedWith() const
{
    return !isDead;
}

void Entity::kill()
{
    isDead = true;
}

double Entity::distanceSqTo(const Entity* e) const
{
    return distanceSqTo(e->position.x, e->position.y, e->position.z);
}

double Entity::distanceSqTo(double x, double y, double z) const
{
    double dx = position.x - x;
    double dy = position.y - y;
    double dz = position.z - z;
    return dx*dx + dy*dy + dz*dz;
}

bool Entity::isDirty() const
{
    return posDirty || rotDirty || velDirty;
}

void Entity::clearDirty()
{
    posDirty = rotDirty = velDirty = false;
}

void Entity::writeSpawnPacket(Player*)
{
    LogDebug("Spaaaawn entity id=%d", entityId);
}

void Entity::writeMovePacket(Player*)
{
    if (!isDirty())
        return;

    LogDebug("Muve entity id=%d", entityId);
    clearDirty();
}