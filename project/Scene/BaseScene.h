#pragma once
#include "RenderTexture.h"
#include "PostProcess.h"
#include "Vector.h"

class SceneManager;

//シーン基底クラス
class BaseScene
{
public:
	enum PostEffectType
	{
		None = 0,         // 0: 通常（ポストプロセスなし）
		Grayscale = 1,    // 1: グレースケール
		Vignette = 2,     // 2: ヴィネット
		BoxFilter = 3,    // 3: ボックスフィルタ（ぼかし）
		GaussianFilter = 4// 4: ガウスフィルタ（ぼかし）
	};

	virtual ~BaseScene() = default;

	virtual void Initialize()=0;
	virtual void Finalize()=0;
	virtual void Update()=0;
	virtual void Draw()=0;

	//setter
	virtual void SetSceneManager(SceneManager* sceneManager) { sceneManager_ = sceneManager; }

	//getter
	SceneManager* GetSceneManager()const { return sceneManager_; }

protected:
	void InitializePostProcess();
	void FinalizePostProcess();
	void BeginOffscreenDraw();
	void EndOffscreenDraw();

	RenderTexture* renderTexture_ = nullptr;
	PostProcess* postProcess_ = nullptr;

	Vector4 rtClearColor_ = { 0.1f,0.2f,0.5f,1.0f };
	bool postProcessEnable_ = false;
	int effectMode_ = PostEffectType::None;
	Vector3 colorScale = { 1.0f,1.0f,1.0f };
private:
	//シーンマネージャー
	SceneManager* sceneManager_ = nullptr;
};

