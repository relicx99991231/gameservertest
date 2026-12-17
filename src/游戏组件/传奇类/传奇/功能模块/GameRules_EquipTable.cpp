#include "../stdafx.h"



bool LoadEquipItemConfig(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Equip_EquipTable);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	for (XMLElement* pXmlItem = pXmlRoot->FirstChildElement("Item"); pXmlItem != NULL; pXmlItem = pXmlItem->NextSiblingElement("Item"))
	{
#define EquipTable_EquipConfigItem_Pos			"pos"
#define EquipTable_EquipConfigItem_Name			"name"
#define EquipTable_EquipConfigItem_Kind			"kinds"

		wchar sTemp[1024] = { 0 };

		EquipItemConfig item = { 0 };

		item.uPos = pXmlItem->IntAttribute(EquipTable_EquipConfigItem_Pos, 0);

		pXmlItem->Attribute(EquipTable_EquipConfigItem_Name, item.sName, GoodsNameLen);

		if (pXmlItem->Attribute(EquipTable_EquipConfigItem_Kind, sTemp, 1024))
		{
			NString::SplitString s;
			s.Load(sTemp, TEXT('|'));

			for (uint i = 0; i < EquipItemSupportKindsSize; i++)
			{
				item.uSupportKinds[item.uSupportCount] = (uint)s.GetNumber(0);

				if (item.uSupportKinds[item.uSupportCount] == 0) break;

				PGoodsConfigure pGoodsConfigure = pGlobalData->GetGoodsConfigure(item.uSupportKinds[item.uSupportCount]);

				if (pGoodsConfigure == NULL)
				{
					ErrorLog(TEXT("装备栏配置错误，装备位置[%d]支持物品类型[%d]未配置"), item.uPos, item.uSupportKinds[item.uSupportCount]);
					s.UnLoad();
					return false;
				}

				item.uSupportCount++;
			}

			s.UnLoad();
		}

		if (item.uPos <= 0 || item.uPos > UnitEquipSizeMax)
		{
			ErrorLog(TEXT("装备栏配置错误，装备位置[%d]无效"), item.uPos);
			return false;
		}

		if (pGlobalData->m_EquipItemConfig[item.uPos - 1].uPos != 0)
		{
			ErrorLog(TEXT("装备栏配置错误，装备位置[%d]重复配置"), item.uPos);
			return false;
		}
		
		pGlobalData->m_EquipItemConfig[item.uPos - 1] = item;
	}

	return true;
}

void UnLoadEquipItemConfig(GameGlobalData* pGlobalData)
{
	ZeroMemory(pGlobalData->m_EquipItemConfig, sizeof(pGlobalData->m_EquipItemConfig));
}

