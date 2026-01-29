#ifndef __ENTITY_H__
#define __ENTITY_H__

#include <cstdint>
#include <atomic>
#include <cmath>
#include <string>
#include <list>
class World;
class Player;

struct Vec3
{
    double x, y, z;

    Vec3() : x(0), y(0), z(0) {}
    Vec3(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}

    inline Vec3 operator+(const Vec3& o) const { return Vec3(x+o.x, y+o.y, z+o.z); }
    inline Vec3 operator-(const Vec3& o) const { return Vec3(x-o.x, y-o.y, z-o.z); }
    inline Vec3 operator*(double s) const { return Vec3(x*s, y*s, z*s); }

    inline void set(double nx, double ny, double nz)
    {
        x = nx; y = ny; z = nz;
    }

    inline double lengthSq() const
    {
        return x*x + y*y + z*z;
    }
};

struct AABB
{
    double minX, minY, minZ;
    double maxX, maxY, maxZ;

    AABB() {}
    AABB(double a, double b, double c, double d, double e, double f)
        : minX(a), minY(b), minZ(c), maxX(d), maxY(e), maxZ(f) {}
};

class Entity
{
public:
    int32_t entityId;
    static std::atomic<int32_t> NEXT_ENTITY_ID;
    
    World* world;

    Vec3 position;
    Vec3 prevPosition;
    Vec3 motion;

    float yaw;
    float pitch;
    float prevYaw;
    float prevPitch;

    float width;
    float height;
    float stepHeight;

    bool onGround;
    bool noClip;
    bool isDead;
    bool velocityChanged;

    float fallDistance;
    int fireTicks;

    AABB boundingBox;

    int ticksExisted;

    bool posDirty;
    bool rotDirty;
    bool velDirty;
    

public:
    explicit Entity(/*World* world*/);
    virtual ~Entity();

    virtual void tick();
    virtual void onUpdate();

    void moveEntity(double dx, double dy, double dz);
    void moveFlying(float strafe, float forward, float friction);

    void addVelocity(double x, double y, double z);
    void setVelocity(double x, double y, double z);

    virtual void applyGravity();
    virtual void applyFriction();
    virtual void jump();

    virtual void kill();
    virtual bool canBeCollidedWith() const;

    void setPosition(double x, double y, double z);
    void setSize(float w, float h);
    void updateBoundingBox();

    double distanceSqTo(const Entity* e) const;
    double distanceSqTo(double x, double y, double z) const;

    bool isDirty() const;
    void clearDirty();

    virtual void writeSpawnPacket(Player* player);
    virtual void writeMovePacket(Player* player);
private:
    struct CollisionResult {
        Vec3 finalVelocity;
        bool collidedX;
        bool collidedY;
        bool collidedZ;
    };
    
    std::vector<AABB> getCollidingBoxes(const AABB& testBox);
    bool checkBlockCollision(int x, int y, int z);
    
public:
    bool isCollidedHorizontally;
    bool isCollidedVertically;
    bool isCollided;
};

#endif