/*****************************************************************
* File Name		: PhoneCodes.h
* Description	: 
* Author		: 
* Date			: 2021-09-04 10:01:17
*****************************************************************/
#ifndef PhoneCodes_H_2021_09_04_10_01_17
#define PhoneCodes_H_2021_09_04_10_01_17


typedef HashTable<HString, uint>					PhoneCodeMap;

class PhoneCodes
{
private:
	static PhoneCodeMap								s_mapPhoneCode;

public:
	static void Initialize();
	static bool IsValidPhoneCode(wchar* sPhoneNum, uint uPhoneCode);
	static void UpdatePhoneCode(wchar* sPhoneNum, uint uPhoneCode);
};





#endif
