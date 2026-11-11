#include "stdafx.h"
#include "Mesh.h"

Mesh::Mesh(ID3D12Device* Device, ID3D12GraphicsCommandList* CommandList)
{
}

Mesh::~Mesh()
{
	if (VertexBuffer) VertexBuffer->Release();
	if (VertexUploadBuffer) VertexUploadBuffer->Release();
	if (IndexBuffer) IndexBuffer->Release();
	if (IndexUploadBuffer) IndexUploadBuffer->Release();
}

void Mesh::Render(ID3D12GraphicsCommandList* CommandList)
{
	CommandList->IASetPrimitiveTopology(PrimitiveTopology);
	CommandList->IASetVertexBuffers(Slot, 1, &VertexBufferView);
	if (IndexBuffer)
	{
		CommandList->IASetIndexBuffer(&IndexBufferView);
		CommandList->DrawIndexedInstanced(NumIndices, 1, 0, 0, 0);
	}
	else
	{
		CommandList->DrawInstanced(NumVertices, 1, 0, 0);
	}
}

CubeMesh::CubeMesh(ID3D12Device* Device, ID3D12GraphicsCommandList* CommandList, float Width, float Height, float Depth)
	: Mesh(Device, CommandList)
{
	NumVertices = 8;
	Stride = sizeof(ColorVertex);
	PrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	float x = Width * 0.5f, y = Height * 0.5f, z = Depth * 0.5f;
	XMFLOAT4 color

	ColorVertex Vertices[8];
	Vertices[0] = ColorVertex(XMFLOAT3(-x, y, -z), XMFLOAT4(1.0f, ))
}