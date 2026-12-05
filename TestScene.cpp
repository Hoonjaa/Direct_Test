#include "stdafx.h"
#include "TestScene.h"

TestScene::TestScene()
{
}

TestScene::~TestScene()
{
}

void TestScene::Enter(ID3D12Device* Device, ID3D12GraphicsCommandList* CommandList)
{
	if (GraphicsRootSignatures.empty())
		CreateRootSignature(Device);

	if (GraphicsRootSignatures.empty())
		return;

	if (sceneCamera) {
		sceneCamera->SetViewport(0, 0, FRAME_BUFFER_WIDTH, FRAME_BUFFER_HEIGHT, 0.0f, 1.0f);
		sceneCamera->SetScissorRect(0, 0, FRAME_BUFFER_WIDTH, FRAME_BUFFER_HEIGHT);
		sceneCamera->GenerateProjectionMatrix(1.0f, 500.0f, ASPECT_RATIO, 90.0f);
		sceneCamera->GenerateLookAtViewMatrix(
			XMFLOAT3(5.0f, 10.0f, -20.0f),
			XMFLOAT3(0.0f, 0.0f, 0.0f),
			XMFLOAT3(0.0f, 1.0f, 0.0f)
		);
	}

	XMFLOAT4 color = { 1.0f, 0.0f, 0.0f, 1.0f };
	ColorCubeMesh* pCubeMesh = new ColorCubeMesh(Device, CommandList, 12.0f, 12.0f, 12.0f, color);
	Object* TestObj = new Object();
	TestObj->SetMesh(pCubeMesh);
	DiffusedShader* pShader = new DiffusedShader();
	pShader->CreatePSO(Device, GraphicsRootSignatures[0]);
	TestObj->SetShader(pShader);
	AddObject(TestObj, GROUP_TYPE::TEST);
}

void TestScene::Exit()
{
}