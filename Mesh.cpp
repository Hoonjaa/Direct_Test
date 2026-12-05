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

ColorCubeMesh::ColorCubeMesh(ID3D12Device* Device, ID3D12GraphicsCommandList* CommandList, float Width, float Height, float Depth, XMFLOAT4 Color)
	: Mesh(Device, CommandList)
{
	NumVertices = 24;
	Stride = sizeof(ColorVertex);
	PrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	float x = Width * 0.5f, y = Height * 0.5f, z = Depth * 0.5f;
	XMFLOAT4 color = Color;

	ColorVertex Vertices[24];
	Vertices[0] = ColorVertex(XMFLOAT3(-x, +y, -z), color, XMFLOAT3(0.0f, 0.0f, -1.0f)); //앞
	Vertices[1] = ColorVertex(XMFLOAT3(+x, +y, -z), color, XMFLOAT3(0.0f, 0.0f, -1.0f));
	Vertices[2] = ColorVertex(XMFLOAT3(+x, -y, -z), color, XMFLOAT3(0.0f, 0.0f, -1.0f));
	Vertices[3] = ColorVertex(XMFLOAT3(-x, -y, -z), color, XMFLOAT3(0.0f, 0.0f, -1.0f));
	Vertices[4] = ColorVertex(XMFLOAT3(-x, +y, +z), color, XMFLOAT3(-1.0f, 0.0f, 0.0f)); //왼
	Vertices[5] = ColorVertex(XMFLOAT3(-x, +y, -z), color, XMFLOAT3(-1.0f, 0.0f, 0.0f));
	Vertices[6] = ColorVertex(XMFLOAT3(-x, -y, -z), color, XMFLOAT3(-1.0f, 0.0f, 0.0f));
	Vertices[7] = ColorVertex(XMFLOAT3(-x, -y, +z), color, XMFLOAT3(-1.0f, 0.0f, 0.0f));
	Vertices[8] = ColorVertex(XMFLOAT3(+x, +y, +z), color, XMFLOAT3(0.0f, 0.0f, 1.0f)); //뒤
	Vertices[9] = ColorVertex(XMFLOAT3(-x, +y, +z), color, XMFLOAT3(0.0f, 0.0f, 1.0f));
	Vertices[10] = ColorVertex(XMFLOAT3(-x, -y, +z), color, XMFLOAT3(0.0f, 0.0f, 1.0f));
	Vertices[11] = ColorVertex(XMFLOAT3(+x, -y, +z), color, XMFLOAT3(0.0f, 0.0f, 1.0f));
	Vertices[12] = ColorVertex(XMFLOAT3(+x, +y, -z), color, XMFLOAT3(1.0f, 0.0f, 0.0f)); //오
	Vertices[13] = ColorVertex(XMFLOAT3(+x, +y, +z), color, XMFLOAT3(1.0f, 0.0f, 0.0f));
	Vertices[14] = ColorVertex(XMFLOAT3(+x, -y, +z), color, XMFLOAT3(1.0f, 0.0f, 0.0f));
	Vertices[15] = ColorVertex(XMFLOAT3(+x, -y, -z), color, XMFLOAT3(1.0f, 0.0f, 0.0f));
	Vertices[16] = ColorVertex(XMFLOAT3(-x, +y, +z), color, XMFLOAT3(0.0f, 1.0f, 0.0f)); //위
	Vertices[17] = ColorVertex(XMFLOAT3(+x, +y, +z), color, XMFLOAT3(0.0f, 1.0f, 0.0f));
	Vertices[18] = ColorVertex(XMFLOAT3(+x, +y, -z), color, XMFLOAT3(0.0f, 1.0f, 0.0f));
	Vertices[19] = ColorVertex(XMFLOAT3(-x, +y, -z), color, XMFLOAT3(0.0f, 1.0f, 0.0f));
	Vertices[20] = ColorVertex(XMFLOAT3(-x, -y, -z), color, XMFLOAT3(0.0f, -1.0f, 0.0f)); //아래
	Vertices[21] = ColorVertex(XMFLOAT3(+x, -y, -z), color, XMFLOAT3(0.0f, -1.0f, 0.0f));
	Vertices[22] = ColorVertex(XMFLOAT3(+x, -y, +z), color, XMFLOAT3(0.0f, -1.0f, 0.0f));
	Vertices[23] = ColorVertex(XMFLOAT3(-x, -y, +z), color, XMFLOAT3(0.0f, -1.0f, 0.0f));

	VertexBuffer = ::CreateBufferResource(Device, CommandList, Vertices, Stride * NumVertices, D3D12_HEAP_TYPE_DEFAULT,
		D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER, &VertexUploadBuffer);
	VertexBufferView.BufferLocation = VertexBuffer->GetGPUVirtualAddress();
	VertexBufferView.StrideInBytes = Stride;
	VertexBufferView.SizeInBytes = Stride * NumVertices;

	NumIndices = 36;
	UINT Indices[] =
	{
		 0,  1,  2,   0,  2,  3, // 앞 (-Z)
		 4,  5,  6,   4,  6,  7, // 왼쪽 (-X)
		 8,  9, 10,   8, 10, 11, // 뒤 (+Z)
		12, 13, 14,  12, 14, 15, // 오른쪽 (+X)
		16, 17, 18,  16, 18, 19, // 위 (+Y)
		20, 21, 22,  20, 22, 23  // 아래 (-Y)
	};

	IndexBuffer = ::CreateBufferResource(Device, CommandList, Indices, sizeof(UINT) * NumIndices, 
		D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_STATE_INDEX_BUFFER, &IndexUploadBuffer);
	IndexBufferView.BufferLocation = IndexBuffer->GetGPUVirtualAddress();
	IndexBufferView.Format = DXGI_FORMAT_R32_UINT;
	IndexBufferView.SizeInBytes = sizeof(UINT) * NumIndices;
}

ColorCubeMesh::~ColorCubeMesh()
{
}