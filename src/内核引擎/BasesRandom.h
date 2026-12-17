/*****************************************************************
* File Name		: BasesRandom.h
* Description	: BasesRandom.
* Author		: 
* Date			: 2014-12-25 10:11:42
*****************************************************************/




#ifndef BasesRandom_H_2014_12_25_10_11_42
#define BasesRandom_H_2014_12_25_10_11_42

#if !defined(USECXX11)
extern DWORD g_dwRandomRand;

#define RANDNUM g_dwRandomRand

#define RandValueMax	0x7fffffff

inline void SRand()
{
	RANDNUM = (RANDNUM * GetTickCount() + 2531011L) & RandValueMax;
}

inline DWORD RandSeed()
{
	return RANDNUM;
}

inline void SRand(DWORD dwSeed)
{
	RANDNUM = dwSeed;
}

inline DWORD RandS()
{
	RANDNUM = (RANDNUM * 214013L + 2531011L) & RandValueMax;

	return RANDNUM;
}
#else

#include <random>

extern std::default_random_engine engine;

#define RandValueMax	0x7fffffff

inline void SRand()
{
	engine.seed((uint)time(nullptr));
}

inline uint RandSeed()
{
	return engine();
}

inline void SRand(uint dwSeed)
{
	engine.seed(dwSeed);
}

inline uint RandS()
{
	return engine();
}

#endif








#endif