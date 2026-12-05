#include "stdafx.h"
#include "Scene.h"

Scene::Scene()
	:sceneCamera(nullptr)
{
	sceneCamera = new Camera();
}

Scene::~Scene()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; ++i) {
		for (size_t j = 0; j < arrObj[i].size(); ++j) {
			delete arrObj[i][j];
		}
	}

	if (sceneCamera) {
		delete sceneCamera;
	}

	for (ID3D12RootSignature* rootSignature : GraphicsRootSignatures)
		rootSignature->Release();
}

void Scene::Update()
{
	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; ++i) {
		for (size_t j = 0; j < arrObj[i].size(); ++j) {
			arrObj[i][j]->Update();
		}
	}
}


void Scene::Render(ID3D12GraphicsCommandList* CommandList)
{
	if (GraphicsRootSignatures.empty())
		return;

	CommandList->SetGraphicsRootSignature(GraphicsRootSignatures[0]);

	if (sceneCamera) {
		sceneCamera->SetViewportsAndScissorRects(CommandList);
		sceneCamera->UpdateShaderVariables(CommandList);
	}

	for (UINT i = 0; i < (UINT)GROUP_TYPE::END; ++i) {
		for (size_t j = 0; j < arrObj[i].size(); ++j) {
			arrObj[i][j]->Render(CommandList);
		}
	}
}

void Scene::Enter(ID3D12Device* pd3dDevice, ID3D12GraphicsCommandList* pd3dCommandList)
{
}

void Scene::Exit()
{
}

void Scene::CreateRootSignature(ID3D12Device* Device)
{
	// Root Parameter 설정
	D3D12_ROOT_PARAMETER RootParameters[2];

	// Root Parameter[0]: World 행렬 (b0 레지스터)
	RootParameters[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
	RootParameters[0].Constants.Num32BitValues = 16;  // 4x4 행렬
	RootParameters[0].Constants.ShaderRegister = 0;
	RootParameters[0].Constants.RegisterSpace = 0;
	RootParameters[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;

	// Root Parameter[1]: View + Projection 행렬 (b1 레지스터)
	RootParameters[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
	RootParameters[1].Constants.Num32BitValues = 32;  // 두 개의 4x4 행렬
	RootParameters[1].Constants.ShaderRegister = 1;
	RootParameters[1].Constants.RegisterSpace = 0;
	RootParameters[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;

	// Root Signature Flags
	D3D12_ROOT_SIGNATURE_FLAGS RootSignatureFlags =
		D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT |
		D3D12_ROOT_SIGNATURE_FLAG_DENY_HULL_SHADER_ROOT_ACCESS |
		D3D12_ROOT_SIGNATURE_FLAG_DENY_DOMAIN_SHADER_ROOT_ACCESS |
		D3D12_ROOT_SIGNATURE_FLAG_DENY_GEOMETRY_SHADER_ROOT_ACCESS |
		D3D12_ROOT_SIGNATURE_FLAG_DENY_PIXEL_SHADER_ROOT_ACCESS;

	// Root Signature Descriptor
	D3D12_ROOT_SIGNATURE_DESC RootSignatureDesc;
	::ZeroMemory(&RootSignatureDesc, sizeof(D3D12_ROOT_SIGNATURE_DESC));
	RootSignatureDesc.NumParameters = _countof(RootParameters);
	RootSignatureDesc.pParameters = RootParameters;
	RootSignatureDesc.NumStaticSamplers = 0;
	RootSignatureDesc.pStaticSamplers = NULL;
	RootSignatureDesc.Flags = RootSignatureFlags;

	// Root Signature 직렬화
	ID3DBlob* SignatureBlob = NULL;
	ID3DBlob* ErrorBlob = NULL;
	HRESULT hResult = ::D3D12SerializeRootSignature(&RootSignatureDesc, D3D_ROOT_SIGNATURE_VERSION_1,
		&SignatureBlob, &ErrorBlob);

	// Root Signature 생성
	ID3D12RootSignature* rootSignature = nullptr;
	hResult = Device->CreateRootSignature(0, SignatureBlob->GetBufferPointer(),
		SignatureBlob->GetBufferSize(), __uuidof(ID3D12RootSignature),
		(void**)&rootSignature);

	// Blob 해제
	if (SignatureBlob) SignatureBlob->Release();
	if (ErrorBlob) ErrorBlob->Release();

	if (rootSignature)
		GraphicsRootSignatures.push_back(rootSignature);
}