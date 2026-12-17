#include "stdafx.h"


PhoneCodeMap PhoneCodes::s_mapPhoneCode;

void PhoneCodes::Initialize()
{
	uint uHashShift = 16;
	uint uHashSize = 0xFFFFFFFFU >> uHashShift;
	if (PhoneCodes::s_mapPhoneCode.Initialize(uHashSize, uHashShift, 1, 0) == false)
	{
		ErrorLog(TEXT("手机验证码模块初始化失败."));
	}
}

bool PhoneCodes::IsValidPhoneCode(wchar* sPhoneNum, uint uPhoneCode)
{
	auto iter = PhoneCodes::s_mapPhoneCode.find(sPhoneNum);

	if (iter == PhoneCodes::s_mapPhoneCode.end())
	{
		return false;
	}

	if (iter->second == uPhoneCode)
	{
		PhoneCodes::s_mapPhoneCode.erase(iter);
		return true;
	}

	return false;
}

void PhoneCodes::UpdatePhoneCode(wchar* sPhoneNum, uint uPhoneCode)
{
	PhoneCodes::s_mapPhoneCode[sPhoneNum] = uPhoneCode;
}
