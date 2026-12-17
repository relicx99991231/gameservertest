#include "pch.h"
using namespace SimpleScript;


Lexer::Lexer()
{
	this->Reset();
}


Lexer::~Lexer()
{

}

void Lexer::Reset()
{
	this->m_uTokenCount = 0;
	this->m_pToken = NULL;

	this->m_uTokenIndex = 0;

	this->m_sScript = NULL;
	this->m_sBuffer = NULL;
	this->m_uLength = 0;


	ZeroMemory(&this->m_debug, sizeof(this->m_debug));
}

bool Lexer::IsEOF(uint uSize)
{
	// 
	if ((this->m_debug.uOffset + uSize) >= this->m_uLength)
	{
		return true;
	}

	// 
	if (this->m_sScript[this->m_debug.uOffset + uSize] == TEXT('\0')) return true;

	return false;
}

void Lexer::Move(uint uMoveCount, bool bNewRow)
{
	this->m_debug.uOffset += uMoveCount;

	if (bNewRow)
	{
		this->m_debug.uCol = 1;
		this->m_debug.uRow++;
	}
	else
	{
		this->m_debug.uCol += uMoveCount;
	}
};


void Lexer::SetToken(TokenType eType, tchar* sValue)
{
	this->m_pToken[this->m_uTokenCount].uType = eType;
	this->m_pToken[this->m_uTokenCount].debug = this->m_debug;

	this->m_pToken[this->m_uTokenCount].sValue = sValue;

	this->m_uTokenCount++;
}

bool Lexer::Parse(tchar* sScript, uint uLength, pvoid pBuffer)
{
	this->Reset();

	// 保存输入信息并初始化缓冲区
	this->m_sScript = sScript;
	this->m_uLength = uLength;

	uint uBufferWriteIndex = 0;

	//uint uCol = 1;
	//uint uRow = 1;

	this->m_debug.uCol = 1;
	this->m_debug.uRow = 1;



	this->m_pToken = (PToken)pBuffer;
	tchar * sBuffer = (tchar*)&this->m_pToken[uLength];
	this->m_sBuffer = sBuffer;

	//解析脚本
	while (IsEOF() == false)
	{
		//跳过空格和制表符
		if (sScript[this->m_debug.uOffset] == TEXT(' ') || sScript[this->m_debug.uOffset] == TEXT('\t'))
		{
			Move(1);
			continue;
		}

		//跳过换行符\n
		if (sScript[this->m_debug.uOffset] == TEXT('\n'))
		{
			Move(1, true);
			continue;
		}

		//跳过换行符\r\n
		if (sScript[this->m_debug.uOffset] == TEXT('\r') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('\n'))
		{
			Move(2, true);
			continue;
		}

		//跳过注释
		if (sScript[this->m_debug.uOffset] == TEXT('/')) {

			//单行注释
			if (IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('/')) {
				Move(2);

				uint uMoveCount = 0;

				while (IsEOF() == false && sScript[this->m_debug.uOffset] != TEXT('\n')) {
					uMoveCount++;
				}

				Move(uMoveCount);

				continue;
			}

			//多行注释
			if (IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('*')) {
				Move(2);

				uint uMoveCount = 0;

				while (IsEOF(1) == false && (sScript[this->m_debug.uOffset] != TEXT('*') || sScript[this->m_debug.uOffset + 1] != TEXT('/'))) {
					uMoveCount++;
				}

				Move(uMoveCount + 2);

				continue;
			}
		}

		//解析其他字符

		//多个字符的符号
		if (sScript[this->m_debug.uOffset] == TEXT('|') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('|')) {
			// ||
			SetToken(TokenType::Token_Or);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('&') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('&')) {
			// &&
			SetToken(TokenType::Token_And);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('<') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// <=
			SetToken(TokenType::Token_LessEqual);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('>') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// >=
			SetToken(TokenType::Token_GreaterEqual);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('=') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// ==
			SetToken(TokenType::Token_IsEqual);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('!') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// !=
			SetToken(TokenType::Token_NotEqual);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('+') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('+')) {
			// ++
			SetToken(TokenType::Token_Increment);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('-') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('-')) {
			// --
			SetToken(TokenType::Token_Decrement);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('+') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// +=
			SetToken(TokenType::Token_AddAssign);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('-') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// -=
			SetToken(TokenType::Token_SubAssign);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('*') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// *=
			SetToken(TokenType::Token_MulAssign);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('/') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// /=
			SetToken(TokenType::Token_DivAssign);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('%') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// %=
			SetToken(TokenType::Token_ModAssign);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('&') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// &=
			SetToken(TokenType::Token_AndAssign);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('|') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('=')) {
			// |=
			SetToken(TokenType::Token_OrAssign);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('<') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('<')) {
			// <<
			SetToken(TokenType::Token_LeftShift);
			Move(1);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('>') && IsEOF(1) == false && sScript[this->m_debug.uOffset + 1] == TEXT('>')) {
			// >>
			SetToken(TokenType::Token_RightShift);
			Move(1);
		}

		//单字符符号
		if (sScript[this->m_debug.uOffset] == TEXT(':')) {
			SetToken(TokenType::Token_Colon);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('=')) {
			SetToken(TokenType::Token_Equal);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('(')) {
			SetToken(TokenType::Token_LeftParen);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT(')')) {
			SetToken(TokenType::Token_RightParen);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('{')) {
			SetToken(TokenType::Token_LeftBrace);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('}')) {
			SetToken(TokenType::Token_RightBrace);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('[')) {
			SetToken(TokenType::Token_LeftBracket);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT(']')) {
			SetToken(TokenType::Token_RightBracket);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT(';')) {
			SetToken(TokenType::Token_Semicolon);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT(',')) {
			SetToken(TokenType::Token_Comma);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('.')) {
			SetToken(TokenType::Token_Dot);
		}

		else if (sScript[this->m_debug.uOffset] == TEXT('!')) {
			SetToken(TokenType::Token_Not);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('<')) {
			SetToken(TokenType::Token_Less);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('>')) {
			SetToken(TokenType::Token_Greater);
		}

		else if (sScript[this->m_debug.uOffset] == TEXT('+')) {
			SetToken(TokenType::Token_Add);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('-')) {
			SetToken(TokenType::Token_Sub);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('*')) {
			SetToken(TokenType::Token_Mul);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('/')) {
			SetToken(TokenType::Token_Div);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('%')) {
			SetToken(TokenType::Token_Mod);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('&')) {
			SetToken(TokenType::Token_BitAnd);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('|')) {
			SetToken(TokenType::Token_BitOr);
		}
		else if (sScript[this->m_debug.uOffset] == TEXT('?')) {
			SetToken(TokenType::Token_Question);
		}

		else if (sScript[this->m_debug.uOffset] == TEXT('"')) {
			uint uMoveCount = 0;

			bool bIsEnd = false;

			//处理字符串
			while (IsEOF(uMoveCount) == false &&
				sScript[this->m_debug.uOffset + uMoveCount] != TEXT('\r') &&
				sScript[this->m_debug.uOffset + uMoveCount] != TEXT('\n')) {

				if (sScript[this->m_debug.uOffset + uMoveCount] != TEXT('"')) {
					bIsEnd = true;
					break;
				}

				this->m_sBuffer[uBufferWriteIndex + uMoveCount] = sScript[this->m_debug.uOffset + uMoveCount];
				uMoveCount++;
			}

			if (bIsEnd) {
				SetToken(TokenType::Token_String, &this->m_sBuffer[uBufferWriteIndex]);

				uBufferWriteIndex += uMoveCount + 1;

				Move(uMoveCount);
			}
			else {
				ScriptException::OnException(ScriptErrors::E_NoStringEnd, this->m_debug);
				return false;
			}
		}
		else if ((sScript[this->m_debug.uOffset] >= TEXT('0') && sScript[this->m_debug.uOffset] <= TEXT('9')) ||
			(sScript[this->m_debug.uOffset] >= TEXT('a') && sScript[this->m_debug.uOffset] <= TEXT('z')) ||
			(sScript[this->m_debug.uOffset] >= TEXT('A') && sScript[this->m_debug.uOffset] <= TEXT('A')) ||
			sScript[this->m_debug.uOffset] == TEXT('_'))
		{
			uint uMoveCount = 0;
			this->m_sBuffer[uBufferWriteIndex + uMoveCount] = sScript[this->m_debug.uOffset + uMoveCount];

			uMoveCount++;

			//如果字符是以0-9开头，只有可能是数字
			if (sScript[this->m_debug.uOffset] >= TEXT('0') && sScript[this->m_debug.uOffset] <= TEXT('9')) {
				while (IsEOF(uMoveCount) == false && (sScript[this->m_debug.uOffset + uMoveCount] >= TEXT('0') && sScript[this->m_debug.uOffset + uMoveCount] <= TEXT('9'))) {
					this->m_sBuffer[uBufferWriteIndex + uMoveCount] = sScript[this->m_debug.uOffset + uMoveCount];
					uMoveCount++;
				}

				SetToken(TokenType::Token_Number, &this->m_sBuffer[uBufferWriteIndex]);

				uBufferWriteIndex += uMoveCount + 1;
			}
			else {
				while (IsEOF(uMoveCount) == false && ((sScript[this->m_debug.uOffset + uMoveCount] >= TEXT('0') && sScript[this->m_debug.uOffset + uMoveCount] <= TEXT('9')) ||
					(sScript[this->m_debug.uOffset + uMoveCount] >= TEXT('a') && sScript[this->m_debug.uOffset + uMoveCount] <= TEXT('z')) ||
					(sScript[this->m_debug.uOffset + uMoveCount] >= TEXT('A') && sScript[this->m_debug.uOffset + uMoveCount] <= TEXT('A')) ||
					sScript[this->m_debug.uOffset + uMoveCount] == TEXT('_')))
				{
					this->m_sBuffer[uBufferWriteIndex + uMoveCount] = sScript[this->m_debug.uOffset + uMoveCount];
					uMoveCount++;
				}

				SetToken(TokenType::Token_Key, &this->m_sBuffer[uBufferWriteIndex]);

				uBufferWriteIndex += uMoveCount + 1;
			}

			Move(uMoveCount);

			continue;
		}
		else {
			ScriptException::OnException(ScriptErrors::E_UnknownToken, this->m_debug);
			return false;
		}

		Move(1);
	}

	return true;
}

PToken Lexer::GetLastToken()
{
	if (this->m_uTokenIndex > 0 && this->m_uTokenIndex <= this->m_uTokenCount)
	{
		return &this->m_pToken[this->m_uTokenIndex - 1];
	}

	if (this->m_uTokenCount > 0) return &this->m_pToken[0];

	return NULL;
}

PToken Lexer::GetCurrToken(bool bMove)
{
	uint uIndex = this->m_uTokenIndex;

	if (uIndex < this->m_uTokenCount)
	{
		if (bMove) this->MoveNextToken();

		return &this->m_pToken[uIndex];
	}

	return NULL;
}

PToken Lexer::GetNextToken(bool bMove)
{
	uint uIndex = this->m_uTokenIndex + 1;

	if (uIndex < this->m_uTokenCount)
	{
		if (bMove) this->MoveNextToken();
		
		return &this->m_pToken[uIndex];
	}

	return NULL;
}

void Lexer::MoveNextToken()
{
	this->m_uTokenIndex++;
}

DebugInfo Lexer::GetCurrDebugInfo()
{
	DebugInfo dbg = { 0 };

	if (this->m_uTokenIndex >= 0 && this->m_uTokenIndex < this->m_uTokenCount)
	{
		dbg = this->m_pToken[this->m_uTokenIndex].debug;
	}

	return dbg;
}
