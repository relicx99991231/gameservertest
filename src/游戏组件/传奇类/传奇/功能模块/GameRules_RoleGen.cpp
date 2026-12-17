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
		ErrorLog(TEXT("½ÇÉ«´´½¨¹æÔòÅäÖÃ´íÎó£¬Î´ÕÒµ½¶ÔÓ¦ÅäÖÃ"));
		return false;
	}

#define RoleGenRule_Rule_UnlockBagSize				"unlockbagsize"
#define RoleGenRule_Rule_UnlockStoreSize			"unlockstoresize"
#define RoleGenRule_Rule_DataVersion				"dataversion"
#define RoleGenRule_Rule_LevelDefault				"leveldefault"


	pGlobalData->m_RoleGenRule.uUnlockBagSize = pXmlRoleGen->IntAttribute(RoleGenRule_Rule_UnlockBagSize, 0);
	pGlobalData->m_RoleGenRule.uUnlockStoreSize = pXmlRoleGen->IntAttribute(RoleGenRule_Rule_UnlockStoreSize, 0);
	pGlobalData->m_RoleGenRule.uDataVersion = pXmlRoleGen->IntAttribute(RoleGenRule_Rule_DataVersion, 0);
	pGlobalData->m_RoleGenRule.u64LevelDefault = pXmlRoleGen->Int64Attribute(RoleGenRule_Rule_LevelDefault, 0);

	if (pGlobalData->m_RoleGenRule.uDataVersion == 0)
	{
		ErrorLog(TEXT("½ÇÉ«´´½¨¹æÔòÅäÖÃ´íÎó£¬°æ±¾ÅäÖÃ´íÎó"));
		return false;
	}

	if (pGlobalData->m_RoleGenRule.uUnlockBagSize == 0 ||
		pGlobalData->m_RoleGenRule.uUnlockBagSize > UnitBagSizeMax)
	{
		ErrorLog(TEXT("½ÇÉ«´´½¨¹æÔòÅäÖÃ´íÎó£¬±³°ü½âËøÅäÖÃÅäÖÃ´íÎó"));
		return false;
	}

	if (pGlobalData->m_RoleGenRule.uUnlockStoreSize > UnitStoreSizeMax)
	{
		ErrorLog(TEXT("½ÇÉ«´´½¨¹æÔòÅäÖÃ´íÎó£¬²Ö¿â½âËøÅäÖÃÅäÖÃ´íÎó"));
		return false;
	}

	return true;
}

void UnLoadRoleGenRule(GameGlobalData* pGlobalData)
{
	ZeroMemory(&pGlobalData->m_RoleGenRule, sizeof(pGlobalData->m_RoleGenRule));
}

