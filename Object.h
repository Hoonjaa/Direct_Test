#pragma once
#include "Mesh.h"
#include "Shader.h"

class Object
{
private:
	int Reference = 0;
protected:
	XMFLOAT4X4 WorldMatrix;
	Mesh* ObjectMesh = NULL;
	Shader* ObjectShader = NULL;
public:
	Object();
	virtual ~Object();

	void AddRef() { Reference++; }
	void Release() { if (--Reference <= 0) delete this; }

	virtual void SetMesh(Mesh* Mesh);
	virtual void SetShader(Shader* Shader);
	virtual void Update();
	virtual void Render(ID3D12GraphicsCommandList* pd3dCommandList);
};

