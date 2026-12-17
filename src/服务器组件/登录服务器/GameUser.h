/*****************************************************************
* File Name		: GameUser.h
* Description	: 
* Author		: 
* Date			: 2021-08-26 19:45:46
*****************************************************************/
#ifndef GameUser_H_2021_08_26_19_45_46
#define GameUser_H_2021_08_26_19_45_46


typedef struct UserInfo
{
	uint								uUserId;
	uint								uPlatformId;
	wchar								sAccount[AccountLen];
	wchar								sPhoneNum[PhoneNumLen];
	wchar								sPassword[PasswordLen];
	wchar								sNickName[NickNameLen];
	uint								uFaceId;

	wchar								sMachineId[MachineIdLen];
	byte								cbForbidLogin;

	byte								cbRobot;
	
	SCORE								lGameScore;
	SCORE								lGameDiamond;
}*PUserInfo;

typedef struct ConnInfo
{
	uint								uUserId;
	uint								uGateSocket;
	uint								uUserSocket;
	uint								uUserAddress;
}*PConnInfo;

class GameUser
{
private:
	UserInfo							m_UserInfo;
	ConnInfo							m_ConnInfo;

	uint64								m_u64TickLogin;
	uint64								m_u64TickLogout;

public:
	GameUser();
	~GameUser();

public:
	inline bool IsOnline() { return this->m_ConnInfo.uGateSocket != 0; }

	inline PUserInfo GetUserInfo() { return &this->m_UserInfo; }
	inline PConnInfo GetConnInfo() { return &this->m_ConnInfo; }

	inline uint GetUserId() { return this->m_UserInfo.uUserId; }
	inline uint GetIP() { return this->m_ConnInfo.uUserAddress; }

	inline bool IsForbidLogin() { return this->m_UserInfo.cbForbidLogin == 0 ? false : true; }
	inline bool IsSamePassword(wchar * sPassword) { return (wcsncmp(this->m_UserInfo.sPassword, sPassword, PasswordLen - 1) == 0); }
	bool IsSameEncryptedPassword(wchar* sPassword, int nKey);

	inline uint64 GetOnlineTime()
	{
		if (this->IsOnline()) return 0;

		uint64 u64TickCurrent = GetTickCount64R();

		return u64TickCurrent - this->m_u64TickLogin;
	}

#pragma warning(disable: 4996)
	inline void GetMachineId(wchar* sMachineId)
	{
		wcsncpy(sMachineId, this->m_UserInfo.sMachineId, MachineIdLen);
		sMachineId[MachineIdLen - 1] = 0;
	}

	inline void GetPhoneNum(wchar* sPhoneNum)
	{
		wcsncpy(sPhoneNum, this->m_UserInfo.sPhoneNum, PhoneNumLen);
		sPhoneNum[PhoneNumLen - 1] = 0;
	}

	inline void UpdateUserInfo(PUserInfo pUserInfo) { this->m_UserInfo = *pUserInfo; }

	inline void UpdateConnInfo(PConnInfo pConnInfo)
	{
		if (pConnInfo)
		{
			this->m_ConnInfo = *pConnInfo;
			this->m_ConnInfo.uUserId = this->GetUserId();
		}
		else
		{
			ZeroMemory(&this->m_ConnInfo, sizeof(this->m_ConnInfo));
		}
	}

	inline void UpdateMachineId(wchar* sMachineId)
	{
		wcsncpy_s(this->m_UserInfo.sMachineId, sMachineId, MachineIdLen);
	}
#pragma warning(default: 4996)

	void OnOnline(ConnInfo* pConnInfo);

	void OnOffline(bool bClearGateInfo = true);

	bool IsSameConn(PConnInfo pConnInfo)
	{
		if (this->m_ConnInfo.uUserId != 0 &&
			this->m_ConnInfo.uUserId == pConnInfo->uUserId &&
			this->m_ConnInfo.uGateSocket == pConnInfo->uGateSocket &&
			this->m_ConnInfo.uUserSocket == pConnInfo->uUserSocket)
		{
			return true;
		}

		return false;
	}

	void SendUserLoginSuccess();
};









typedef HashTable<uint, GameUser*>			UserIdMap;
typedef HashTable<HString, GameUser*>		UserStringMap;


class GameUserManager
{
private:
	UserIdMap								m_mapUsersId;
	UserStringMap							m_mapUsersPhoneNum;
	UserStringMap							m_mapUsersAccount;

public:
	GameUserManager();
	~GameUserManager();

public:
	static GameUserManager* GetInstance();

	bool Initialize();

public:
	void UpdateAccountTable(pwchar sAccount, GameUser* pUser);
	void UpdatePhoneNumTable(pwchar sPhoneNum, GameUser* pUser);
	GameUser* OnUserInfoUpdate(PUserInfo pUserInfo);

public:
	GameUser* FindUserId(uint uUserId);
	GameUser* FindUserAccount(pwchar sAccount);
	GameUser* FindUserPhoneNum(pwchar sPhoneNum);
};











#endif
