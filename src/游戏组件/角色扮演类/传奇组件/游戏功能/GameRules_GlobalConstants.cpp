#include "../stdafx.h"


bool LoadGlobalConstantsScene(XMLElement* pXmlRoot, GameGlobalData * pGlobalData, PConstantScene pScene)
{
	XMLElement* pXmlScene = pXmlRoot->FirstChildElement("Scene");

	if (pXmlScene == NULL)
	{
		ErrorLog(TEXT("全局常量配置错误，未找到Scene配置"));
		return false;
	}

#define GlobalConstants_Scene_SceneThreadCount				"scenethreadcount"
#define GlobalConstants_Scene_SceneGroupCount				"scenegroupcount"

	pScene->uSceneNormalThreadCount = pXmlScene->IntAttribute(GlobalConstants_Scene_SceneThreadCount, 0);

	if (pScene->uSceneNormalThreadCount <= 0 ||
		pScene->uSceneNormalThreadCount > GameSceneThreadCountMax)
	{
		ErrorLog(TEXT("全局常量配置错误，SceneThreadCount配置错误"));
		return false;
	}

	return true;
}

bool LoadGlobalConstantsTransDoor(XMLElement* pXmlRoot, GameGlobalData * pGlobalData, PConstantTransDoor pTransDoor)
{
	XMLElement* pXmlTransDoor = pXmlRoot->FirstChildElement("TransDoor");

	if (pXmlTransDoor == NULL)
	{
		ErrorLog(TEXT("全局常量配置错误，未找到Scene配置"));
		return false;
	}

#define GlobalConstants_TransDoor_CanInterrupt				"caninterrupt"
#define GlobalConstants_TransDoor_AniTimeEffectOpen			"anitimeeffectopen"
#define GlobalConstants_TransDoor_AniTimeTransLeave			"anitimetransleave"
#define GlobalConstants_TransDoor_AniTimeTransing			"anitimetransing"
#define GlobalConstants_TransDoor_AniTimeTransEnter			"anitimetransenter"

	pTransDoor->cbCanInterrupt = pXmlTransDoor->IntAttribute(GlobalConstants_TransDoor_CanInterrupt, 0);
	pTransDoor->uAniTimeEffectOpen = pXmlTransDoor->IntAttribute(GlobalConstants_TransDoor_AniTimeEffectOpen, 0);
	pTransDoor->uAniTimeTransLeave = pXmlTransDoor->IntAttribute(GlobalConstants_TransDoor_AniTimeTransLeave, 0);
	pTransDoor->uAniTimeTransing = pXmlTransDoor->IntAttribute(GlobalConstants_TransDoor_AniTimeTransing, 0);
	pTransDoor->uAniTimeTransLeave = pXmlTransDoor->IntAttribute(GlobalConstants_TransDoor_AniTimeTransEnter, 0);

	return true;
}

bool LoadGlobalConstantsAI(XMLElement* pXmlRoot, GameGlobalData * pGlobalData, PConstantAI pAI)
{
	XMLElement* pXmlAI = pXmlRoot->FirstChildElement("AI");

	if (pXmlAI == NULL)
	{
		ErrorLog(TEXT("全局常量配置错误，未找到AI配置"));
		return false;
	}

#define GlobalConstants_AI_HardToMoveTime				"hardtommovetime"

	pAI->uHardToMoveTime = pXmlAI->IntAttribute(GlobalConstants_AI_HardToMoveTime, 0);

	return true;
}

bool LoadGlobalConstantsFight(XMLElement* pXmlRoot, GameGlobalData * pGlobalData, PConstantFight pFight)
{
	XMLElement* pXmlFight = pXmlRoot->FirstChildElement("Fight");

	if (pXmlFight == NULL)
	{
		ErrorLog(TEXT("全局常量配置错误，未找到Fight配置"));
		return false;
	}

#define GlobalConstants_Fight_AttackMinRange			"attackminrange"

	pFight->nAttackMinRange = pXmlFight->IntAttribute(GlobalConstants_Fight_AttackMinRange, 0);

	return true;
}

bool LoadGlobalConstantsEndlessTower(XMLElement* pXmlRoot, GameGlobalData * pGlobalData, PConstantEndlessTower pEndlessTower)
{
	XMLElement* pXmlEndlessTower = pXmlRoot->FirstChildElement("EndlessTower");

	if (pXmlEndlessTower == NULL)
	{
		ErrorLog(TEXT("全局常量配置错误，未找到EndlessTower配置"));
		return false;
	}

#define GlobalConstants_EndlessTower_LvGroupMonKillNeed	"lvgroupmonkillneed"
#define GlobalConstants_EndlessTower_LvGoodsNeed		"lvgoodsneed"

#define GlobalConstants_EndlessTower_RoleAliveTime		"rolealivetime"
#define GlobalConstants_EndlessTower_RefreshMonTime		"refreshmontime"
#define GlobalConstants_EndlessTower_ClearDeathMonTime	"cleardeathmontime"
#define GlobalConstants_EndlessTower_MonEscapeTime		"monescapetime"

	wchar sTemp[2048] = { 0 };

	if (pXmlEndlessTower->Attribute(GlobalConstants_EndlessTower_LvGroupMonKillNeed, sTemp, 2048))
	{
		NString::SplitString s;
		s.Load(sTemp, TEXT('|'));

		for (uint i = 0; i < MonGroupSize; i++)
		{
			uint uCount = (uint)s.GetNumber(0);
			pEndlessTower->uGroupMonKillNeed[i] = uCount;
		}

		s.UnLoad();
	}

	ZeroMemory(sTemp, sizeof(sTemp));

	if (pXmlEndlessTower->Attribute(GlobalConstants_EndlessTower_LvGoodsNeed, sTemp, 2048))
	{
		NString::SplitString s;
		s.Load(sTemp, TEXT('|'));

		for (uint i = 0; i < MonGroupSize; i++)
		{
			pEndlessTower->uGoodsNeed[i] = (uint)s.GetNumber(0);
			pEndlessTower->u64GoodsNeedCount[i] = s.GetNumber(0);
			
			if (IsValidGoodsId(pEndlessTower->uGoodsNeed[i]))
			{
				PGoodsDBInfo pGoods = pGlobalData->GetGoodsDBInfo(pEndlessTower->uGoodsNeed[i]);

				if (pGoods == NULL || pEndlessTower->u64GoodsNeedCount[i] == 0)
				{
					ErrorLog(TEXT("无尽塔常量配置错误，升级物品[%d]无效"), pEndlessTower->uGoodsNeed[i]);
					return false;
				}
			}
		}

		s.UnLoad();

		for (uint i = 0; i < LevelUpGoodsNeedSize; i++)
		{
			if (IsValidGoodsId(pEndlessTower->uGoodsNeed[i]) == false) continue;

			for (uint j = i + 1; j < LevelUpGoodsNeedSize; j++)
			{
				if (IsValidGoodsId(pEndlessTower->uGoodsNeed[j]) == false) continue;

				if (pEndlessTower->uGoodsNeed[i] == pEndlessTower->uGoodsNeed[j])
				{
					ErrorLog(TEXT("无尽塔常量配置错误，多个相同的升级物品[%d]"), pEndlessTower->uGoodsNeed[i]);
					return false;
				}
			}
		}
	}

	pEndlessTower->uRoleAliveTime = pXmlEndlessTower->IntAttribute(GlobalConstants_EndlessTower_RoleAliveTime, 0);
	pEndlessTower->uRefreshMonTime = pXmlEndlessTower->IntAttribute(GlobalConstants_EndlessTower_RefreshMonTime, 0);
	pEndlessTower->uClearDeathMonTime = pXmlEndlessTower->IntAttribute(GlobalConstants_EndlessTower_ClearDeathMonTime, 0);
	pEndlessTower->uMonEscapeTime = pXmlEndlessTower->IntAttribute(GlobalConstants_EndlessTower_MonEscapeTime, 0);

	return true;
}

bool LoadGlobalConstants(GameGlobalData* pGlobalData)
{
	XMLHelper xmlHelper;

	XMLElement* pXmlRoot = xmlHelper.OpenXML(Configures_Global_GlobalConstants);

	if (pXmlRoot == NULL)
	{
		return false;
	}

	bool bRet = LoadGlobalConstantsScene(pXmlRoot, pGlobalData, &pGlobalData->m_GlobalConstants.scene) &&
		LoadGlobalConstantsTransDoor(pXmlRoot, pGlobalData, &pGlobalData->m_GlobalConstants.transdoor) &&
		LoadGlobalConstantsAI(pXmlRoot, pGlobalData, &pGlobalData->m_GlobalConstants.ai) &&
		LoadGlobalConstantsFight(pXmlRoot, pGlobalData, &pGlobalData->m_GlobalConstants.fight) &&
		LoadGlobalConstantsEndlessTower(pXmlRoot, pGlobalData, &pGlobalData->m_GlobalConstants.endlesstower);

	return bRet;
}

void UnLoadGlobalConstants(GameGlobalData* pGlobalData)
{
	ZeroMemory(&pGlobalData->m_GlobalConstants, sizeof(pGlobalData->m_GlobalConstants));
}