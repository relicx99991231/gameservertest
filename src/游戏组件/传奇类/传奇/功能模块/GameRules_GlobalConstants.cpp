#include "../stdafx.h"


bool LoadGlobalConstantsScene(XMLElement* pXmlRoot, GameGlobalData * pGlobalData, PConstantScene pScene)
{
	XMLElement* pXmlScene = pXmlRoot->FirstChildElement("Scene");

	if (pXmlScene == NULL)
	{
		ErrorLog(TEXT("È«¾Ö³£Á¿ÅäÖÃ´íÎó£¬Î´ÕÒµ½SceneÅäÖÃ"));
		return false;
	}

#define GlobalConstants_Scene_SceneThreadNormalCount		"scenethreadnormalcount"
#define GlobalConstants_Scene_SceneThreadGroupCount			"scenethreadgroupcount"

#define GlobalConstants_Scene_BaseScene						"basescene"

#define GlobalConstants_Scene_BaseSceneRep					"basescenerep"


	wchar sTemp[1024] = { 0 };

	pScene->uSceneThreadNormalCount = pXmlScene->IntAttribute(GlobalConstants_Scene_SceneThreadNormalCount, 0);
	pScene->uSceneThreadGroupCount = pXmlScene->IntAttribute(GlobalConstants_Scene_SceneThreadGroupCount, 0);

	if (pXmlScene->Attribute(GlobalConstants_Scene_BaseScene, sTemp, 1024))
	{
		NString::SplitString s;
		s.Load(sTemp, TEXT('|'));

		for (uint i = 0; i < BaseSceneCount; i++)
		{
			pScene->uBaseScene[pScene->uBaseSceneSize] = (uint)s.GetNumber(0);

			PSceneConfig pCfg = pGlobalData->GetSceneConfig(pScene->uBaseScene[pScene->uBaseSceneSize]);
			
			if (pCfg == NULL)
			{
				ErrorLog(TEXT("È«¾ÖÅäÖÃ´íÎó£¬»ù´¡³¡¾°ÅäÖÃ[%d]ÎÞÐ§"), pScene->uBaseScene[pScene->uBaseSceneSize]);
				return false;
			}

			pScene->uBaseSceneSize++;
		}

		s.UnLoad();
	}

	pScene->cbBaseSceneRep = pXmlScene->IntAttribute(GlobalConstants_Scene_BaseSceneRep, 0);

	if (pScene->uSceneThreadNormalCount <= 0 ||
		pScene->uSceneThreadNormalCount > GameSceneThreadCountMax || 
		pScene->uSceneThreadGroupCount <= 0 ||
		pScene->uSceneThreadGroupCount > GameSceneThreadCountMax)
	{
		ErrorLog(TEXT("È«¾Ö³£Á¿ÅäÖÃ´íÎó£¬SceneThreadCountÅäÖÃ´íÎó"));
		return false;
	}

	return true;
}

bool LoadGlobalConstantsAI(XMLElement* pXmlRoot, GameGlobalData * pGlobalData, PConstantAI pAI)
{
	XMLElement* pXmlAI = pXmlRoot->FirstChildElement("AI");

	if (pXmlAI == NULL)
	{
		ErrorLog(TEXT("È«¾Ö³£Á¿ÅäÖÃ´íÎó£¬Î´ÕÒµ½AIÅäÖÃ"));
		return false;
	}

	return true;
}

bool LoadGlobalConstantsFight(XMLElement* pXmlRoot, GameGlobalData * pGlobalData, PConstantFight pFight)
{
	XMLElement* pXmlFight = pXmlRoot->FirstChildElement("Fight");

	if (pXmlFight == NULL)
	{
		ErrorLog(TEXT("È«¾Ö³£Á¿ÅäÖÃ´íÎó£¬Î´ÕÒµ½FightÅäÖÃ"));
		return false;
	}

#define GlobalConstants_Fight_AttackMinRange			"attackminrange"
#define GlobalConstants_Fight_ClearDeathMonTime			"cleardeathmontime"

	pFight->nAttackMinRange = pXmlFight->IntAttribute(GlobalConstants_Fight_AttackMinRange, 0);

	pFight->uClearDeathMonTime = pXmlFight->IntAttribute(GlobalConstants_Fight_ClearDeathMonTime, 0);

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
		LoadGlobalConstantsAI(pXmlRoot, pGlobalData, &pGlobalData->m_GlobalConstants.ai) &&
		LoadGlobalConstantsFight(pXmlRoot, pGlobalData, &pGlobalData->m_GlobalConstants.fight);

	return bRet;
}

void UnLoadGlobalConstants(GameGlobalData* pGlobalData)
{
	ZeroMemory(&pGlobalData->m_GlobalConstants, sizeof(pGlobalData->m_GlobalConstants));
}