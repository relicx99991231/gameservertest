#include "../stdafx.h"


bool LoadRoleGenRule(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Role_RoleGenRule);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	XMLElement* pXmlRoleGen = pXmlRoot->FirstChildElement("Rule");

	if (pXmlRoleGen == NULL)
	{
		ErrorLog(TEXT("角色创建规则配置错误，未找到对应配置"));
		return false;
	}

#define RoleGenRule_Rule_EquipTableId				"equiptableid"
#define RoleGenRule_Rule_LevelTableId				"leveltableid"
#define RoleGenRule_Rule_BagSize					"bagsize"
#define RoleGenRule_Rule_SkillSize					"skillsize"
#define RoleGenRule_Rule_StoreSize					"storesize"
#define RoleGenRule_Rule_DataVersion				"dataversion"
#define RoleGenRule_Rule_LevelDefault				"leveldefault"
#define RoleGenRule_Rule_BagUnLockSizeDefault		"bagunlockdefault"
#define RoleGenRule_Rule_BagUnLockSizeMax			"bagunlockmax"

	pGlobalData->m_RoleGenRule.uEquipTableId = pXmlRoleGen->IntAttribute(RoleGenRule_Rule_EquipTableId, 0);
	pGlobalData->m_RoleGenRule.uLevelTableId = pXmlRoleGen->IntAttribute(RoleGenRule_Rule_LevelTableId, 0);
	pGlobalData->m_RoleGenRule.uBagSize = pXmlRoleGen->IntAttribute(RoleGenRule_Rule_BagSize, 0);
	pGlobalData->m_RoleGenRule.uSkillSize = pXmlRoleGen->IntAttribute(RoleGenRule_Rule_SkillSize, 0);
	pGlobalData->m_RoleGenRule.uStoreSize = pXmlRoleGen->IntAttribute(RoleGenRule_Rule_StoreSize, 0);
	pGlobalData->m_RoleGenRule.uDataVersion = pXmlRoleGen->IntAttribute(RoleGenRule_Rule_DataVersion, 0);
	pGlobalData->m_RoleGenRule.u64LevelDefault = pXmlRoleGen->Int64Attribute(RoleGenRule_Rule_LevelDefault, 0);
	pGlobalData->m_RoleGenRule.uBagUnLockSizeDefault = pXmlRoleGen->IntAttribute(RoleGenRule_Rule_BagUnLockSizeDefault, 0);

	if (pGlobalData->m_RoleGenRule.uDataVersion == 0)
	{
		ErrorLog(TEXT("角色创建规则配置错误，版本配置错误"));
		return false;
	}

	if (pGlobalData->m_RoleGenRule.uEquipTableId != 0)
	{
		PEquipTable pEquipTable = pGlobalData->GetEquipTable(pGlobalData->m_RoleGenRule.uEquipTableId);

		if (pEquipTable == NULL)
		{
			ErrorLog(TEXT("角色创建规则配置错误，装备表未找到"));
			return false;
		}
	}

	if (pGlobalData->m_RoleGenRule.uLevelTableId != 0)
	{
		PLevelTable pLevelTable = pGlobalData->GetLevelTable(pGlobalData->m_RoleGenRule.uLevelTableId);

		if (pLevelTable == NULL)
		{
			ErrorLog(TEXT("角色创建规则配置错误，等级表未找到"));
			return false;
		}
	}

	if (pGlobalData->m_RoleGenRule.uBagUnLockSizeDefault == 0 || 
		pGlobalData->m_RoleGenRule.uBagUnLockSizeDefault > pGlobalData->m_RoleGenRule.uBagSize)
	{
		ErrorLog(TEXT("角色创建规则配置错误，背包解锁配置配置错误"));
		return false;
	}

	return true;
}

void UnLoadRoleGenRule(GameGlobalData* pGlobalData)
{
	ZeroMemory(&pGlobalData->m_RoleGenRule, sizeof(pGlobalData->m_RoleGenRule));
}

