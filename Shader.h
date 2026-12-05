#pragma once
class Shader
{
protected:
	int References = 0;

	std::vector<ID3D12PipelineState*> PipelineStates;

public:
	Shader();
	virtual ~Shader();

	void AddRef() { References++; }
	void Release() { if (--References <= 0) delete this; }

	virtual D3D12_INPUT_LAYOUT_DESC CreateInputLayout();
	virtual D3D12_RASTERIZER_DESC CreateRasterizerState();
	virtual D3D12_BLEND_DESC CreateBlendState();
	virtual D3D12_DEPTH_STENCIL_DESC CreateDepthStencilState();
	virtual D3D12_SHADER_BYTECODE CreateVertexShader(ID3DBlob** ShaderBlob);
	virtual D3D12_SHADER_BYTECODE CreatePixelShader(ID3DBlob** ShaderBlob);

	D3D12_SHADER_BYTECODE CompileShaderFromFile(const WCHAR* FileName, LPCSTR ShaderName, LPCSTR ShaderProfile, ID3DBlob** ShaderBlob);
	virtual void CreatePSO(ID3D12Device* Device, ID3D12RootSignature* GraphicsRootSignature);
	virtual void UpdateShaderVariable(ID3D12GraphicsCommandList* CommandList, XMFLOAT4X4* WorldMatrix);
	virtual void Render(ID3D12GraphicsCommandList* CommandList);
};

class DiffusedShader : public Shader
{
public:
	DiffusedShader();
	virtual ~DiffusedShader();
	virtual D3D12_INPUT_LAYOUT_DESC CreateInputLayout();
	virtual D3D12_SHADER_BYTECODE CreateVertexShader(ID3DBlob** ShaderBlob);
	virtual D3D12_SHADER_BYTECODE CreatePixelShader(ID3DBlob** ShaderBlob);
};