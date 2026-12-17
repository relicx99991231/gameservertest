/*****************************************************************
* File Name		: Random.h
* Description	: 
* Author		: 
* Date			: 2021-10-12 20:56:13
*****************************************************************/
#ifndef Random_H_2021_10_12_20_56_13
#define Random_H_2021_10_12_20_56_13

#define RandRatioBase			1000000
#define PercentBase				1000

#if !defined(USECXX11)

#define RANDDECLARE()			uint g_uRandomRand = 214013L

extern uint g_uRandomRand;

#define RANDNUM g_uRandomRand

#define RandValueMax			0x7fffffff

inline void SRand()
{
	RANDNUM = (RANDNUM * GetTickCount() + 2531011L) & RandValueMax;
}

inline uint RandSeed()
{
	return RANDNUM;
}

inline void SRand(uint uSeed)
{
	RANDNUM = uSeed;
}

inline DWORD RandS()
{
	RANDNUM = (RANDNUM * 214013L + 2531011L) & RandValueMax;

	return RANDNUM;
}

#else

#include <random>

#define RANDDECLARE()			std::default_random_engine engine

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

inline void SRand(uint uSeed)
{
	engine.seed(uSeed);
}

inline uint RandS()
{
	return engine();
}

#endif



inline bool HitRatio(uint uRatio)
{
	if (RandS() % RandRatioBase < uRatio)
	{
		return true;
	}

	return false;
}


#endif
