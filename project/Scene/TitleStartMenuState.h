#pragma once
#include "ITitleMenuState.h"

class TitleStartMenuState : public ITitleMenuState
{
public:
	void Update(TitleScene* scene) override;
	Vector3 GetTargetCoinPos(const TitleScene* scene, float offsetX) const override;
	void Execute(TitleScene* scene) override;
};