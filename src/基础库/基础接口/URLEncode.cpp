#include "stdafx.h"

unsigned char ToHex(unsigned char x)
{
	return  x > 9 ? x + 55 : x + 48;
}

unsigned char FromHex(unsigned char x)
{
	unsigned char y;
	if (x >= 'A' && x <= 'Z') y = x - 'A' + 10;
	else if (x >= 'a' && x <= 'z') y = x - 'a' + 10;
	else if (x >= '0' && x <= '9') y = x - '0';
	else ASSERT(0);
	return y;
}

std::string UrlEncode(const std::string& str)
{
	std::string strTemp = "";
	size_t length = str.length();
	for (size_t i = 0; i < length; i++)
	{
		if (isalnum((unsigned char)str[i]) ||
			(str[i] == '-') ||
			(str[i] == '_') ||
			(str[i] == '.') ||
			(str[i] == '~'))
			strTemp += str[i];
		else if (str[i] == ' ')
		{
			//strTemp += "+";
			strTemp += '%';
			strTemp += '2';
			strTemp += '0';
		}
		else if (str[i] == ':')
		{
			strTemp += '%';
			strTemp += '2';
			strTemp += '5';
			strTemp += '3';
			strTemp += 'A';
		}
		else
		{
			strTemp += '%';
			strTemp += ToHex((unsigned char)str[i] >> 4);
			strTemp += ToHex((unsigned char)str[i] % 16);
		}
	}
	return strTemp;
}

std::string UrlDecode(const std::string& str)
{
	std::string strTemp = "";
	size_t length = str.length();
	for (size_t i = 0; i < length; i++)
	{
		if (str[i] == '+') strTemp += ' ';
		else if (str[i] == '%')
		{
			ASSERT(i + 2 < length);
			unsigned char high = FromHex((unsigned char)str[++i]);
			unsigned char low = FromHex((unsigned char)str[++i]);
			strTemp += high * 16 + low;
		}
		else strTemp += str[i];
	}
	return strTemp;
}

unsigned char * base64 = (unsigned char *)"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/=";

std::string Base64Encode(const byte * cbData, WORD wSize)
{
	std::string sResult = "";

	WORD wEncodeSize = (wSize / 3) * 3;

	for (WORD wI = 0; wI < wEncodeSize; wI+=3)
	{
#define E(pos)				base64[pos]
#define A(x, index)			E(((x[index] & 0xFC) >> 2))
#define B(x, index)			E(((x[index] & 0x03) << 4) + ((x[index + 1] & 0xF0) >> 4))
#define B1(x, index)		E(((x[index] & 0x03) << 4))
#define C(x, index)			E(((x[index + 1] & 0x0F) << 2) + ((x[index + 2] & 0xC0) >> 6))
#define C1(x, index)		E(((x[index + 1] & 0x0F) << 2))
#define D(x, index)			E((x[index + 2] & 0x3F))

		sResult += A(cbData, wI);
		sResult += B(cbData, wI);
		sResult += C(cbData, wI);
		sResult += D(cbData, wI);
	}

	if ((wSize % 3) == 1)
	{
		sResult += A(cbData, wEncodeSize);
		sResult += B1(cbData, wEncodeSize);
		sResult += E(64);
		sResult += E(64);
	}
	else if ((wSize % 3) == 2)
	{
		sResult += A(cbData, wEncodeSize);
		sResult += B(cbData, wEncodeSize);
		sResult += C1(cbData, wEncodeSize);
		sResult += E(64);
	}

	return sResult;
}
