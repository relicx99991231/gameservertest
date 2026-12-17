#ifndef BasesPrecompile_H
#define BasesPrecompile_H


#define UseCXX11
#define TestMode

#define Platform_Windows
#define Platform_WindowsServer

#ifdef TestMode
#define NetListenerMax					(0x0200)
#define NetClientMax					(0x0200)
#define NetConnectionMax				(0x5000)
#else
#define NetListenerMax					(0x0200)
#define NetClientMax					(0x0200)
#define NetConnectionMax				(0x5000)
#endif





#endif
