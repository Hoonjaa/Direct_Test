#pragma once

#include "Timer.h"
#include "KeyMgr.h"
#include "SceneMgr.h"

class Core
{
private:
	HINSTANCE hInstance;
	HWND handle;

	int WndClientWidth;
	int WndClientHeight;

	IDXGIFactory4* dxgiFactory;
	IDXGISwapChain3* dxgiSwapChain;
	ID3D12Device* Device;

	bool Msaa4xEnable = false;
	UINT Msaa4xQualityLevels = 0;

	static const UINT SwapChainBuffers = 2;
	UINT SwapChainBufferIndex;

	ID3D12Resource* RenderTargetBuffers[SwapChainBuffers];
	ID3D12DescriptorHeap* RtvDescriptorHeap;
	UINT RtvDescriptorIncrementSize;

	ID3D12Resource* DepthStencilBuffer;
	ID3D12DescriptorHeap* DsvDescriptorHeap;
	UINT DsvDescriptorIncrementSize;

	ID3D12CommandQueue* CommandQueue;
	ID3D12CommandAllocator* CommandAllocator;
	ID3D12GraphicsCommandList* CommandList;

	ID3D12Fence* d3dFence;
	UINT64 FenceValues[SwapChainBuffers];
	HANDLE FenceEvent;

	Timer coreTime;
	KeyMgr KeyManager;
	SceneMgr SceneManager;

	_TCHAR FrameRate[50];
public:
	Core();
	~Core();

	int Init(HWND handle, HINSTANCE hInstance);
	void Progress();

	HWND GetMainHandle() { return handle; }

	void OnDestroy();

	void CreateSwapChain();
	void CreateRtvAndDsvDescriptorHeaps();
	void CreateDirect3DDevice();
	void CreateCommandQueueAndList();

	void CreateRenderTargetViews();
	void CreateDepthStencilView();

	void BuildObjects();

	void WaitForGpuComplete();

	void ChangeSwapChainState();

	void MoveToNextFrame();
};

