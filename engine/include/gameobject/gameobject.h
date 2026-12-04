#pragma once

#include <concepts>
#include <vector>
#include <string>
#include <rttr/registration.h>
#include <rttr/registration_friend.h>
#include "components/icomponent.h"
#include "physics/physicalBody.h"
#include "transform.h"
#include "utilities/macro.h"
#include "utilities/utility.h"

enum class ELayer
{
	OBJECT,
	UI
};

namespace Scripting {
	class IScript;
}

class ENIGMA_API GameObject
{
public:
	template<typename T>
	requires std::derived_from<T, IComponent>
	T* AddComponent();

	IComponent* AddComponentType(rttr::type type);

	template<typename T>
	requires std::derived_from<T, IComponent>
	T* GetComponent();

	template<typename T>
	requires std::derived_from<T, IComponent>
	T* GetComponentInChildren();

	IComponent* GetComponentType(const rttr::type &type) const;

	std::vector<IComponent*> GetComponents();
	void DeleteComponent(const IComponent* target);
	void DestroyComponent(const IComponent* target);

	std::vector<Scripting::IScript*> GetScripts() const;
	Scripting::IScript* AddScript(const std::string& scriptName);
	void DeleteScript(const std::string& scriptName);
	void DeleteScripts();

	void SetInstancePrefab(std::string path);
	void SetName(const std::string& name);
	std::string GetName();

	Enigma::UUID GetUUID() const { return uuid; }

	void Destroy();
	void SetTransform(Math::Vector3D pos, Math::Quaternion quat, Math::Vector3D scale);
	void SetTransform(Math::Vector3D pos, Math::Vector3D quat, Math::Vector3D scale);

	GameObject* GetChild(int i) const { return children[i]; }
	std::vector<GameObject*> GetChildren() { return children; }
	GameObject* GetParent() const { return parent; }
	void SetParent(GameObject* _parent);
	void AddChild(GameObject* child);
	void RemoveChild(GameObject* child);

	void DetachFromParent();
	bool IsUIElement() const { return layer == ELayer::UI; };
	void SetLayer(ELayer newLayer) { layer = newLayer; };
	void RebuildLayer();
	bool IsInstancePrefab();
	bool IsAncestorOf(const GameObject* other) const;
	void Duplicate();

private:
	void RegisterCompAction(const IComponent *component) const;
	void DeleteCompAction(IComponent *component);
	std::string GetBaseName(const std::string& _name);
	GameObject();
	~GameObject() = default;

public:
	Transform transform;
	Physicalbody* physicalBody = nullptr;

private:
	RTTR_REGISTRATION_FRIEND
	friend class Scene;

	std::vector<IComponent*> components;
	std::vector<GameObject*> children;
	GameObject* parent = nullptr;

	ELayer layer = ELayer::OBJECT;
	Enigma::UUID uuid;
	std::string name;
	std::string prefabPath = "";

	bool isInstancePrefab = false;

};

#include "gameobject.inl"