#include "gameobject/transform.h"
#include "gameobject/gameobject.h"
#include "scenes/scene_manager.h"
#include "window/input_manager.h"

RTTR_REGISTRATION
{
	rttr::registration::class_<Transform>("Transform")
		 .property("position", &Transform::GetLocalPosition, &Transform::RTTRSetPosition)
		 .property("rotation", &Transform::GetLocalRotation, &Transform::SetLocalRotation)
		 .property("scale", &Transform::GetLocalScale, &Transform::SetLocalScale);
}

void Transform::SetTransform(const Math::Vector3D pos, const Math::Quaternion rot, const Math::Vector3D scale)
{
	if (pos != localPosition)
		SetLocalPosition(pos);
	if (rot != localRotation)
		SetLocalRotation(rot);
	if (scale != localScale)
		SetLocalScale(scale);
}

void Transform::SetTransform(const Math::Vector3D pos, const Math::Vector3D rot, const Math::Vector3D scale)
{
	if (pos != localPosition)
		SetLocalPosition(pos);
	if (rot != localRotation.ToEuler())
		SetLocalRotationToEuler(rot);
	if (scale != localScale)
		SetLocalScale(scale);
}

void Transform::SetLocalPosition(const Math::Vector3D localPos, const ETransformSync sync)
{
	localPosition = localPos;
	pendingSync = sync;
	UpdatePhysicsRegistration(ETransformChanged::Position);
	UpdateParenting();
}

void Transform::SetLocalRotation(const Math::Quaternion localRot)
{
	localRotation = localRot;
	UpdatePhysicsRegistration(ETransformChanged::Rotation);
	UpdateParenting();
}

void Transform::SetLocalRotationToEuler(const Math::Vector3D localRot)
{
	Math::Quaternion rotQuat = Math::Quaternion::FromEuler(localRot);
	SetLocalRotation(rotQuat);
}

void Transform::SetLocalScale(const Math::Vector3D locScale)
{
	localScale = locScale;
	UpdatePhysicsRegistration(ETransformChanged::Scale);
	UpdateParenting();
}

void Transform::SetWorldPosition(const Math::Vector3D worldPos)
{
	SetWorldPositionForPhysics(worldPos);
	UpdatePhysicsRegistration(ETransformChanged::Position);
}

void Transform::SetWorldRotation(const Math::Quaternion worldRot)
{
	SetWorldRotationForPhysics(worldRot);
	UpdatePhysicsRegistration(ETransformChanged::Rotation);
}

//To modify the world scale, we need to modify the local scale based on the parent's world scale
void Transform::SetWorldScale(const Math::Vector3D wScale)
{
	if (wScale == worldScale)
		return;

	localScale = wScale;
	UpdateParenting();
	UpdatePhysicsRegistration(ETransformChanged::Scale);
}

void Transform::SetGlobalMatrix(const Math::Matrix4x4 &matrix)
{
	global = matrix;
	ExtractWorldPositionFromGlobal();
	ExtractWorldRotationFromGlobal();
	ExtractWorldScaleFromGlobal();
}

void Transform::SetWorldPositionForPhysics(const Math::Vector3D worldPos)
{
	localPosition = worldPos;
	if (GameObject* parent = gameObject->GetParent())
		localPosition = parent->transform.global.Inverse().TransformPoint(worldPos);

	UpdateParenting();
}

void Transform::SetWorldRotationForPhysics(const Math::Quaternion worldRot)
{
	if (worldRotation == worldRot)
		return;

	if (GameObject* parent = gameObject->GetParent())
		localRotation = parent->transform.worldRotation.Inverse() * worldRot;
	else
		localRotation = worldRot;

	UpdateParenting();
}

void Transform::UpdatePhysicsRegistration(const ETransformChanged changed)
{
	if (gameObject && gameObject->physicalBody)
	{
		bool registered = true;
		if (transformChanged == ETransformChanged::None)
			registered = gameObject->physicalBody->RegisterBodyToPhysics();

		if (registered && (changed != ETransformChanged::None))
			transformChanged |= changed;
	}
}

void Transform::UpdateParenting()
{
	if (!gameObject)
		return;

	isDirty = true;

	local = Math::Quaternion::TRS(localPosition, localRotation, localScale);
	if (GameObject* parent = gameObject->GetParent())
		SetGlobalMatrix(parent->transform.global * local);

	for (GameObject* child : gameObject->GetChildren())
		child->transform.UpdateParenting();
}

void Transform::ExtractWorldPositionFromGlobal()
{
	worldPosition = { global.m[12], global.m[13], global.m[14] };
}

void Transform::ExtractWorldRotationFromGlobal()
{
	if (!gameObject->GetParent())
	{
		worldRotation = localRotation;
		return;
	}
	gameObject->transform.worldRotation = gameObject->GetParent()->transform.worldRotation * gameObject->transform.localRotation;
	gameObject->transform.worldRotation.Normalize();
}

void Transform::ExtractWorldScaleFromGlobal()
{
	Math::Vector3D col0 = { global.m[0], global.m[1], global.m[2] };
	Math::Vector3D col1 = { global.m[4], global.m[5], global.m[6] };
	Math::Vector3D col2 = { global.m[8], global.m[9], global.m[10] };

	worldScale = {col0.Magnitude(), col1.Magnitude(), col2.Magnitude()};
}
