#pragma once

#include"CState.h"
#include"CInput.h"

class CPlayerWalk :public CState
{
public:
	void Start(CCharacter3* parent)override;
	void Update()override;
	//移動速度計算
	float MoveSpeed();
private:
	CInput mInput;
	float mDebuffSpeed;//デバフを受けた際の速度低下倍率
};