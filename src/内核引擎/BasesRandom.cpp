#include "BasesIncludes.h"


#if !defined(USECXX11)
DWORD g_dwRandomRand = 214013L;
#else
std::default_random_engine engine;
#endif