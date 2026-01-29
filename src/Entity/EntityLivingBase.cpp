#include "EntityLivingBase.h"
#include "Log/Logger.h"
#include <cmath>

EntityLivingBase::EntityLivingBase()
    : Entity()
{
    maxHealth = 20.0f;
    health = maxHealth;

    hurtTime = 0;
    maxHurtTime = 10;
    deathTime = 0;
    dead = false;

    attackTime = 0;
    lastDamage = 0.0f;

    isJumping = false;
    moveStrafing = 0.0f;
    moveForward = 0.0f;

    swingProgressInt = 0;
    isSwingInProgress = false;

    idleTime = 0;

    LogDebug("EntityLivingBase created id=%d", entityId);
}

EntityLivingBase::~EntityLivingBase()
{
}

void EntityLivingBase::tick()
{
    if (dead)
    {
        deathTime++;
        return;
    }

    if (hurtTime > 0)
        hurtTime--;

    if (attackTime > 0)
        attackTime--;

    if (isSwingInProgress)
    {
        swingProgressInt++;
        if (swingProgressInt >= 6)
        {
            swingProgressInt = 0;
            isSwingInProgress = false;
        }
    }

    // Movement input (MC-style)
    moveFlying(moveStrafing, moveForward, onGround ? 0.1f : 0.02f);

    if (isJumping)
        jump();

    Entity::tick();
}

void EntityLivingBase::onUpdate()
{
    idleTime++;
}

bool EntityLivingBase::isAlive() const
{
    return !dead && health > 0.0f;
}

void EntityLivingBase::setHealth(float hp)
{
    health = hp;
    if (health > maxHealth)
        health = maxHealth;

    if (health <= 0.0f)
        onDeath();
}

void EntityLivingBase::heal(float amount)
{
    if (!isAlive())
        return;

    setHealth(health + amount);
}

bool EntityLivingBase::attackEntityFrom(float amount)
{
    if (!isAlive())
        return false;

    lastDamage = amount;
    health -= amount;

    hurtTime = maxHurtTime;

    if (health <= 0.0f)
    {
        onDeath();
    }

    return true;
}

void EntityLivingBase::onDeath()
{
    if (dead)
        return;

    dead = true;
    deathTime = 0;

    LogInfo("EntityLivingBase %d died", entityId);
}

void EntityLivingBase::jump()
{
    if (onGround)
    {
        motion.y = 0.42;
        onGround = false;
        velDirty = true;
    }
}

void EntityLivingBase::knockBack(float strength, double xRatio, double zRatio)
{
    float f = std::sqrt(xRatio * xRatio + zRatio * zRatio);
    if (f <= 0.0f)
        return;

    motion.x /= 2.0;
    motion.z /= 2.0;

    motion.x -= xRatio / f * strength;
    motion.z -= zRatio / f * strength;
    motion.y += 0.4;

    velDirty = true;
}

void EntityLivingBase::swingItem()
{
    if (!isSwingInProgress)
    {
        isSwingInProgress = true;
        swingProgressInt = 0;
    }
}