#include "stdafx.h"

GamePlayer::GamePlayer()
{
	this->Clear();
}

GamePlayer::~GamePlayer()
{

}

void GamePlayer::Initialize(IGameUserItem* pIUserItem)
{
	this->Clear();

	this->m_pIUserItem = pIUserItem;
}
