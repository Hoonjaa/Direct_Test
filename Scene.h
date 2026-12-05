#pragma once
#include "Object.h"
#include "Camera.h"

class Scene
{
private:
	std::wstring wstrName;
	std::vector<Object*> arrObj[(UINT)GROUP_TYPE::END];
protected:
	std::vector<ID3D12RootSignature*> GraphicsRootSignatures;
	Camera* sceneCamera;
public:
	Scene();
	~Scene();

	void SetName(const std::wstring& strName) { wstrName = strName; }
	const std::wstring& GetName() { return wstrName; }

	void Update();
	void Render(ID3D12GraphicsCommandList* CommandList);

	virtual void Enter(ID3D12Device* Device, ID3D12GraphicsCommandList* CommandList) = 0;
	virtual void Exit() = 0;

	virtual void CreateRootSignature(ID3D12Device* Device);

	Camera* GetCamera() { return sceneCamera; }

	void AddObject(Object* obj, GROUP_TYPE type) { arrObj[(UINT)type].push_back(obj); }
};

