#include "stdafx.h"

TableFrameManager* g_pTableFrameManager = NULL;


TableFrameManager::TableFrameManager()
{
	this->m_hModule = NULL;
	this->m_pIModuleInterface = NULL;

	g_pTableFrameManager = this;
}

TableFrameManager::~TableFrameManager()
{
	g_pTableFrameManager = NULL;
}

TableFrameManager* TableFrameManager::GetInstance()
{
	return g_pTableFrameManager;
}
