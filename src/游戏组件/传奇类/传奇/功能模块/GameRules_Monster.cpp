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
#define MonsterDB_Mon_Model					"model"
#define MonsterDB_Mon_Sex					"sex"
#define MonsterDB_Mon_Name					"name"

#define MonsterDB_Mon_EventId				"eventid"
#define MonsterDB_Mon_Level					"level"
#define MonsterDB_Mon_LevelAffix			"levelaffix"

		MonDBInfo info = { 0 };

		info.uId = pXmlMon->IntAttribute(MonsterDB_Mon_Id, 0);

		info.base.uModelId = pXmlMon->IntAttribute(MonsterDB_Mon_Model, 0);
		info.base.cbSex = pXmlMon->IntAttribute(MonsterDB_Mon_Sex, 0);
		pXmlMon->Attribute(MonsterDB_Mon_Name, info.base.sName, GameUnitNameLen);

		info.uEventId = pXmlMon->IntAttribute(MonsterDB_Mon_EventId, 0);
		info.u64Level = pXmlMon->Int64Attribute(MonsterDB_Mon_Level, 0);
		info.uAffixId = pXmlMon->IntAttribute(MonsterDB_Mon_LevelAffix, 0);

		if (info.uId <= 0 || info.uId > MonDBSize)
		{
			ErrorLog(TEXT("怪物数据[%d]配置错误，无效索引"), info.uId);
			return false;
		}

		if (info.u64Level == 0)
		{
			ErrorLog(TEXT("怪物数据[%d]配置错误，无效等级"), info.uId);
			return false;
		}

		PAffixTable pTable = pGlobalData->GetAffixTable(info.uAffixId);

		if (pTable == NULL)
		{
			ErrorLog(TEXT("怪物数据[%d]配置错误，无效词缀表[%d]"), info.uId, info.uAffixId);
			return false;
		}

		PMonEventTable pETable = pGlobalData->GetMonEventTable(info.uEventId);

		if (pTable == NULL)
		{
			ErrorLog(TEXT("怪物数据[%d]配置错误，无效事件表[%d]"), info.uId, info.uEventId);
			return false;
		}

		PMonDBInfo pInfo = &pGlobalData->m_MonsterDB.dbs[info.uId - 1];

		if (pGlobalData->m_MonsterDB.dbs[info.uId - 1].uId != 0)
		{
			ErrorLog(TEXT("怪物数据[%d]配置错误，重复配置"), info.uId);
			return false;
		}

		pGlobalData->m_MonsterDB.dbs[info.uId - 1] = info;
	}

	return true;
}

void UnLoadMonsterDB(GameGlobalData* pGlobalData)
{
	ZeroMemory(&pGlobalData->m_MonsterDB, sizeof(pGlobalData->m_MonsterDB));
}









bool LoadMonEventRefresh(GameGlobalData* pGlobalData, XMLElement* pXmlEvent, PMonEventTable pEvent)
{
	XMLElement* pXmlRefresh = pXmlEvent->FirstChildElement("Refresh");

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

		bool bRet = LoadMonEventRefresh(pGlobalData, pXmlEvent, pEvent) &&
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



