#ifndef __ENTITY_LIVING_BASE_H__
#define __ENTITY_LIVING_BASE_H__

#include "Entity.h"
#include <cstdint>

/*
    Minecraft 1.6.2 style EntityLivingBase
    Base for all living entities (players, mobs)
*/

class EntityLivingBase : public Entity
{
public:
    float health;
    float maxHealth;

    int hurtTime;
    int maxHurtTime;
    int deathTime;

    bool dead;

    int attackTime;
    float lastDamage;
    
    bool isJumping;
    float moveStrafing;
    float moveForward;

    int swingProgressInt;
    bool isSwingInProgress;

    int idleTime;

public:
    EntityLivingBase();
    virtual ~EntityLivingBase();

    virtual void tick() override;
    virtual void onUpdate() override;

    virtual bool isAlive() const;
    virtual void setHealth(float hp);
    virtual void heal(float amount);
    virtual bool attackEntityFrom(float amount);
    virtual void onDeath();

    virtual void jump() override;
    virtual void knockBack(float strength, double xRatio, double zRatio);

    void swingItem();
};

#endif