#pragma once

#include"CState.h"
#include"CInput.h"

class CPlayerWalk :public CState
{
public:
	void Start(CCharacter3* parent)override;
	void Update()override;
private:
	CInput mInput;
	float mDebuffSpeed;//デバフを受けた際の速度低下倍率
};