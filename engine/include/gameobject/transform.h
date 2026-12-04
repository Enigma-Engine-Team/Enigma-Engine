#pragma once

#include "emath/emath.h"
#include "../utilities/macro.h"
#include "rttr/registration_friend.h"

class GameObject;

enum class ETransformChanged
{
	None = 0,
	Position = 1 << 1,
	Rotation = 1 << 2,
	Scale = 1 << 3,
};

class ENIGMA_API Transform
{
public:
	enum class ETransformSync { Move, Teleport, TeleportResetVelocity };

	Transform() = default;
	void SetTransform(Math::Vector3D pos, Math::Quaternion rot, Math::Vector3D scale);
	void SetTransform(Math::Vector3D pos, Math::Vector3D rot, Math::Vector3D scale);

	void SetLocalPosition(Math::Vector3D localPos, ETransformSync sync = ETransformSync::Move);
	void SetLocalRotation(Math::Quaternion localRot);
	void SetLocalRotationToEuler(Math::Vector3D localRot);
	void SetLocalScale(Math::Vector3D locScale);

	void SetWorldPosition(Math::Vector3D worldPos);
	void SetWorldRotation(Math::Quaternion worldRot);
	//To modify the world scale, we need to modify the local scale based on the parent's world scale
	void SetWorldScale(Math::Vector3D wScale);

	Math::Vector3D GetLocalPosition() const { return localPosition; }
	Math::Quaternion GetLocalRotation() const { return localRotation; }
	Math::Vector3D GetLocalRotationToEuler() const { return localRotation.ToEuler(); }
	Math::Vector3D GetLocalScale() const { return localScale; }

	Math::Vector3D GetWorldPosition() const { return worldPosition; }
	Math::Quaternion GetWorldRotation() const { return worldRotation; }
	Math::Vector3D GetWorldScale() const { return worldScale; }

	Math::Matrix4x4 GetLocalMatrix() const { return local; }
	Math::Matrix4x4 GetGlobalMatrix() const { return global; }

private:
	//Physics use only
	friend class Physicalbody;
	void SetWorldPositionForPhysics(Math::Vector3D worldPos);
	void SetWorldRotationForPhysics(Math::Quaternion worldRot);
	void UpdatePhysicsRegistration(ETransformChanged changed);
	void UpdateParenting();

	void SetGlobalMatrix(const Math::Matrix4x4& matrix);
	//Extract world position, rotation and scale from global matrix
    void ExtractWorldPositionFromGlobal();
	void ExtractWorldRotationFromGlobal();
	void ExtractWorldScaleFromGlobal();

	RTTR_REGISTRATION_FRIEND
	void RTTRSetPosition(const Math::Vector3D pos) { SetLocalPosition(pos, ETransformSync::Teleport); }

public:
	GameObject* gameObject = nullptr;
	//Used in mesh renderer to update and aabb box. Reset in it
	bool isDirty = true;

private:
	//Used to track changes in the transform for physics registration
	ETransformChanged transformChanged = ETransformChanged::None;
	ETransformSync pendingSync = ETransformSync::Move;

	Math::Vector3D localPosition{ 0.f, 0.f, 0.f };
	Math::Quaternion localRotation{ 0.f, 0.f, 0.f, 1.f };
	Math::Vector3D localScale{ 1.0f, 1.0f, 1.0f };

	Math::Vector3D worldPosition{};
	Math::Quaternion worldRotation{};
	Math::Vector3D worldScale{ 1.0f, 1.0f, 1.0f };

    Math::Matrix4x4 global = Math::Matrix4x4::Identity;
    Math::Matrix4x4 local = Math::Matrix4x4::Identity;
};

inline ETransformChanged operator| (ETransformChanged a, ETransformChanged b) { return (ETransformChanged)(static_cast<std::underlying_type_t<ETransformChanged>>(a) | static_cast<std::underlying_type_t<ETransformChanged>>(b)); }
inline ETransformChanged operator& (ETransformChanged a, ETransformChanged b) { return (ETransformChanged)(static_cast<std::underlying_type_t<ETransformChanged>>(a) & static_cast<std::underlying_type_t<ETransformChanged>>(b)); }
inline ETransformChanged& operator|= (ETransformChanged& a, const ETransformChanged b){ a = a | b; return a; }
inline ETransformChanged& operator&= (ETransformChanged& a, const ETransformChanged b){ a = a & b; return a; }