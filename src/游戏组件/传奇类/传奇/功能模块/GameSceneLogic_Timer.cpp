#include "../stdafx.h"

void GameScene::OnSceneTimer()
{
	uint64 u64TickCurrent = GetTickCount64R();
	//Ã¿¸ô1ÃëÖ´ÐÐÒ»´Î
	if (this->m_u64TimerTick > u64TickCurrent) return;

	this->m_u64TimerTick = u64TickCurrent + 1000;

	//Ë¢¹ÖÂß¼­
	this->LogicMonGen();
}