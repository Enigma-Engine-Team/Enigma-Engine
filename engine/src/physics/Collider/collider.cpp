#include "physics/collider/collider.h"
#include "gameobject/gameobject.h"

void Collider::SetParent(GameObject *_parent)
{
	IComponent::SetParent(_parent);
	position = Math::Vector3D::Zero;
	rotation = Math::Quaternion::Identity;
}

void Collider::Create()
{
	rebuild |= ERebuild::Rebuild;
	if (!gameObject->physicalBody)
		gameObject->physicalBody = new Physicalbody(gameObject);

	gameObject->physicalBody->AddCollider(this);
}

void Collider::Destroy()
{
	if (Physicalbody* pb = gameObject->physicalBody)
		pb->RemoveCollider(this);
}

void Collider::SetPosition(const Math::Vector3D pos)
{
	if (pos == position)
		return;

	rebuild |= ERebuild::Rebuild;
	position = pos;
	if (gameObject->physicalBody)
		gameObject->physicalBody->RegisterBodyToPhysics();
}

void Collider::SetRotationFromEuler(Math::Vector3D rot)
{
	Math::Quaternion rotQuat = Math::Quaternion::FromEuler(rot);
	if (rotQuat == rotation)
		return;

	rebuild |= ERebuild::Rebuild;
	rotation = rotQuat;
	if (gameObject->physicalBody)
		gameObject->physicalBody->RegisterBodyToPhysics();
}

Math::Vector3D Collider::GetGlobalScale(GameObject* go)
{
	Math::Vector3D scale = Math::Vector3D::One;
	while(go)
	{
		scale *= go->transform.GetLocalScale();
		go = go->GetParent();
	}
	return scale;
}
