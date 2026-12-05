#pragma once
class Mesh
{
public:
	Mesh(ID3D12Device* Device, ID3D12GraphicsCommandList* CommandList);
	virtual ~Mesh();

	void AddRef() { References++; }
	void Release() { if (--References <= 0) delete this; }

	virtual void Render(ID3D12GraphicsCommandList* CommandList);

protected:
	ID3D12Resource* VertexBuffer = NULL;
	ID3D12Resource* VertexUploadBuffer = NULL;
	D3D12_VERTEX_BUFFER_VIEW VertexBufferView;
	D3D12_PRIMITIVE_TOPOLOGY PrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	UINT Slot = 0;
	UINT NumVertices = 0;
	UINT Stride = 0;

	ID3D12Resource* IndexBuffer = NULL;
	ID3D12Resource* IndexUploadBuffer = NULL;
	D3D12_INDEX_BUFFER_VIEW IndexBufferView;
	UINT NumIndices = 0;
private:
	int References = 0;
};

class ColorCubeMesh : public Mesh
{
public:
	ColorCubeMesh(ID3D12Device* Device, ID3D12GraphicsCommandList* CommandList, float Width = 2.0f, float Height = 2.0f, float Depth = 2.0f, XMFLOAT4 Color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f));
	virtual ~ColorCubeMesh();
};

// 정점 클래스
class Vertex
{
protected:
	XMFLOAT3 Position;
public:
	Vertex() {Position = XMFLOAT3(0.0f, 0.0f, 0.0f); }
	Vertex(XMFLOAT3 position) { Position = position; }
	~Vertex() {}
};

class ColorVertex : public Vertex
{
protected:
	XMFLOAT4 Color;
	XMFLOAT3 Normal;
public:
	ColorVertex() {
		Position = XMFLOAT3(0.0f, 0.0f, 0.0f);
		Color = XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f);
		Normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	}

	ColorVertex(XMFLOAT3 position, XMFLOAT4 color, XMFLOAT3 norm) {
		Position = position; Color = color; Normal = norm;
	}

	~ColorVertex() {}
};