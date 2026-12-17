#include "../stdafx.h"


bool LoadMonsterDB(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Monster_MonsterDB);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlMon = pXmlRoot->FirstChildElement("Mon"); pXmlMon != NULL; pXmlMon = pXmlMon->NextSiblingElement("Mon"))
	{
#define MonsterDB_Mon_Id					"id"
#define MonsterDB_Mon_Group					"group"
#define MonsterDB_Mon_Looks					"looks"
#define MonsterDB_Mon_WeaponEffect			"weaponeffects"
#define MonsterDB_Mon_Name					"name"

		uint uId = pXmlMon->IntAttribute(MonsterDB_Mon_Id, 0);
		uint uGroup = pXmlMon->IntAttribute(MonsterDB_Mon_Group, 0);
		uint uLooks = pXmlMon->IntAttribute(MonsterDB_Mon_Looks, 0);
		uint uWeaponEffects = pXmlMon->IntAttribute(MonsterDB_Mon_WeaponEffect, 0);
		

		if (uId <= 0 || uId > MonDBSize)
		{
			ErrorLog(TEXT("怪物数据[%d]配置错误，无效索引"), uId);
			return false;
		}

		if (uGroup <= 0 || uGroup > MonGroupSize)
		{
			ErrorLog(TEXT("怪物数据[%d]配置错误，无效分组"), uId);
			return false;
		}

		PMonDBInfo pInfo = &pGlobalData->m_MonsterDB.dbs[uId - 1];

		if (pInfo->uId != 0)
		{
			ErrorLog(TEXT("怪物数据[%d]配置错误，重复配置"), uId);
			return false;
		}

		pInfo->uId = uId;
		pInfo->uGroup = uGroup;
		pInfo->uLooksId = uLooks;
		pInfo->uWeaponEffects = uWeaponEffects;

		pXmlMon->Attribute(MonsterDB_Mon_Name, pInfo->sName, GameUnitNameLen);

		if (pInfo->sName[0] == 0)
		{
			ErrorLog(TEXT("怪物数据[%d]配置错误，怪物名无效"), uId);
			return false;
		}

		//数据加入分组

		if (pGlobalData->m_MonsterDB.uGroupDBSize[uGroup - 1] >= MonGroupDBSize)
		{
			ErrorLog(TEXT("怪物数据[%d]配置错误，分组内数据超过数量上限"), uId);
			return false;
		}

		pGlobalData->m_MonsterDB.pGroups[uGroup - 1][pGlobalData->m_MonsterDB.uGroupDBSize[uGroup - 1]] = pInfo;
		pGlobalData->m_MonsterDB.uGroupDBSize[uGroup - 1]++;
	}

	return true;
}

void UnLoadMonsterDB(GameGlobalData* pGlobalData)
{
	ZeroMemory(&pGlobalData->m_MonsterDB, sizeof(pGlobalData->m_MonsterDB));
}









bool LoadMonEventGen(GameGlobalData* pGlobalData, XMLElement* pXmlEvent, PMonEventTable pEvent)
{
	XMLElement* pXmlGen = pXmlEvent->FirstChildElement("Gen");

	if (pXmlGen == NULL)
	{
		ErrorLog(TEXT("怪物事件表[%d]配置错误，Gen配置未找到"), pEvent->uId);
		return false;
	}

#define MonsterEventTable_Gen_LevelAffixId					"levelaffix"


	pEvent->gen.uLevelAffixId = pXmlGen->IntAttribute(MonsterEventTable_Gen_LevelAffixId, 0);

	if (pEvent->gen.uLevelAffixId == 0)
	{
		ErrorLog(TEXT("怪物事件表[%d]配置错误，LevelAffixId未配置"), pEvent->uId);
		return false;
	}


	if (pEvent->gen.uLevelAffixId != 0)
	{
		PAffixTable pTable = pGlobalData->GetAffixTable(pEvent->gen.uLevelAffixId);

		if (pTable == NULL)
		{
			ErrorLog(TEXT("怪物事件表[%d]配置错误，LevelAffixId对应词缀表未找到"), pEvent->uId);
			return false;
		}
	}

	return true;
}

bool LoadMonEventAttacked(GameGlobalData* pGlobalData, XMLElement* pXmlEvent, PMonEventTable pEvent)
{
	XMLElement* pXmlAttacked = pXmlEvent->FirstChildElement("Attacked");

	if (pXmlAttacked != NULL)
	{
#define MonsterEventTable_Attacked_DropTableHitRate			"droptablehitrate"
#define MonsterEventTable_Attacked_DropTableId				"droptableid"


		pEvent->attacked.uDropTableHitRate = pXmlAttacked->IntAttribute(MonsterEventTable_Attacked_DropTableHitRate, 0);
		pEvent->attacked.uDropTableId = pXmlAttacked->IntAttribute(MonsterEventTable_Attacked_DropTableId, 0);

		if (pEvent->attacked.uDropTableHitRate != 0)
		{
			PDropTable pTable = pGlobalData->GetDropTable(pEvent->attacked.uDropTableId);

			if (pTable == NULL)
			{
				ErrorLog(TEXT("怪物事件表[%d]配置错误，uDropTableId对应爆率表[%d]未找到"), pEvent->uId, pEvent->attacked.uDropTableId);
				return false;
			}
		}
	}

	return true;
}

bool LoadMonEventDeath(GameGlobalData* pGlobalData, XMLElement* pXmlEvent, PMonEventTable pEvent)
{
	XMLElement* pXmlDeath = pXmlEvent->FirstChildElement("Death");

	if (pXmlDeath == NULL)
	{
		ErrorLog(TEXT("怪物事件表[%d]配置错误，Death配置未找到"), pEvent->uId);
		return false;
	}

#define MonsterEventTable_Death_DropTableId					"droptableid"
#define MonsterEventTable_Death_NextMonId					"nextmons"
#define MonsterEventTable_Death_NextMonWeight				"droptableid"
#define MonsterEventTable_Death_NextMonCount				"droptableid"

	pEvent->death.uDropTableId = pXmlDeath->IntAttribute(MonsterEventTable_Death_DropTableId, 0);

	PDropTable pTable = pGlobalData->GetDropTable(pEvent->death.uDropTableId);

	if (pTable == NULL)
	{
		ErrorLog(TEXT("怪物事件表[%d]配置错误，uDropTableId对应爆率表[%d]未找到"), pEvent->uId, pEvent->death.uDropTableId);
		return false;
	}

	return true;
}


bool LoadMonEventTable(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Monster_MonEventTable);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlEvent = pXmlRoot->FirstChildElement("Event"); pXmlEvent != NULL; pXmlEvent = pXmlEvent->NextSiblingElement("Event"))
	{
#define MonsterEventTable_Events_Id					"id"

		uint uId = pXmlEvent->IntAttribute(MonsterEventTable_Events_Id, 0);

		if (uId <= 0 || uId > MonEventTableSize)
		{
			ErrorLog(TEXT("怪物事件表[%d]配置错误，无效索引"), uId);
			return false;
		}

		PMonEventTable pEvent = &pGlobalData->m_MonEventTable[uId - 1];

		if (pEvent->uId != 0)
		{
			ErrorLog(TEXT("怪物事件表[%d]配置错误，重复配置"), uId);
			return false;
		}

		pEvent->uId = uId;

		bool bRet = LoadMonEventGen(pGlobalData, pXmlEvent, pEvent) &&
			LoadMonEventAttacked(pGlobalData, pXmlEvent, pEvent) &&
			LoadMonEventDeath(pGlobalData, pXmlEvent, pEvent);

		if (bRet == false)
		{
			return false;
		}
	}

	return true;
}

void UnLoadMonEventTable(GameGlobalData* pGlobalData)
{
	ZeroMemory(pGlobalData->m_MonEventTable, sizeof(pGlobalData->m_MonEventTable));
}




bool LoadSceneMonGenRule(GameGlobalData * pGlobalData, XMLElement* pXmlMap, PSceneMonGenRule pRule)
{
	uint uCount = 0;

	for (XMLElement* pXmlItem = pXmlMap->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
#define SceneMonGenRule_Item_MonDBId				"mondbid"
#define SceneMonGenRule_Item_MonGroupId				"mongropuid"
#define SceneMonGenRule_Item_EventId				"eventid"
#define SceneMonGenRule_Item_Name					"name"
#define SceneMonGenRule_Item_PosX					"posx"
#define SceneMonGenRule_Item_PosY					"posy"
#define SceneMonGenRule_Item_Range					"range"
#define SceneMonGenRule_Item_Count					"count"
#define SceneMonGenRule_Item_RefreshTime			"refreshtime"
#define SceneMonGenRule_Item_DeadRefresh			"deadrefresh"
#define SceneMonGenRule_Item_FirstUseTime			"firstrefreshusetime"

		PSceneMonGenItem pItem = &pRule->pItems[uCount];

		pItem->uMonDBId = pXmlItem->IntAttribute(SceneMonGenRule_Item_MonDBId);
		pItem->uMonGroupId = pXmlItem->IntAttribute(SceneMonGenRule_Item_MonGroupId);

		pItem->uEventId = pXmlItem->IntAttribute(SceneMonGenRule_Item_EventId);

		pXmlItem->Attribute(SceneMonGenRule_Item_Name, pItem->sName, GameUnitNameLen);

		pItem->nPosX = pXmlItem->IntAttribute(SceneMonGenRule_Item_PosX, -1);
		pItem->nPosY = pXmlItem->IntAttribute(SceneMonGenRule_Item_PosY, -1);
		pItem->nRange = pXmlItem->IntAttribute(SceneMonGenRule_Item_Range, -1);

		pItem->uCount = pXmlItem->IntAttribute(SceneMonGenRule_Item_Count);

		pItem->uRefreshTime = pXmlItem->IntAttribute(SceneMonGenRule_Item_RefreshTime);
		pItem->cbDeadRefresh = pXmlItem->IntAttribute(SceneMonGenRule_Item_DeadRefresh);
		pItem->cbFirstRefreshUseTime = pXmlItem->IntAttribute(SceneMonGenRule_Item_FirstUseTime);

		if (pItem->uMonDBId == 0 && pItem->uMonGroupId == 0)
		{
			ErrorLog(TEXT("地图[%d]刷怪配置[%d]错误，某些参数错误"), pRule->uSceneId, uCount);
			return false;
		}

		PMonDBInfo pInfo = pGlobalData->GetMonsterDBInfo(pItem->uMonDBId);
		PMonDBInfo pInfoGroup = pGlobalData->GetMonsterGroupDBInfo(pItem->uMonGroupId);
		PMonEventTable pTable = pGlobalData->GetMonEventTable(pItem->uEventId);

		if ((pInfo == NULL && pInfoGroup == NULL) ||
			pTable == NULL ||
			pItem->sName[0] == 0)
		{
			ErrorLog(TEXT("地图[%d]刷怪配置[%d]错误，某些参数错误"), pRule->uSceneId, uCount);
			return false;
		}

		pItem->cbValid = 1;

		uCount++;

		if (uCount >= pRule->uSize) break;
	}

	return true;
}

bool LoadSceneMonGenRule(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Monster_SceneMonGenRule);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlMap = pXmlRoot->FirstChildElement("Map"); pXmlMap != NULL; pXmlMap = pXmlMap->NextSiblingElement("Map"))
	{
#define SceneMonGenRule_Map_MapId				"mapid"
#define SceneMonGenRule_Map_Size				"size"

		uint uMapId = pXmlMap->IntAttribute(SceneMonGenRule_Map_MapId, 0);
		uint uSize = pXmlMap->IntAttribute(SceneMonGenRule_Map_Size, 0);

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
