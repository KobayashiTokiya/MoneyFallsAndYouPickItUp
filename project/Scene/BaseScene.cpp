#include "BaseScene.h"
#include "DirectXCommon.h"
#include "SrvManager.h"
#include "RenderTexture.h"
#include "PostProcess.h"

void BaseScene::InitializePostProcess()
{
	if (!renderTexture_)
	{
		renderTexture_ = new RenderTexture();
		renderTexture_->Create(
			DirectXCommon::GetInstance(),
			SrvManager::GetInstance(),
			1280, 720,
			DXGI_FORMAT_R8G8B8A8_UNORM,
			rtClearColor_
		);

		if (!postProcess_)
		{
			postProcess_ = new PostProcess();
			postProcess_->Initialize(DirectXCommon::GetInstance());
		}
	}
}

void BaseScene::FinalizePostProcess()
{
	if (postProcess_)
	{
		delete postProcess_;
		postProcess_ = nullptr;
	}

	if (renderTexture_)
	{
		delete renderTexture_;
		renderTexture_ = nullptr;
	}
}

void BaseScene::BeginOffscreenDraw()
{
	auto commandList = DirectXCommon::GetInstance()->GetCommandList();

	renderTexture_->ChangeState(commandList, D3D12_RESOURCE_STATE_RENDER_TARGET);

	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = renderTexture_->GetRtvHandle();
	D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle = DirectXCommon::GetInstance()->GetDSVCPUDescriptorHandle(0);
	commandList->OMSetRenderTargets(1, &rtvHandle, FALSE, &dsvHandle);

	float clearColor[4] = { rtClearColor_.x, rtClearColor_.y, rtClearColor_.z, rtClearColor_.w };
	commandList->ClearRenderTargetView(rtvHandle, clearColor, 0, nullptr);
	commandList->ClearDepthStencilView(dsvHandle, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);

	D3D12_VIEWPORT viewport{ 0.0f, 0.0f, 1280.0f, 720.0f, 0.0f, 1.0f };
	D3D12_RECT scissor{ 0, 0, 1280, 720 };
	commandList->RSSetViewports(1, &viewport);
	commandList->RSSetScissorRects(1, &scissor);

	// SRVヒープの再セット
	SrvManager::GetInstance()->PreDraw();
}

void BaseScene::EndOffscreenDraw()
{
	auto commandList = DirectXCommon::GetInstance()->GetCommandList();

	// RenderTextureをシェーダーリソースへ遷移し、バックバッファへポストプロセス描画
	renderTexture_->ChangeState(commandList, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);

	DirectXCommon::GetInstance()->PreDraw();

	if (postProcess_)
	{
		postProcess_->Draw(commandList, renderTexture_, postProcessEnable_, effectMode_, colorScale);
	}
}
