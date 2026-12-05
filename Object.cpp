#include "stdafx.h"
#include "Object.h"

Object::Object()
{
	XMStoreFloat4x4(&WorldMatrix, XMMatrixIdentity());
}

Object::~Object()
{
	if (ObjectMesh) ObjectMesh->Release();
	if (ObjectShader) ObjectShader->Release();
}

void Object::SetMesh(Mesh* Mesh)
{
	if (ObjectMesh) ObjectMesh->Release();
	ObjectMesh = Mesh;
	if (ObjectMesh) ObjectMesh->AddRef();
}

void Object::SetShader(Shader* Shader)
{
	if (ObjectShader) ObjectShader->Release();
	ObjectShader = Shader;
	if (ObjectShader) ObjectShader->AddRef();
}

void Object::Update()
{
}

void Object::Render(ID3D12GraphicsCommandList* CommandList)
{
	if (ObjectShader)
	{
		ObjectShader->UpdateShaderVariable(CommandList, &WorldMatrix);
		ObjectShader->Render(CommandList);
	}
	if (ObjectMesh) ObjectMesh->Render(CommandList);
}