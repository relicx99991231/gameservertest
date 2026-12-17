#include "stdafx.h"

ClientGame::ClientGame()
{
	this->m_uConnId = 0;
	this->m_pBindParameter = NULL;

	this->m_pClientLogin = NULL;
}

ClientGame::~ClientGame()
{

}

void ClientGame::Init(uint uConnId)
{
	this->m_uConnId = uConnId;

	this->InitAllEventModule();
}

void ClientGame::InitAllEventModule()
{
	this->InitConnEvent();
	this->InitLoginEvent();
	this->InitNoticeEvent();
}

void ClientGame::InitConnEvent()
{
	//初始化连接功能
	auto pfnRequest = [=]() {
		InfoLog(TEXT("机器人[%s] 正在连接游戏网关[%s:%d]"), this->m_pClientLogin->m_sAccount, this->m_pClientLogin->m_sRemoteAddress, this->m_pClientLogin->m_usGameGatePort);

		if (NetworkEngine->Connect(this->m_pClientLogin->m_sRemoteAddress, this->m_pClientLogin->m_usGameGatePort, this->m_uConnId) == false)
		{
			return false;
		}

		return true;
	};

	auto pfnResponse = [=](ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize) {

		if (usMainId == 1)
		{
			this->m_pBindParameter = (PBindParameter)pvData;

			ErrorLog(TEXT("机器人[%s] 与游戏网关连接成功"), this->m_pClientLogin->m_sAccount);

			this->m_connEventModule.OnRequestSuccess();

			this->m_loginEventModule.Reset();
			this->m_noticeEventModule.Reset();
		}
		else
		{
			if (this->IsQuiting())
			{
				this->m_cgs = CGS_None;
				ErrorLog(TEXT("机器人[%s] 与游戏网关[%s:%d]的连接中断..."), this->m_pClientLogin->m_sAccount, this->m_pClientLogin->m_sRemoteAddress, this->m_pClientLogin->m_usGameGatePort);
			}
			else
			{
				if (this->m_connEventModule.IsNeedReRequest())
				{
					ErrorLog(TEXT("机器人[%s] 与游戏网关[%s:%d]的连接中断，稍后将进行重连..."), this->m_pClientLogin->m_sAccount, this->m_pClientLogin->m_sRemoteAddress, this->m_pClientLogin->m_usGameGatePort);
				}
				else
				{
					ErrorLog(TEXT("机器人[%s] 与游戏网关[%s:%d]的连接中断..."), this->m_pClientLogin->m_sAccount, this->m_pClientLogin->m_sRemoteAddress, this->m_pClientLogin->m_usGameGatePort);
				}
			}

			

			this->m_connEventModule.OnRequestFailure();
		}

		return true;
	};

	this->m_connEventModule.Init(TEXT("游戏连接模块"), pfnRequest, pfnResponse, true, StatusTime_ReConnect);
}

void ClientGame::InitLoginEvent()
{
	//初始化登录功能
	auto pfnRequest = [=]() {
		SubGSLoginReq_RoleLogin Req;
		ZeroMemory(&Req, sizeof(Req));

		Req.uUserId = this->m_pClientLogin->m_uRoleId;
#pragma warning(disable: 4996)
		wcsncpy((wchar*)(Req.sMachineId), this->m_pClientLogin->m_sMachineId, MachineIdLen);
		CopyMemory(Req.cbGameKey, this->m_pClientLogin->m_GameKey.cbGameKey, GameKeyLength);
#pragma warning(default: 4996)

		Debug2Log(TEXT("机器人[%s] 正在请求进入游戏"), this->m_pClientLogin->m_sAccount);

		return this->SendData(MainId_GS_Login, SubId_GS_Login_Req_RoleLogin, &Req, sizeof(Req));
	};

	auto pfnResponse = [=](ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize) {

		if (usMainId != MainId_GS_Login) return false;

		bool bRet = false;

		switch (usSubId)
		{
		case SubId_GS_Login_Rep_RoleLoginSuccess:
			{
				bRet = this->OnLoginMessageRoleLoginSuccess(pvData, usDataSize);
			}
			break;
		case SubId_GS_Login_Rep_RoleLoginFailure:
			{
				bRet = this->OnLoginMessageRoleLoginFailure(pvData, usDataSize);
			}
			break;
		case SubId_GS_Login_Rep_RoleLoginWaiting:
			{
				bRet = this->OnLoginMessageRoleLoginWaiting(pvData, usDataSize);
			}
			break;
		case SubId_GS_Login_Rep_RoleLoginOtherPlace:
			{
				bRet = this->OnLoginMessageRoleLoginOtherPlace(pvData, usDataSize);
			}
			break;
		case SubId_GS_Login_Rep_RoleAuthInvalidate:
			{
				bRet = this->OnLoginMessageRoleAuthInvalidate(pvData, usDataSize);
			}
			break;
		}

		return bRet;
	};

	this->m_loginEventModule.Init(TEXT("进入游戏模块"), pfnRequest, pfnResponse, true, StatusTime_ReLoginGame);
}


void ClientGame::InitNoticeEvent()
{
	//初始化登录功能
	auto pfnRequest = [=]() {
		return true;
	};

	auto pfnOnNoticeRoleMessage = [=](ushort usSubId, pvoid pvData, ushort usDataSize) {

		bool bRet = false;

		switch (usSubId)
		{
		case SubId_GS_GameRole_Notice_RoleBaseInfo:
			{
				bRet = this->OnRoleMessageRoleBaseInfo(pvData, usDataSize);
			}
			break;
		case SubId_GS_GameRole_Notice_RoleGoods:
			{
				bRet = this->OnRoleMessageRoleGoods(pvData, usDataSize);
			}
			break;
		case SubId_GS_GameRole_Notice_RoleSkill:
			{
				bRet = this->OnRoleMessageRoleSkill(pvData, usDataSize);
			}
			break;
		}

		return bRet;
	};

	auto pfnOnNoticeUnitMessage = [=](ushort usSubId, pvoid pvData, ushort usDataSize) {

		bool bRet = false;

		switch (usSubId)
		{
		case SubId_GS_GameUnit_Notice_Move:
			{
				bRet = this->OnUnitMessageNoticeMove(pvData, usDataSize);
			}
			break;
		case SubId_GS_GameUnit_Notice_Attack:
			{
				bRet = this->OnUnitMessageNoticeAttack(pvData, usDataSize);
			}
			break;
		case SubId_GS_GameUnit_Notice_UnitEnter:
			{
				bRet = this->OnUnitMessageNoticeUnitEnter(pvData, usDataSize);
			}
			break;
		case SubId_GS_GameUnit_Notice_UnitLeave:
			{
				bRet = this->OnUnitMessageNoticeUnitLeave(pvData, usDataSize);
			}
			break;
		case SubId_GS_GameUnit_Notice_UnitAlive:
			{
				bRet = this->OnUnitMessageNoticeUnitAlive(pvData, usDataSize);
			}
			break;
		case SubId_GS_GameUnit_Notice_UnitDeath:
			{
				bRet = this->OnUnitMessageNoticeUnitDeath(pvData, usDataSize);
			}
			break;
		}

		return bRet;
	};



	auto pfnResponse = [=, &pfnOnNoticeRoleMessage, &pfnOnNoticeUnitMessage](ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize) {

		bool bRet = false;

		switch (usMainId)
		{
		case MainId_GS_GameRole:
			{
				bRet = pfnOnNoticeRoleMessage(usSubId, pvData, usDataSize);
			}
			break;
		case MainId_GS_GameUnit:
			{
				bRet = pfnOnNoticeUnitMessage(usSubId, pvData, usDataSize);
			}
			break;
		case MainId_GS_GameFeatures:
			{

			}
			break;
		}


		return bRet;
	};

	this->m_noticeEventModule.Init(TEXT("消息通知模块"), pfnRequest, pfnResponse);
}



void ClientGame::Update(ClientLogin* pClientLogin)
{
	if (this->IsIdle() == false) return;

	this->m_pClientLogin = pClientLogin;

	this->InitAllEventModule();

	this->m_cgs = CGS_Gaming;
}

void ClientGame::OnConnect(PBindParameter pBindParameter)
{
	this->m_connEventModule.OnEvent(1, 0, pBindParameter, 0);
}

void ClientGame::OnDisconnect()
{
	this->m_connEventModule.OnEvent(0, 0, NULL, 0);
}

void ClientGame::OnTimerTick()
{
	if (this->IsGaming() == false) return;

	if (this->m_connEventModule.IsOk() == false)
	{
		this->m_connEventModule.TimerPulse();
		return;
	}

	if (this->m_loginEventModule.IsOk() == false)
	{
		this->m_loginEventModule.TimerPulse();
		return;
	}
}

bool ClientGame::OnMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	bool bRet = false;

	if (this->m_loginEventModule.OnEvent(usMainId, usSubId, pvData, usDataSize)) return true;
	if (this->m_noticeEventModule.OnEvent(usMainId, usSubId, pvData, usDataSize)) return true;

	if (bRet == false)
	{
		ErrorLog(TEXT("机器人[%s] 游戏消息[%d-%d-%d] return false"), this->m_pClientLogin->m_sAccount, usMainId, usSubId, usDataSize);
	}

	return bRet;
}


bool ClientGame::OnLoginMessageRoleLoginSuccess(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(SubGSLoginRep_LoginSuccess))
	{
		ErrorLog(TEXT("机器人[%s] 进入游戏消息错误，消息大小[%d]不正确"), this->m_pClientLogin->m_sAccount, usDataSize);
		return false;
	}

	PSubGSLoginRep_LoginSuccess pRep = (PSubGSLoginRep_LoginSuccess)pvData;

	this->m_loginEventModule.OnRequestSuccess();

	Debug2Log(TEXT("机器人[%s] 进入游戏成功"), this->m_pClientLogin->m_sAccount);

	return true;
}

bool ClientGame::OnLoginMessageRoleLoginFailure(pvoid pvData, ushort usDataSize)
{
	wchar sErrMsg[ErrMsgLen] = { 0 };
	ushort usLen = usDataSize / 2;

	if (usLen > ErrMsgLen) usLen = ErrMsgLen;

	wcsncpy_s(sErrMsg, (wchar*)pvData, usLen);

	ErrorLog(TEXT("机器人[%s] 进入游戏失败:%s"), this->m_pClientLogin->m_sAccount, sErrMsg);

	this->Disconnect();

	return true;
}

bool ClientGame::OnLoginMessageRoleLoginWaiting(pvoid pvData, ushort usDataSize)
{
	wchar sErrMsg[ErrMsgLen] = { 0 };
	ushort usLen = usDataSize / 2;

	if (usLen > ErrMsgLen) usLen = ErrMsgLen;

	wcsncpy_s(sErrMsg, (wchar*)pvData, usLen);

	ErrorLog(TEXT("机器人[%s] 数据尚未准备好，稍后再次尝试进入游戏"), this->m_pClientLogin->m_sAccount, sErrMsg);

	this->m_loginEventModule.OnRequestFailure();

	return true;
}

bool ClientGame::OnLoginMessageRoleLoginOtherPlace(pvoid pvData, ushort usDataSize)
{
	ErrorLog(TEXT("机器人[%s] 已被挤下线"), this->m_pClientLogin->m_sAccount);

	this->Disconnect();

	return true;
}

bool ClientGame::OnLoginMessageRoleAuthInvalidate(pvoid pvData, ushort usDataSize)
{
	ErrorLog(TEXT("机器人[%s] 认证信息已经失效"), this->m_pClientLogin->m_sAccount);

	this->m_pClientLogin->InvalidateGameKey();

	this->Disconnect();

	return true;
}

bool ClientGame::OnRoleMessageRoleBaseInfo(pvoid pvData, ushort usDataSize)
{
	Debug2Log(TEXT("收到基础信息"));
	return true;
}

bool ClientGame::OnRoleMessageRoleGoods(pvoid pvData, ushort usDataSize)
{
	Debug2Log(TEXT("收到物品信息"));
	return true;
}

bool ClientGame::OnRoleMessageRoleSkill(pvoid pvData, ushort usDataSize)
{
	Debug2Log(TEXT("收到技能信息"));
	return true;
}


bool ClientGame::OnUnitMessageNoticeMove(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(SubGSGameUnitNotice_Move))
	{
		ErrorLog(TEXT("单位移动消息错误，大小不正确"));
		return false;
	}

	PSubGSGameUnitNotice_Move pNotice = (PSubGSGameUnitNotice_Move)pvData;

	Debug1Log(TEXT("单位[%d-%d] 开始移动到坐标[%d.%d] 移动时间[%llu]"), 
		pNotice->uUnitKind, pNotice->uUnitId, 
		pNotice->vecNowPos.x, pNotice->vecNowPos.y, 
		pNotice->u64AnimationTime);

	return true;
}

bool ClientGame::OnUnitMessageNoticeAttack(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(SubGSGameUnitNotice_Attack))
	{
		ErrorLog(TEXT("单位攻击消息错误，大小不正确"));
		return false;
	}

	PSubGSGameUnitNotice_Attack pNotice = (PSubGSGameUnitNotice_Attack)pvData;

	Debug1Log(TEXT("单位[%d-%d] 开始攻击单位[%d-%d] 攻击次数[%d] 攻击伤害[%lld] 攻击时间[%llu] 目标生命值[%lld]"), 
		pNotice->uUnitKind, pNotice->uUnitId, 
		pNotice->uTargetKind, pNotice->uTargetId,
		pNotice->uAttackTimes,
		pNotice->n64AttackDamage,
		pNotice->u64AnimationTime,
		pNotice->n64HPTarget);

	return true;
}

bool ClientGame::OnUnitMessageNoticeUnitEnter(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(SubGSGameUnitNotice_UnitEnter))
	{
		ErrorLog(TEXT("单位进入消息错误，大小不正确"));
		return false;
	}

	PSubGSGameUnitNotice_UnitEnter pNotice = (PSubGSGameUnitNotice_UnitEnter)pvData;

	Debug1Log(TEXT("单位[%d-%d][%s] HP[%lld/%lld] 进入场景"), pNotice->uUnitKind, pNotice->uUnitId, pNotice->sUnitName, pNotice->n64HP, pNotice->n64HPMax);

	return true;
}

bool ClientGame::OnUnitMessageNoticeUnitLeave(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(SubGSGameUnitNotice_UnitLeave))
	{
		ErrorLog(TEXT("单位离开消息错误，大小不正确"));
		return false;
	}

	PSubGSGameUnitNotice_UnitLeave pNotice = (PSubGSGameUnitNotice_UnitLeave)pvData;

	Debug1Log(TEXT("单位[%d-%d] 离开场景"), pNotice->uUnitKind, pNotice->uUnitId);

	return true;
}

bool ClientGame::OnUnitMessageNoticeUnitAlive(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(SubGSGameUnitNotice_UnitAlive))
	{
		ErrorLog(TEXT("单位复活消息错误，大小不正确"));
		return false;
	}

	PSubGSGameUnitNotice_UnitAlive pNotice = (PSubGSGameUnitNotice_UnitAlive)pvData;

	Debug1Log(TEXT("单位[%d-%d] 在坐标[%d.%d] 携带生命值[%lld/%lld]复活"), pNotice->uUnitKind, pNotice->uUnitId, pNotice->vecPos.x, pNotice->vecPos.y, pNotice->n64HP, pNotice->n64HPMax);

	return true;
}

bool ClientGame::OnUnitMessageNoticeUnitDeath(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(SubGSGameUnitNotice_UnitDeath))
	{
		ErrorLog(TEXT("单位死亡消息错误，大小不正确"));
		return false;
	}

	PSubGSGameUnitNotice_UnitDeath pNotice = (PSubGSGameUnitNotice_UnitDeath)pvData;

	Debug1Log(TEXT("单位[%d-%d] 死亡"), pNotice->uUnitKind, pNotice->uUnitId);

	return true;
}