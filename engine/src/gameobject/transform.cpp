#include "gameobject/transform.h"
#include "scenes/scene_graph.h"
#include "gameobject/gameobject.h"
#include "scenes/scene_manager.h"
#include "window/input_manager.h"

RTTR_REGISTRATION
{
	rttr::registration::class_<Transform>("Transform")
		 .property("position", &Transform::GetPosition, &Transform::RTTRSetPosition)
		 .property("rotation", &Transform::GetRotation, &Transform::SetRotation)
		 .property("scale", &Transform::GetScale, &Transform::SetScale);
}

Transform::Transform(const Math::Vector3D pos, const Math::Quaternion rot, const Math::Vector3D scale)
{
	SetPosition(pos);
	SetRotation(rot);
	SetScale(scale);
}

Transform::Transform(const Math::Vector3D pos, const Math::Vector3D rot, const Math::Vector3D scale)
{
	SetPosition(pos);
	SetRotationToEuler(rot);
	SetScale(scale);
}

void Transform::SetPosition(const Math::Vector3D pos, const ETransformSync sync)
{
	if (position == pos)
		return;

	position = pos;
	pendingSync = sync;
	UpdatePhysicsRegistration(ETransformChanged::Position);
	UpdateParenting();
}

void Transform::SetRotation(const Math::Quaternion rot)
{
	if (rotation == rot)
		return;

	rotation = rot;
	UpdatePhysicsRegistration(ETransformChanged::Rotation);
	UpdateParenting();
}

void Transform::SetRotationToEuler(const Math::Vector3D rot)
{
	Math::Quaternion rotQuat = Math::Quaternion::FromEuler(rot);
	SetRotation(rotQuat);
}

void Transform::SetScale(const Math::Vector3D _scale)
{
	if (scale == _scale)
		return;

	scale = _scale;
	UpdatePhysicsRegistration(ETransformChanged::Scale);
	UpdateParenting();
}

void Transform::ExtractPositionFromWorld()
{
	worldPosition = { global.m[12], global.m[13], global.m[14] };
}

void Transform::ExtractRotationFromWorld()
{
	if (!gameObject->GetParent())
	{
		worldRotation = rotation;
		return;
	}
	gameObject->transform.worldRotation = gameObject->GetParent()->transform.worldRotation * gameObject->transform.rotation;
	gameObject->transform.worldRotation.Normalize();
}

void Transform::ExtractScaleFromWorld()
{
	Math::Vector3D col0 = { global.m[0], global.m[1], global.m[2] };
	Math::Vector3D col1 = { global.m[4], global.m[5], global.m[6] };
	Math::Vector3D col2 = { global.m[8], global.m[9], global.m[10] };

	worldScale = {col0.Magnitude(), col1.Magnitude(), col2.Magnitude()};
}

void Transform::SetPositionForPhysics(const Math::Vector3D pos)
{
	if (position == pos)
		return;

	position = pos;
	UpdateParenting();
}

void Transform::SetRotationForPhysics(const Math::Quaternion rot)
{
	if (rotation == rot)
		return;

	rotation = rot;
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
	isDirty = true;

	if (gameObject)
	{
		if (gameObject->GetParent())
			SceneGraph::GetInstance().UpdateParenting(gameObject, gameObject->GetParent()->transform.global);
	}
}
