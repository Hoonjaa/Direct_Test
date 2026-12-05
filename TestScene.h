#pragma once
#include "Scene.h"
class TestScene : public Scene
{
public:
	TestScene();
	~TestScene();

	virtual void Enter(ID3D12Device* Device, ID3D12GraphicsCommandList* CommandList);
	virtual void Exit();
};

