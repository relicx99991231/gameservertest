#include "../stdafx.h"

int PosToOffset(int x, int y, int width)
{
	return x + y * width;
}

void UpdateSelfAndNeighborMoveable(PSceneBlockInfo pBlock, int x, int y)
{
	int nPosDirections[Direction_Max][2] = {
		{ x + 0, y - 1 },
		{ x + 1, y - 1 },
		{ x + 1, y + 0 },
		{ x + 1, y + 1 },
		{ x + 0, y + 1 },
		{ x - 1, y + 1 },
		{ x - 1, y + 0 },
		{ x - 1, y - 1 }
	};

	int nDirectionReverse[Direction_Max] = {
		Direction_B,
		Direction_LB,
		Direction_L,
		Direction_LT,
		Direction_T,
		Direction_RT,
		Direction_R,
		Direction_RB
	};

	int nOffset = PosToOffset(x, y, pBlock->nWidth);

	PSceneBlockItem pItem = &pBlock->pSceneBlockItems[nOffset];

	for (int i = 0; i < Direction_Max; i++)
	{
		if (nPosDirections[i][0] < 0 || nPosDirections[i][0] >= pBlock->nWidth ||
			nPosDirections[i][1] < 0 || nPosDirections[i][1] >= pBlock->nHeight)
		{
			continue;
		}

		//如果该坐标邻格已经设置，那么其邻格相反坐标肯定也已经设置
		if (pBlock->pSceneBlockItems[nOffset].nNearMoveablePos[i] != -1) continue;

		int nOffsetNeighbor = PosToOffset(nPosDirections[i][0], nPosDirections[i][1], pBlock->nWidth);

		//设置邻格相反坐标为可行.
		pBlock->pSceneBlockItems[nOffsetNeighbor].nNearMoveablePos[nDirectionReverse[i]] = nOffset;

		//如果邻格可行，那么设置当前坐标邻格坐标
		if (pBlock->pSceneBlockItems[nOffsetNeighbor].cbForbidMove == 0)
		{
			pBlock->pSceneBlockItems[nOffset].nNearMoveablePos[i] = nOffsetNeighbor;
		}
	}
}

bool UpdateSelfMoveable(PSceneBlockInfo pBlock, int x, int y)
{
	int nPosDirections[Direction_Max][2] = {
		{ x + 0, y - 1 },
		{ x + 1, y - 1 },
		{ x + 1, y + 0 },
		{ x + 1, y + 1 },
		{ x + 0, y + 1 },
		{ x - 1, y + 1 },
		{ x - 1, y + 0 },
		{ x - 1, y - 1 }
	};

	bool bHasNearMoveable = false;
	bool bAllSets = true;

	int nOffset = PosToOffset(x, y, pBlock->nWidth);

	PSceneBlockItem pItem = &pBlock->pSceneBlockItems[nOffset];

	for (int i = 0; i < Direction_Max; i++)
	{
		if (nPosDirections[i][0] < 0 || nPosDirections[i][0] >= pBlock->nWidth ||
			nPosDirections[i][1] < 0 || nPosDirections[i][1] >= pBlock->nHeight)
		{
			bAllSets = false;
			continue;
		}

		if (pBlock->pSceneBlockItems[nOffset].nNearMoveablePos[i] != -1)
		{
			bHasNearMoveable = true;
		}
		else
		{
			bAllSets = false;
		}
	}

	if (bAllSets) return true;
	
	if (bHasNearMoveable == false) return false;

	int nDirectionNear[Direction_Max][2] = {
		{ Direction_LT, Direction_RT },
		{ Direction_T, Direction_R },
		{ Direction_RT, Direction_RB },
		{ Direction_R, Direction_B },
		{ Direction_RB, Direction_LB },
		{ Direction_B, Direction_L },
		{ Direction_LB, Direction_LT },
		{ Direction_L, Direction_T }
	};

	while (true)
	{
		//设置LTRB4方向

		bAllSets = true;

		for (int i = 0; i < Direction_Max; i++)
		{
			if (pItem->nNearMoveablePos[i] != -1) continue;

			if (i != Direction_T && i != Direction_B && i != Direction_L && i != Direction_R) continue;

			if (pItem->nNearMoveablePos[nDirectionNear[i][0]] != -1 && pItem->nNearMoveablePos[nDirectionNear[i][1]] != -1)
			{
				byte cbChoose = RandS() % 2;

				pItem->nNearMoveablePos[i] = pItem->nNearMoveablePos[nDirectionNear[i][cbChoose]];
			}
			else if (pItem->nNearMoveablePos[nDirectionNear[i][0]] != -1)
			{
				pItem->nNearMoveablePos[i] = pItem->nNearMoveablePos[nDirectionNear[i][0]];
			}
			else if (pItem->nNearMoveablePos[nDirectionNear[i][1]] != -1)
			{
				pItem->nNearMoveablePos[i] = pItem->nNearMoveablePos[nDirectionNear[i][1]];
			}
			else
			{
				bAllSets = false;
			}
		}

		//设置LT LB RT RB 4方向
		for (int i = 0; i < Direction_Max; i++)
		{
			if (pItem->nNearMoveablePos[i] != -1) continue;

			if (i != Direction_LT && i != Direction_LB && i != Direction_RT && i != Direction_RB) continue;

			if (pItem->nNearMoveablePos[nDirectionNear[i][0]] != -1 && pItem->nNearMoveablePos[nDirectionNear[i][1]] != -1)
			{
				byte cbChoose = RandS() % 2;

				pItem->nNearMoveablePos[i] = pItem->nNearMoveablePos[nDirectionNear[i][cbChoose]];
			}
			else if (pItem->nNearMoveablePos[nDirectionNear[i][0]] != -1)
			{
				pItem->nNearMoveablePos[i] = pItem->nNearMoveablePos[nDirectionNear[i][0]];
			}
			else if (pItem->nNearMoveablePos[nDirectionNear[i][1]] != -1)
			{
				pItem->nNearMoveablePos[i] = pItem->nNearMoveablePos[nDirectionNear[i][1]];
			}
			else
			{
				bAllSets = false;
			}
		}

		if (bAllSets) break;
	}

	return true;
}

bool HasMoveableNeighbor(PSceneBlockInfo pBlock, int x, int y)
{
	int nPosDirections[Direction_Max][2] = {
		{ x + 0, y - 1 },
		{ x + 1, y - 1 },
		{ x + 1, y + 0 },
		{ x + 1, y + 1 },
		{ x + 0, y + 1 },
		{ x - 1, y + 1 },
		{ x - 1, y + 0 },
		{ x - 1, y - 1 }
	};

	int nOffset = PosToOffset(x, y, pBlock->nWidth);

	PSceneBlockItem pItem = &pBlock->pSceneBlockItems[nOffset];

	for (int i = 0; i < Direction_Max; i++)
	{
		if (nPosDirections[i][0] < 0 || nPosDirections[i][0] >= pBlock->nWidth ||
			nPosDirections[i][1] < 0 || nPosDirections[i][1] >= pBlock->nHeight)
		{
			continue;
		}

		if (pBlock->pSceneBlockItems[nOffset].nNearMoveablePos[i] != -1)
		{
			//按理不应该进入此逻辑 后面删除
			ErrorLog(TEXT("地图信息[%d] 加载失败，逻辑错误！"), pBlock->uResId);
			continue;
		}

		int nOffsetNeighbor = PosToOffset(nPosDirections[i][0], nPosDirections[i][1], pBlock->nWidth);

		for (int j = 0; j < Direction_Max; j++)
		{
			if (pBlock->pSceneBlockItems[nOffsetNeighbor].nNearMoveablePos[j] != -1) return true;
		}
	}

	return false;
}

void UpdateSelfMoveableWithNeighbor(PSceneBlockInfo pBlock, int x, int y)
{
	int nPosDirections[Direction_Max][2] = {
		{ x + 0, y - 1 },
		{ x + 1, y - 1 },
		{ x + 1, y + 0 },
		{ x + 1, y + 1 },
		{ x + 0, y + 1 },
		{ x - 1, y + 1 },
		{ x - 1, y + 0 },
		{ x - 1, y - 1 }
	};

	int nDirectionReverse[Direction_Max] = {
		Direction_B,
		Direction_LB,
		Direction_L,
		Direction_LT,
		Direction_T,
		Direction_RT,
		Direction_R,
		Direction_RB
	};

	int nOffset = PosToOffset(x, y, pBlock->nWidth);

	PSceneBlockItem pItem = &pBlock->pSceneBlockItems[nOffset];

	for (int i = 0; i < Direction_Max; i++)
	{
		if (nPosDirections[i][0] < 0 || nPosDirections[i][0] >= pBlock->nWidth ||
			nPosDirections[i][1] < 0 || nPosDirections[i][1] >= pBlock->nHeight)
		{
			continue;
		}

		//如果邻格已经设置，则跳过该邻格
		if (pBlock->pSceneBlockItems[nOffset].nNearMoveablePos[i] != -1)
		{
			//按理不应该进入此逻辑 后面删除
			ErrorLog(TEXT("地图信息[%d] 加载失败，逻辑错误！"), pBlock->uResId);
			continue;
		}

		int nOffsetNeighbor = PosToOffset(nPosDirections[i][0], nPosDirections[i][1], pBlock->nWidth);

		if (pBlock->pSceneBlockItems[nOffsetNeighbor].cbForbidMove == 0)
		{
			//按理不应该进入此逻辑 后面删除
			ErrorLog(TEXT("地图信息[%d] 加载失败，逻辑错误！"), pBlock->uResId);
			continue;
		}

		//判断邻格对应相反坐标是否设置了可行
		if (pBlock->pSceneBlockItems[nOffsetNeighbor].nNearMoveablePos[nDirectionReverse[i]] != -1)
		{
			pBlock->pSceneBlockItems[nOffset].nNearMoveablePos[i] = pBlock->pSceneBlockItems[nOffsetNeighbor].nNearMoveablePos[nDirectionReverse[i]];
		}
	}
}

void BuildSceneBlockInfo(PSceneBlockInfo pBlock)
{
	int nWidth = pBlock->nWidth;
	int nHeight = pBlock->nHeight;

	int nSize = nWidth * nHeight;

	uint uBufferSize = nSize * sizeof(int);

	int* pBlockOffsets = (int*)GetTemploryBuffer(uBufferSize);
	uint uBlockOffsets = 0;

	PSceneBlockItem pBlockItem = pBlock->pSceneBlockItems;

	//首先遍历所有可行点，设置其自身可行点，与邻格可行点
	for (int nOffset = 0; nOffset < nSize; nOffset++)
	{
		if (pBlockItem[nOffset].cbForbidMove != 0) continue;

		int nPosX = nOffset % nWidth;
		int nPosY = nOffset / nWidth;

		UpdateSelfAndNeighborMoveable(pBlock, nPosX, nPosY);

		pBlockOffsets[uBlockOffsets] = nOffset;
		uBlockOffsets++;
	}

	if (uBlockOffsets == 0)
	{
		//失败
		ErrorLog(TEXT("地图信息[%d] 加载失败，可行区域未找到！"), pBlock->uResId);
		return;
	}

	//生成随机坐标
	for (int nOffset = 0; nOffset < nSize; nOffset++)
	{
		for (int i = 0; i < Direction_Max; i++)
		{
			pBlockItem[nOffset].nRandMoveablePos[i] = pBlockOffsets[RandS() % uBlockOffsets];
		}
	}

	uBlockOffsets = 0;

	//然后开始处理剩余坐标点，先处理周围有可行点的坐标点
	for (int nOffset = 0; nOffset < nSize; nOffset++)
	{
		int nPosX = nOffset % nWidth;
		int nPosY = nOffset / nWidth;

		if (UpdateSelfMoveable(pBlock, nPosX, nPosY) == false)
		{
			//将该坐标收集，后续只处理此类坐标
			pBlockOffsets[uBlockOffsets] = nOffset;
			uBlockOffsets++;
		}
	}

	//然后处理周围没有可行点的坐标点
	uBufferSize = uBlockOffsets * sizeof(int);
	int* pBlockOffsetsEx = (int *)GetTemploryBufferEx(uBufferSize);
	uint uBlockOffsetsEx = 0;

	while (true)
	{
		//首先将邻格有可行坐标的坐标筛选出来
		uBlockOffsetsEx = 0;

		for (uint i = 0; i < uBlockOffsets; i++)
		{
			if (pBlockOffsets[i] == -1) continue;

			int nPosX = pBlockOffsets[i] % nWidth;
			int nPosY = pBlockOffsets[i] / nWidth;

			if (HasMoveableNeighbor(pBlock, nPosX, nPosY) == false) continue;
			
			pBlockOffsetsEx[uBlockOffsetsEx] = pBlockOffsets[i];
			uBlockOffsetsEx++;

			pBlockOffsets[i] = -1;
		}

		//然后将这些坐标全部设置
		for (uint i = 0; i < uBlockOffsetsEx; i++)
		{
			int nPosX = pBlockOffsetsEx[i] % nWidth;
			int nPosY = pBlockOffsetsEx[i] / nWidth;

			UpdateSelfMoveableWithNeighbor(pBlock, nPosX, nPosY);
		}

		if (uBlockOffsetsEx == 0) break;
	}


	//最后，校验一次数据
	bool bValid = true;

	for (int nOffset = 0; nOffset < nSize; nOffset++)
	{
		for (int i = 0; i < Direction_Max; i++)
		{
			if (pBlockItem[nOffset].nRandMoveablePos[i] == -1 ||
				pBlockItem[nOffset].nNearMoveablePos[i] == -1)
			{
				bValid = false;
				break;


			}
		}

		if (bValid == false) break;
	}

	if (bValid == false)
	{
		ErrorLog(TEXT("地图信息[%d] 加载失败，数据校验失败，检查代码逻辑！"), pBlock->uResId);
	}
}

void LoadStartPoints(XMLElement* pXmlConfig, PSceneConfig pSceneConfig)
{
	XMLElement* pXmlStartPoints = pXmlConfig->FirstChildElement("StartPoints");

	if (pXmlStartPoints == NULL) return;

	for (XMLElement* pXmlItem = pXmlStartPoints->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
		if (pSceneConfig->uStartPointCount >= GameSceneStartPointCount) break;

		PGameVec3 pPos = &pSceneConfig->startPoints[pSceneConfig->uStartPointCount];

		pPos->x = pXmlItem->IntAttribute("x", -1);
		pPos->y = pXmlItem->IntAttribute("y", -1);
		pPos->z = pXmlItem->IntAttribute("r", -1);

		pSceneConfig->uStartPointCount++;
	}
}

void LoadSafeAreas(XMLElement* pXmlConfig, PSceneConfig pSceneConfig)
{
	XMLElement* pXmlSafeAreas = pXmlConfig->FirstChildElement("SafeAreas");

	if (pXmlSafeAreas == NULL) return;

	for (XMLElement* pXmlItem = pXmlSafeAreas->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
		if (pSceneConfig->uSafeAreaCount >= GameSceneStartPointCount) break;

		PGameVec4 pVec = &pSceneConfig->safeAreas[pSceneConfig->uSafeAreaCount];

		pVec->x = pXmlItem->IntAttribute("ltx", -1);
		pVec->y = pXmlItem->IntAttribute("lty", -1);
		pVec->z = pXmlItem->IntAttribute("rbx", -1);
		pVec->w = pXmlItem->IntAttribute("rby", -1);

		pSceneConfig->uSafeAreaCount++;
	}

	return;
}

bool LoadSceneBlockInfo(PSceneBlockInfo pBlock, uint uResId)
{
	wchar sFilePath[PathNameLen] = { 0 };
	swprintf_s(sFilePath, Configures_Maps_FileFormats, uResId);

	FileSystem::File sceneFile;

	if (sceneFile.OpenFile(sFilePath, TEXT("rb")) == false)
	{
		ErrorLog(TEXT("地图信息[%s] 加载失败，文件打开失败！"), sFilePath);
		return false;
	}

	uint64 u64Read = sizeof(GameMapHead);

	GameMapHead head = { 0 };

	if (sceneFile.Read((pbyte)&head, 0, u64Read, true) == false)
	{
		ErrorLog(TEXT("地图信息[%s] 加载失败，地图头信息读取失败！"), sFilePath);
		return false;
	}

	if (head.nWidth <= 0 || head.nWidth > GameMapWidthMax ||
		head.nHeight <= 0 || head.nHeight > GameMapHeightMax)
	{
		ErrorLog(TEXT("地图信息[%s] 加载失败，文件头校验失败！"), sFilePath);
		return false;
	}

	int nSize = head.nWidth * head.nHeight;

	pBlock->pSceneBlockItems = GNew SceneBlockItem[nSize];

	if (pBlock->pSceneBlockItems == NULL)
	{
		ErrorLog(TEXT("地图信息[%s] 加载失败，内存分配失败！"), sFilePath);
		return true;
	}

	u64Read = nSize * sizeof(GameMapBlockInfo);

	PGameMapBlockInfo pMapBlocks = (PGameMapBlockInfo)GetTemploryBuffer(u64Read);

	uint64 u64Offset = sizeof(GameMapHead);

	if (sceneFile.Read((pbyte)pMapBlocks, u64Offset, u64Read, true) == false)
	{
		ErrorLog(TEXT("地图信息[%s] 加载失败，地图块信息读取失败！"), sFilePath);

		SafeDeleteArray(pBlock->pSceneBlockItems);
		return false;
	}

	for (int i = 0; i < nSize; i++)
	{
		int nPosX = i % head.nWidth;
		int nPosY = i / head.nWidth;

		PSceneBlockItem pItem = &pBlock->pSceneBlockItems[i];

		pItem->cbForbidMove = pMapBlocks[i].cbForbidMove;

		for (int j = 0; j < Direction_Max; j++)
		{
			pItem->nRandMoveablePos[j] = -1;
			pItem->nNearMoveablePos[j] = -1;
		}
	}

	pBlock->nWidth = head.nWidth;
	pBlock->nHeight = head.nHeight;

	pBlock->uResId = uResId;
	pBlock->cbLoad = 1;

	BuildSceneBlockInfo(pBlock);

	return true;
}

void UnLoadGameSceneBlocks(GameGlobalData* pGlobalData)
{
	for (int i = 0; i < GameSceneBlockSize; i++)
	{
		SafeDeleteArray(pGlobalData->m_SceneBlockInfo[i].pSceneBlockItems);
	}

	ZeroMemory(pGlobalData->m_SceneBlockInfo, sizeof(pGlobalData->m_SceneBlockInfo));
}


bool LoadGameSceneConfigs(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Scene_SceneInfo);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlSceneInfo = pXmlRoot->FirstChildElement("SceneInfo"); pXmlSceneInfo != NULL; pXmlSceneInfo = pXmlSceneInfo->NextSiblingElement("SceneInfo"))
	{
#define SceneInfo_Id				"id"
#define SceneInfo_ResId				"resid"
#define SceneInfo_EndlessResId		"endlessresid"
#define SceneInfo_Name				"name"
#define SceneInfo_CrossBits			"crossbits"
#define SceneInfo_IsSafeMap			"issafemap"
#define SceneInfo_EndlessMap		"endlessmap"
#define SceneInfo_BroadcastRoles	"broadcastroles"
#define SceneInfo_SceneGroup		"scenegroup"

		SceneConfig cfg;
		ZeroMemory(&cfg, sizeof(cfg));

		cfg.uSceneId = pXmlSceneInfo->UnsignedAttribute(SceneInfo_Id, 0);
		cfg.uResId = pXmlSceneInfo->UnsignedAttribute(SceneInfo_ResId, 0);
		cfg.uEndlessResId = pXmlSceneInfo->UnsignedAttribute(SceneInfo_EndlessResId, 0);
		pXmlSceneInfo->Attribute(SceneInfo_Name, (wchar*)cfg.sName, GameMapNameLen);
		cfg.uCrossBits = pXmlSceneInfo->UnsignedAttribute(SceneInfo_CrossBits, 0);
		cfg.cbSafeMap = pXmlSceneInfo->UnsignedAttribute(SceneInfo_IsSafeMap, 0);
		cfg.cbEndlessMap = pXmlSceneInfo->UnsignedAttribute(SceneInfo_EndlessMap, 0);
		cfg.cbBroadcastOtherRole = pXmlSceneInfo->UnsignedAttribute(SceneInfo_BroadcastRoles, 0);
		cfg.uSceneGroup = pXmlSceneInfo->UnsignedAttribute(SceneInfo_SceneGroup, 0);

		LoadSafeAreas(pXmlSceneInfo, &cfg);
		LoadStartPoints(pXmlSceneInfo, &cfg);

		if (IsValidMapId(cfg.uSceneId) == false)
		{
			ErrorLog(TEXT("地图[%d]加载失败，无效Id"), cfg.uSceneId);
			return false;
		}

		if (cfg.uResId <= 0 || cfg.uResId > GameSceneBlockSize)
		{
			ErrorLog(TEXT("地图[%d]加载失败，无效资源Id"), cfg.uSceneId);
			return false;
		}

		if (cfg.sName[0] == 0)
		{
			ErrorLog(TEXT("地图[%d]加载失败，名字不正确"), cfg.uSceneId);
			return false;
		}

		if (cfg.cbEndlessMap)
		{
			cfg.pBlockInfoEndless = pGlobalData->GetSceneBlockInfo(cfg.uEndlessResId);

			if (cfg.pBlockInfoEndless == NULL)
			{
				ErrorLog(TEXT("地图[%d]加载失败，无尽地图资源不存在"), cfg.uSceneId);
				return false;
			}
		}

		cfg.pBlockInfo = pGlobalData->GetSceneBlockInfo(cfg.uResId);
		
		if (cfg.pBlockInfo == NULL)
		{
			ErrorLog(TEXT("地图[%d]加载失败，地图资源不存在"), cfg.uSceneId);
			return false;
		}

		if (cfg.uSceneGroup != 0 && IsValidMapGroupId(cfg.uSceneGroup) == false)
		{
			ErrorLog(TEXT("地图[%d]加载失败，无效分组"), cfg.uSceneId);
			return false;
		}

		PSceneConfig pConfig = &pGlobalData->m_SceneConfig[cfg.uSceneId - 1];

		if (pConfig->uSceneId != 0)
		{
			ErrorLog(TEXT("地图[%d]加载失败，Id重复"), cfg.uSceneId);
			return false;
		}

		*pConfig = cfg;
	}

	return true;
}

void UnLoadGameSceneConfigs(GameGlobalData* pGlobalData)
{
	ZeroMemory(pGlobalData->m_SceneConfig, sizeof(pGlobalData->m_SceneConfig));
}


bool LoadSceneMonGenRule(GameGlobalData* pGlobalData, XMLElement* pXmlMap, PSceneMonGenRule pRule)
{
	uint uCount = 0;

	for (XMLElement* pXmlItem = pXmlMap->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
#define SceneMonGenRule_Item_MonDBId				"mondbid"
#define SceneMonGenRule_Item_Name					"name"
#define SceneMonGenRule_Item_PosX					"x"
#define SceneMonGenRule_Item_PosY					"y"
#define SceneMonGenRule_Item_Range					"range"
#define SceneMonGenRule_Item_Count					"count"
#define SceneMonGenRule_Item_RefreshOnGen			"refreshongen"
#define SceneMonGenRule_Item_RefreshInterval		"refreshinterval"
#define SceneMonGenRule_Item_RefreshTimes			"refreshtimes"

		SceneMonGenItem item = { 0 };

		item.uMonDBId = pXmlItem->IntAttribute(SceneMonGenRule_Item_MonDBId);

		pXmlItem->Attribute(SceneMonGenRule_Item_Name, item.sName, GameUnitNameLen);

		item.vecPos.x = pXmlItem->IntAttribute(SceneMonGenRule_Item_PosX, -1);
		item.vecPos.y = pXmlItem->IntAttribute(SceneMonGenRule_Item_PosY, -1);
		item.vecPos.z = pXmlItem->IntAttribute(SceneMonGenRule_Item_Range, -1);

		item.uCount = pXmlItem->IntAttribute(SceneMonGenRule_Item_Count, 0);

		item.cbRefreshOnGen = pXmlItem->IntAttribute(SceneMonGenRule_Item_RefreshOnGen, 0);
		item.uRefreshInterval = pXmlItem->IntAttribute(SceneMonGenRule_Item_RefreshInterval, 0);
		item.uRefreshTimes = pXmlItem->IntAttribute(SceneMonGenRule_Item_RefreshTimes, 0);

		PMonDBInfo pInfo = pGlobalData->GetMonsterDBInfo(item.uMonDBId);

		if (pInfo == NULL || item.uCount == 0)
		{
			ErrorLog(TEXT("地图[%d]刷怪配置[%d]错误，怪物ID[%d]无效"), pRule->uSceneId, uCount, item.uMonDBId);
			return false;
		}

		if (uCount >= pRule->uSize)
		{
			ErrorLog(TEXT("地图[%d]刷怪配置[%d]错误，配置数量[%d]不正确"), pRule->uSceneId, uCount, pRule->uSize);
			return false;
		}

		PSceneMonGenItem pItem = &pRule->pItems[uCount];

		if (pItem->uMonDBId != 0)
		{
			ErrorLog(TEXT("地图[%d]刷怪配置[%d]错误，怪物ID[%d]无效"), pRule->uSceneId, uCount, item.uMonDBId);
			return false;
		}

		*pItem = item;

		uCount++;
	}

	return true;
}

bool LoadSceneMonGenRule(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Scene_SceneMonGenRule);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlMap = pXmlRoot->FirstChildElement("Map"); pXmlMap != NULL; pXmlMap = pXmlMap->NextSiblingElement("Map"))
	{
#define SceneMonGenRule_Map_MapId				"mapid"

		uint uMapId = pXmlMap->IntAttribute(SceneMonGenRule_Map_MapId, 0);
		uint uSize = xmlHelper.GetChildElementCount(pXmlMap, "Item");

		if (IsValidMapId(uMapId) == false)
		{
			ErrorLog(TEXT("地图[%d]刷怪配置错误，无效地图Id"), uMapId);
			return false;
		}

		PSceneMonGenRule pRule = &pGlobalData->m_SceneMonGenRule[uMapId - 1];

		if (pRule->uSceneId != 0)
		{
			ErrorLog(TEXT("地图[%d]刷怪配置错误，重复配置"), uMapId);
			return false;
		}

		if (uSize > 0)
		{
			pRule->pItems = GNew SceneMonGenItem[uSize];

			if (pRule->pItems == NULL)
			{
				ErrorLog(TEXT("地图[%d]刷怪配置错误，内存分配失败"), uMapId);
				return false;
			}

			ZeroMemory(pRule->pItems, sizeof(SceneMonGenItem) * uSize);

			pRule->uSceneId = uMapId;
			pRule->uSize = uSize;

			if (LoadSceneMonGenRule(pGlobalData, pXmlMap, pRule) == false)
			{
				return false;
			}
		}
	}

	return true;
}

void UnLoadSceneMonGenRule(GameGlobalData* pGlobalData)
{
	for (uint i = 0; i < GameSceneIdMax; i++)
	{
		SafeDeleteArray(pGlobalData->m_SceneMonGenRule[i].pItems);
	}

	ZeroMemory(pGlobalData->m_SceneMonGenRule, sizeof(pGlobalData->m_SceneMonGenRule));
}
