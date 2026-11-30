#pragma once
#include "Vector.h"

class TitleScene;

class ITitleMenuState
{
public:
	virtual ~ITitleMenuState() = default;

	// 入力による状態切り替え（W/Sキーなど）
	virtual void Update(TitleScene* scene) = 0;

	// 選択カーソル用コインの目標座標を返す
	virtual Vector3 GetTargetCoinPos(const TitleScene* scene, float offsetX) const = 0;

	// 暗転完了後に決定（Enter）されたときの処理を実行する
	virtual void Execute(TitleScene* scene) = 0;
};