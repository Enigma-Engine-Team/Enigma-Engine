#pragma once

#include "body.h"
#include "collision_parameters.h"
#include "physics/collider/collider.h"
#include "../utilities/macro.h"

struct CollisionManager;

class ENIGMA_API Physicalbody
{
public:
    Physicalbody(GameObject* go);
    void Destroy();

    //Physical body handle function
    void AddCollider(Collider* collider);
    void RemoveCollider(Collider* collider);
    float GetNumColliders() const { return static_cast<float>(colliders.size()); }

    bool IsActive() const;
    void Activate();
    void Deactivate();

    //Handle function for Rigidbody
    void SetLinearVelocity(Math::Vector3D& velocity);
    Math::Vector3D GetLinearVelocity();
    void SetAngularVelocity(const Math::Vector3D& velocity);
    Math::Vector3D GetAngularVelocity();
    void AddForce(const Math::Vector3D& force);
    void SetMotionType(MotionType mt);
    MotionType GetMotionType() const { return motionType; }
    bool IsTrigger();
    void SetTrigger(bool trigger);
    float GetMass() const;
    void SetMass(float mass);
    float GetGravityFactor() const;
    void SetGravityFactor(float _gravity) const;

    void UpdateObjectTransform(float alpha) const;
    void UpdatePhysicsTransform();
    void SetPhysicsPosition(Math::Vector3D positionAfterPhysics);
    void SetPhysicsRotation(Math::Quaternion rotationAfterPhysics);

    Body* GetBody() const { return body; }
    void AddBody(Body* _body);
    void RemoveBody(const Body* _body);
    void Rebuild();
    bool RegisterBodyToPhysics();

    CollisionManager* collisionManager;
    GameObject* gameObject;

private:
    Transform BuildBodyTransform(GameObject* go);
    void UpdateWorldTransform(GameObject* go);
    void ResetInterpolation(const Math::Vector3D& pos, const Math::Quaternion& rot);
    void SetActualParameters();
    JPH::ShapeRefC CreateCompound(const std::vector<Collider*> &coll);

    std::vector<Collider*> colliders;

    Math::Vector3D physicsPosition;
    Math::Vector3D previousPhysicsPosition;
    Math::Quaternion physicsRotation;
    Math::Quaternion previousPhysicsRotation;
    MotionType motionType;
    Layers layer;
    Body* body;
};
