/*****************************************************************
* File Name		: Apis.h
* Description	: 
* Author		: 
* Date			: 2021-04-17 21:54:44
*****************************************************************/
#ifndef Apis_H_2021_04_17_21_54_44
#define Apis_H_2021_04_17_21_54_44


#if defined(Platform_Windows)
inline uint ConvertIpAddress(uint uIPAddress, ptchar sIPAddress)
{
	pbyte pIP = (pbyte)&uIPAddress;

	_stprintf_s(sIPAddress, IPLen, TEXT("%d.%d.%d.%d"), pIP[0], pIP[1], pIP[2], pIP[3]);
	uint uLen = (uint)tstrlen(sIPAddress);

	return uLen;
}

inline uint64 GetTickCount64R()
{
	return GetTickCount64();
}

inline uint64 GetTickCount64RX()
{
	auto tp = std::chrono::high_resolution_clock::now();

	uint64 u64Tick = tp.time_since_epoch().count();
	u64Tick /= 1000000;
	return u64Tick;
}

inline uint64 GetTimeCurrentR()
{
	auto tmnow = std::chrono::system_clock::now();
	auto tmsinceepoch = tmnow.time_since_epoch();

	uint64 u64Time = std::chrono::duration_cast<std::chrono::milliseconds>(tmsinceepoch).count();

	return u64Time;
}

#endif


#endif
