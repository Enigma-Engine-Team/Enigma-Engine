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
	Transform(Math::Vector3D pos, Math::Quaternion rot, Math::Vector3D scale);
	Transform(Math::Vector3D pos, Math::Vector3D rot, Math::Vector3D scale);

	Math::Vector3D GetPosition() const { return position; }
	Math::Quaternion GetRotation() const { return rotation; }
	Math::Vector3D GetRotationToEuler() { return rotation.ToEuler(); }
	Math::Vector3D GetScale() const { return scale; }

	void SetPosition(Math::Vector3D pos, ETransformSync sync = ETransformSync::Move);
	void SetRotation(Math::Quaternion rot);
	void SetRotationToEuler(Math::Vector3D rot);
	void SetScale(Math::Vector3D _scale);

	Math::Vector3D GetWorldPosition() const { return worldPosition; }
	Math::Vector3D GetWorldScale() const { return worldScale; }
	Math::Quaternion GetWorldRotation() const { return worldRotation; }

    void ExtractPositionFromWorld();
	void ExtractRotationFromWorld();
	void ExtractScaleFromWorld();

	Math::Matrix4x4 GetGlobalMatrix() const { return global; };

	Math::Vector3D position{ 0.f, 0.f, 0.f };
	Math::Quaternion rotation{ 0.f, 0.f, 0.f, 1.f };
	Math::Vector3D scale{ 1.0f, 1.0f, 1.0f };

	GameObject* gameObject = nullptr;

	Math::Vector3D worldPosition{};
	Math::Quaternion worldRotation{};
	Math::Vector3D worldScale{ 1.0f, 1.0f, 1.0f };
    Math::Matrix4x4 global;

	bool isDirty = true;

private:
	friend class Physicalbody;
	void SetPositionForPhysics(Math::Vector3D pos);
	void SetRotationForPhysics(Math::Quaternion rot);
	void UpdatePhysicsRegistration(ETransformChanged changed);
	void UpdateParenting();
	ETransformChanged transformChanged = ETransformChanged::None;
	ETransformSync pendingSync = ETransformSync::Move;

	RTTR_REGISTRATION_FRIEND
	void RTTRSetPosition(const Math::Vector3D pos) { SetPosition(pos, ETransformSync::Teleport); }
};

inline ETransformChanged operator| (ETransformChanged a, ETransformChanged b) { return (ETransformChanged)(static_cast<std::underlying_type_t<ETransformChanged>>(a) | static_cast<std::underlying_type_t<ETransformChanged>>(b)); }
inline ETransformChanged operator& (ETransformChanged a, ETransformChanged b) { return (ETransformChanged)(static_cast<std::underlying_type_t<ETransformChanged>>(a) & static_cast<std::underlying_type_t<ETransformChanged>>(b)); }
inline ETransformChanged& operator|= (ETransformChanged& a, const ETransformChanged b){ a = a | b; return a; }
inline ETransformChanged& operator&= (ETransformChanged& a, const ETransformChanged b){ a = a & b; return a; }