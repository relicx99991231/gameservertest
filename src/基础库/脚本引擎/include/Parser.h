/*****************************************************************
* File Name		: Parser.h
* Description	: 
* Author		: 
* Date			: 2023-08-09 22:49:30
*****************************************************************/
#ifndef Parser_H_2023_08_09_22_49_30
#define Parser_H_2023_08_09_22_49_30


namespace SimpleScript {

	class Parser
	{
	private:
		//key words list.


	public:
		Parser()
		{
			
		}

		~Parser()
		{
			
		}

	private:
		
		static int GetTokenPrecedence(PToken pToken)
		{
			int nPrecedence = -1;			// -1表示不是运算符

			if(pToken == NULL)
			{
				return nPrecedence;
			}

			switch (pToken->uType)
			{
			case Token_BitAnd:									// &
			case Token_BitOr:									// |
				nPrecedence = 200;
				break;

			case Token_Or:										// ||
			case Token_And:										// &&
			case Token_LessEqual:								// <=
			case Token_GreaterEqual:							// >=
			case Token_IsEqual:									// ==
			case Token_NotEqual:								// !=
			case Token_Less:									// <
			case Token_Greater:									// >
			case Token_LeftShift:								// <<
			case Token_RightShift:								// >>
				nPrecedence = 100;
				break;

			case Token_AddAssign:								// +=
			case Token_SubAssign:								// -=
			case Token_MulAssign:								// *=
			case Token_DivAssign:								// /=
			case Token_ModAssign:								// %=
			case Token_AndAssign:								// &=
			case Token_OrAssign:								// |=
			case Token_Equal:									// =
				nPrecedence = 1;
				break;

			case Token_Add:										// +
			case Token_Sub:										// -
				nPrecedence = 10;
				break;
			case Token_Mul:										// *
			case Token_Div:										// /
			case Token_Mod:										// %
				nPrecedence = 20;
				break;
			}

			return nPrecedence;
		}

		static uint GetTokenBinOpType(PToken pToken)
		{
			uint uType = BinOpType_None;
			
			switch (pToken->uType)
			{
			case Token_BitAnd:									// &
				uType = BinOpType_BitwiseAnd;
				break;
			case Token_BitOr:									// |
				uType = BinOpType_BitwiseOr;
				break;

			case Token_Or:										// ||
				uType = BinOpType_LogicalOr;
				break;
			case Token_And:										// &&
				uType = BinOpType_LogicalAnd;
				break;
			case Token_LessEqual:								// <=
				uType = BinOpType_LessEqual;
				break;
			case Token_GreaterEqual:							// >=
				uType = BinOpType_GreaterEqual;
				break;
			case Token_IsEqual:									// ==
				uType = BinOpType_Equal;
				break;
			case Token_NotEqual:								// !=
				uType = BinOpType_NotEqual;
				break;
			case Token_Less:									// <
				uType = BinOpType_Less;
				break;
			case Token_Greater:									// >
				uType = BinOpType_Greater;
				break;
			case Token_LeftShift:								// <<
				uType = BinOpType_BitwiseShiftLeft;
				break;
			case Token_RightShift:								// >>
				uType = BinOpType_BitwiseShiftRight;
				break;

			case Token_AddAssign:								// +=
				uType = BinOpType_AdditionAssignment;
				break;
			case Token_SubAssign:								// -=
				uType = BinOpType_SubtractionAssignment;
				break;
			case Token_MulAssign:								// *=
				uType = BinOpType_MultiplicationAssignment;
				break;
			case Token_DivAssign:								// /=
				uType = BinOpType_DivisionAssignment;
				break;
			case Token_ModAssign:								// %=
				uType = BinOpType_ModulusAssignment;
				break;
			case Token_AndAssign:								// &=
				uType = BinOpType_BitwiseAndAssignment;
				break;
			case Token_OrAssign:								// |=
				uType = BinOpType_BitwiseOrAssignment;
				break;
			case Token_Equal:									// =
				uType = BinOpType_Assignment;
				break;

			case Token_Add:										// +
				uType = BinOpType_Addition;
				break;
			case Token_Sub:										// -
				uType = BinOpType_Subtraction;
				break;
			case Token_Mul:										// *
				uType = BinOpType_Multiplication;
				break;
			case Token_Div:										// /
				uType = BinOpType_Division;
				break;
			case Token_Mod:										// %
				uType = BinOpType_Modulus;
				break;
			}

			return uType;
		}

		static bool ParseEnd(Lexer * pLexer, bool bThrowException = true)
		{
			//解析结束
			PToken pEnd = pLexer->GetCurrToken(false);

			if (!pEnd || pEnd->uType != Token_Semicolon)
			{
				if (bThrowException)
				{
					ScriptException::OnException(ScriptErrors::E_SyntaxRequireEnd, pLexer->GetCurrDebugInfo());
				}

				return false;
			}

			pLexer->MoveNextToken();

			return true;
		}

		static PAST ParseComponent(Lexer* pLexer)
		{
			//语法：
			//	component 组件名
			//	{
			//		private:
			// 
			//		public:
			//			declare name: vartype = default;
			//			declare name: vartype = default;
			//			...
			// 
			// 
			//			function name(param1, param2, ...): return type
			//			{
			//				... body.
			//			}
			//	}

			PToken pToken = pLexer->GetCurrToken(false);

			if (IsComponentDefine(pToken->sValue) == false)
			{
				return NULL;
			}

			pLexer->MoveNextToken();

			PToken pComponentName = pLexer->GetCurrToken();

			if (!pComponentName || pComponentName->uType != Token_Key)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireIdentifier, pLexer->GetCurrDebugInfo());
			}

			PToken pLeftBrace = pLexer->GetCurrToken();

			if (!pLeftBrace || pLeftBrace->uType != Token_LeftBrace)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireLeftBrace, pLexer->GetCurrDebugInfo());
			}

			ASTAllocator* pAllocator = ASTAllocator::GetInstance();

			ComponentAST * pComponentAST = (ComponentAST*)pAllocator->Alloc(SyntaxNodeType_Component, pComponentName->sValue, pLexer->GetCurrDebugInfo());


		#define ComponentFlag_Private			(0x0001)
		#define ComponentFlag_Public			(0x0002)

			uint uFlag = ComponentFlag_Private;

			while (true)
			{
				PToken pCurrToken = pLexer->GetCurrToken(false);

				if (!pCurrToken)
				{
					ScriptException::OnException(ScriptErrors::E_SyntaxRequireRightBrace, pLexer->GetCurrDebugInfo());
				}

				if (pCurrToken->uType == Token_RightBrace)
				{
					pLexer->MoveNextToken();
					ParseEnd(pLexer);
					return pComponentAST;
				}

				if (pCurrToken->uType == Token_Key)
				{
					if (IsComponentPrivateKey(pCurrToken->sValue))
					{
						pLexer->MoveNextToken();

						uFlag = ComponentFlag_Private;

						PToken pColon = pLexer->GetCurrToken();

						if (pColon == NULL || pColon->uType != Token_Colon)
						{
							ScriptException::OnException(ScriptErrors::E_SyntaxRequireColon, pLexer->GetCurrDebugInfo());
						}

						continue;
					}
					else if (IsComponentPublicKey(pCurrToken->sValue))
					{
						pLexer->MoveNextToken();

						uFlag = ComponentFlag_Public;

						PToken pColon = pLexer->GetCurrToken();

						if (pColon == NULL || pColon->uType != Token_Colon)
						{
							ScriptException::OnException(ScriptErrors::E_SyntaxRequireColon, pLexer->GetCurrDebugInfo());
						}

						continue;
					}

					PAST pChild = NULL;

					if (IsVariableDeclare(pCurrToken->sValue))
					{
						pChild = ParseVariableDeclare(pLexer);
					}
					else if (IsFunctionDeclare(pCurrToken->sValue))
					{
						pChild = ParseFunctionDeclare(pLexer);
					}
					else
					{
						ScriptException::OnException(ScriptErrors::E_SyntaxInvalidKeyword, pLexer->GetCurrDebugInfo());
					}

					pComponentAST->AddChild(pChild);

					continue;
				}
				
				ScriptException::OnException(ScriptErrors::E_SyntaxInvalidIdentifier, pLexer->GetCurrDebugInfo());
			}
		}

		static PAST ParseVariableDeclare(Lexer* pLexer)
		{
			ASTAllocator* pAllocator = ASTAllocator::GetInstance();

			//declare name: vartype = default;

			PToken pToken = pLexer->GetCurrToken();

			if (!pToken || IsVariableDeclare(pToken->sValue) == false)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxException, pLexer->GetCurrDebugInfo());
			}

			PToken pVarName = pLexer->GetCurrToken();
			PToken pColon = pLexer->GetCurrToken();
			PToken pVarType = pLexer->GetCurrToken();

			if (!pVarName || pVarName->uType != Token_Key)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireIdentifier, pLexer->GetCurrDebugInfo());
			}
			
			if (!pColon || pColon->uType != Token_Colon)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireColon, pLexer->GetCurrDebugInfo());
			}

			if (!pVarType || pVarType->uType != Token_Key)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireKeywords, pLexer->GetCurrDebugInfo());
			}

			VariableDefineAST * pVarAST = (VariableDefineAST *)pAllocator->Alloc(SyntaxNodeType_VariableDefine, pVarName->sValue, pLexer->GetCurrDebugInfo());

			PAST pDefValue = NULL;

			if (ParseEnd(pLexer, false) == false)
			{
				//未结束
				PToken pEqual = pLexer->GetCurrToken();

				if (!pEqual || pEqual->uType != Token_Equal)
				{
					ScriptException::OnException(ScriptErrors::E_SyntaxInvalidExpression, pLexer->GetCurrDebugInfo());
				}

				pDefValue = ParseExpression(pLexer);

				if (pDefValue == NULL)
				{
					ScriptException::OnException(ScriptErrors::E_SyntaxInvalidExpression, pLexer->GetCurrDebugInfo());
				}
			}

			pVarAST->SetVariable(pVarType->sValue, pDefValue);

			ParseEnd(pLexer);

			return pVarAST;
		}

		static PAST ParseFunctionDeclare(Lexer* pLexer)
		{
			ASTAllocator* pAllocator = ASTAllocator::GetInstance();

			//function name(param1:paramtype, param2, param3) : returntype
			//{
			//	...
			//  
			//}

			PToken pToken = pLexer->GetCurrToken();

			if (!pToken || IsFunctionDeclare(pToken->sValue) == false)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxException, pLexer->GetCurrDebugInfo());
			}

			//解析函数名

			PToken pFunctionName = pLexer->GetCurrToken();
			PToken pLeftParen = pLexer->GetCurrToken();

			if (!pFunctionName || pFunctionName->uType != Token_Key)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireIdentifier, pLexer->GetCurrDebugInfo());
			}

			if (!pLeftParen || pLeftParen->uType != Token_LeftParen)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireLeftParen, pLexer->GetCurrDebugInfo());
			}

			FunctionDefineAST* pFunctionAST = (FunctionDefineAST*)pAllocator->Alloc(SyntaxNodeType_FunctionDefine, pFunctionName->sValue, pLexer->GetCurrDebugInfo());

			//解析函数参数
		#define FunctionArgFlag_Param		0x0001
		#define FunctionArgFlag_Comma		0x0002
		#define FunctionArgFlag_RightParen	0x0004

			uint uSupportFlag = FunctionArgFlag_Param | FunctionArgFlag_RightParen;

			while (true)
			{
				PToken pToken = pLexer->GetCurrToken(false);

				if (!pToken)
				{
					ScriptException::OnException(ScriptErrors::E_SyntaxRequireRightParen, pLexer->GetCurrDebugInfo());
				}

				if (pToken->uType == Token_Key)
				{
					if ((uSupportFlag & FunctionArgFlag_Param) == 0)
					{
						ScriptException::OnException(ScriptErrors::E_SyntaxInvalidIdentifier, pLexer->GetCurrDebugInfo());
					}

					PToken pArgumentName = pLexer->GetCurrToken();
					PToken pArgumentColon = pLexer->GetCurrToken();
					PToken pArgumentType = pLexer->GetCurrToken();

					if (!pArgumentName || pArgumentName->uType != Token_Key)
					{
						ScriptException::OnException(ScriptErrors::E_SyntaxRequireIdentifier, pLexer->GetCurrDebugInfo());
					}

					if (!pArgumentColon || pArgumentColon->uType != Token_Colon)
					{
						ScriptException::OnException(ScriptErrors::E_SyntaxRequireColon, pLexer->GetCurrDebugInfo());
					}

					if (!pArgumentType || pArgumentType->uType != Token_Key)
					{
						ScriptException::OnException(ScriptErrors::E_SyntaxRequireKeywords, pLexer->GetCurrDebugInfo());
					}

					FunctionArgumentAST* pArgument = (FunctionArgumentAST*)pAllocator->Alloc(SyntaxNodeType_FunctionArgument, pArgumentName->sValue, pLexer->GetCurrDebugInfo());

					pArgument->SetArgumentType(pArgumentType->sValue);

					pFunctionAST->AddArgument(pArgument);

					uSupportFlag = FunctionArgFlag_Comma | FunctionArgFlag_RightParen;

					continue;
				}

				if (pToken->uType == Token_RightParen)
				{
					if ((uSupportFlag & FunctionArgFlag_RightParen) == 0)
					{
						ScriptException::OnException(ScriptErrors::E_SyntaxRequireRightParen, pLexer->GetCurrDebugInfo());
					}

					pLexer->MoveNextToken();

					break;
				}

				if (pToken->uType == Token_Comma)
				{
					if ((uSupportFlag & FunctionArgFlag_Comma) == 0)
					{
						ScriptException::OnException(ScriptErrors::E_SyntaxInvalidIdentifier, pLexer->GetCurrDebugInfo());
					}

					uSupportFlag = FunctionArgFlag_Param;

					pLexer->MoveNextToken();

					continue;
				}

				ScriptException::OnException(ScriptErrors::E_SyntaxException, pLexer->GetCurrDebugInfo());
			}

			//解析函数返回值

			PToken pReturnTypeColon = pLexer->GetCurrToken();
			PToken pReturnType = pLexer->GetCurrToken();

			if (!pReturnTypeColon || pReturnTypeColon->uType != Token_Colon)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireColon, pLexer->GetCurrDebugInfo());
			}

			if (!pReturnType || pReturnType->uType != Token_Key)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireKeywords, pLexer->GetCurrDebugInfo());
			}

			pFunctionAST->SetReturnType(pReturnType->sValue);



			//解析函数主体
			ParseBraceStatements(pLexer, [&pFunctionAST](PAST pStatement) {
				if (pStatement)
				{
					pFunctionAST->AddStatement(pStatement);
				}
			});

			return pFunctionAST;
		}

		static void ParseBraceStatements(Lexer * pLexer, std::function<void(PAST)> pfnOnStatement)
		{
			PToken pLeftBrace = pLexer->GetCurrToken();

			if (!pLeftBrace || pLeftBrace->uType != Token_LeftBrace)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireLeftBrace, pLexer->GetCurrDebugInfo());
			}

			while (true)
			{
				PToken pToken = pLexer->GetCurrToken(false);

				if (!pToken)
				{
					ScriptException::OnException(ScriptErrors::E_SyntaxRequireRightBrace, pLexer->GetCurrDebugInfo());
				}

				if (pToken->uType == Token_RightBrace)
				{
					break;
				}

				PAST pStatement = ParseStatement(pLexer);

				if (pStatement)
				{
					pfnOnStatement(pStatement);
				}
			}
		}

		static PAST ParseStatement(Lexer* pLexer)
		{
			// if else
			// while
			// declare


			PToken pToken = pLexer->GetCurrToken(false);

			if (!pToken)
			{
				return NULL;
			}

			if (pToken->uType == Token_Semicolon)
			{
				pLexer->MoveNextToken();
				return NULL;
			}

			if (pToken->uType == Token_Key)
			{
				if (IsVariableDeclare(pToken->sValue))
				{
					//parse declare variable.
					return ParseVariableDeclare(pLexer);
				}
				    
				if (IsIf(pToken->sValue))
				{
					//parse if
					return ParseIf(pLexer);
				}
				
				if (IsWhile(pToken->sValue))
				{
					//parse while
					return ParseWhile(pLexer);
				}

				if (IsReturn(pToken->sValue))
				{
					//parse return
					return ParseReturn(pLexer);
				}

				if (IsBreak(pToken->sValue))
				{
					//parse break
					return ParseBreak(pLexer);
				}

				if (IsContinue(pToken->sValue))
				{
					//parse continue
					return ParseContinue(pLexer);
				}

				return ParseExpression(pLexer, true);
			}
			
			ScriptException::OnException(ScriptErrors::E_SyntaxInvalidIdentifier, pLexer->GetCurrDebugInfo());
		}

		static PAST ParseExpression(Lexer* pLexer, bool bNeedEnd = false)
		{
			PAST pLHS = ParsePrimaryExpr(pLexer);

			if (!pLHS)
			{
				//不可能走到这里
				return NULL;
			}

			PAST pResult = ParseRHSExpr(pLexer, 0, pLHS);

			if (bNeedEnd)
			{
				ParseEnd(pLexer);
			}

			return pResult;
		}

		static PAST ParseRHSExpr(Lexer* pLexer, int nPrecedence, PAST pLHS)
		{
			//binop
			//unaryop
			//functioncall
			//variable read

			while (true)
			{
				PToken pOpToken = pLexer->GetCurrToken(false);

				int nOpPrecedence = GetTokenPrecedence(pLexer->GetCurrToken(false));

				if (nOpPrecedence < nPrecedence)
				{
					return pLHS;
				}

				pLexer->MoveNextToken();

				PAST pRHS = ParsePrimaryExpr(pLexer);

				if (!pRHS)
				{
					ScriptException::OnException(ScriptErrors::E_SyntaxInvalidExpression, pLexer->GetCurrDebugInfo());
				}

				PToken pNextOpToken = pLexer->GetCurrToken(false);

				int nNextOpPrecedence = GetTokenPrecedence(pNextOpToken);

				if (nOpPrecedence < nNextOpPrecedence)
				{
					pRHS = ParseRHSExpr(pLexer, nOpPrecedence + 1, pRHS);

					if (!pRHS)
					{
						ScriptException::OnException(ScriptErrors::E_SyntaxInvalidExpression, pLexer->GetCurrDebugInfo());
					}
				}

				pLHS = MergeLHSAndRHS(pOpToken, pLHS, pRHS);
			}
		}

		static PAST MergeLHSAndRHS(PToken pOpToken, PAST pLHS, PAST pRHS)
		{
			uint uOpType = GetTokenBinOpType(pOpToken);

			if (uOpType == BinOpType_None)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxInvalidExpression, pOpToken->debug);
				return NULL;
			}

			BinOpAST * pBinOpAST = (BinOpAST*)ASTAllocator::GetInstance()->Alloc(SyntaxNodeType_BinOp, (tchar *)TEXT("binop"), pOpToken->debug);
			pBinOpAST->SetOpType(uOpType);
			pBinOpAST->SetLeft(pLHS);
			pBinOpAST->SetRight(pRHS);

			return pBinOpAST;
		}

		static PAST ParsePrimaryExpr(Lexer* pLexer)
		{
			//binop
			//unaryop
			//functioncall
			//variable read

			PToken pToken = pLexer->GetCurrToken(false);

			PAST pResult = NULL;


			switch (pToken->uType)
			{
			case Token_LeftParen:
				{
					//(

					pResult = ParseParenExpr(pLexer);
				}
				break;
			case Token_Number:
				{
					//数字
					pResult = ParseNumber(pLexer);
				}
				break;
			case Token_String:
				{
					//字符串
					pResult = ParseString(pLexer);
				}
				break;
			case Token_Not:
			case Token_Increment:
			case Token_Decrement:
				{
					//标识符前置操作符 ! ++ --

					//暂时处理为不支持
					ScriptException::OnException(E_SyntaxNotSupport, pLexer->GetCurrDebugInfo());
				}
				break;
			case Token_Key:
				{
					PToken pNext = pLexer->GetNextToken(false);

					if (pNext)
					{
						switch (pNext->uType)
						{
						case Token_LeftParen:
							{
								pResult = ParseFunctionCall(pLexer);
							}
							break;
						case Token_LeftBracket:
							{
								//到这里说明是变量
								PAST pArrName = ParseVariableRead(pLexer);

								pResult = ParseArrayAccess(pLexer, pArrName);
							}
							break;
						case Token_Increment:
						case Token_Decrement:
							{
								//标识符后置操作 ++ --
								
								//暂时处理为不支持
								ScriptException::OnException(E_SyntaxNotSupport, pLexer->GetCurrDebugInfo());
							}
							break;
						}
					}

					//到这里说明是变量
					pResult = ParseVariableRead(pLexer);
				}
				break;
			default:
				{
					ScriptException::OnException(ScriptErrors::E_SyntaxInvalidExpression, pLexer->GetCurrDebugInfo());
				}
				break;
			}

			if (pResult != NULL)
			{
				switch (pResult->GetType())
				{
				case SyntaxNodeType_FunctionCall:
					{
						//函数调用之后支持 .操作符 []操作符
						PToken pNext = pLexer->GetNextToken(false);

						if (pNext)
						{
							switch (pNext->uType)
							{
							case Token_LeftBracket:
								{
									pResult = ParseArrayAccess(pLexer, pResult);
								}
								break;
							}
						}
					}
					break;
				case SyntaxNodeType_ArrayAccess:
					{
						//数组访问之后支持 .操作符 []操作符
						PToken pNext = pLexer->GetNextToken(false);

						if (pNext)
						{
							switch (pNext->uType)
							{
							case Token_LeftBracket:
								{
									pResult = ParseArrayAccess(pLexer, pResult);
								}
								break;
							}
						}
					}
					break;
				}
			}

			return pResult;
		}

		static PAST ParseParenExpr(Lexer* pLexer)
		{
			PToken pLeftParen = pLexer->GetCurrToken();

			if (!pLeftParen || pLeftParen->uType != Token_LeftParen)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireLeftParen, pLexer->GetCurrDebugInfo());
			}

			PAST pExpr = ParseExpression(pLexer);

			PToken pRightParen = pLexer->GetCurrToken();

			if (!pRightParen || pRightParen->uType != Token_RightParen)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireRightParen, pLexer->GetCurrDebugInfo());
			}

			return pExpr;
		}

		static PAST ParseFunctionCall(Lexer* pLexer)
		{
			PToken pFunctionName = pLexer->GetCurrToken();
			PToken pLeftParen = pLexer->GetCurrToken();

			if (!pFunctionName || pFunctionName->uType != Token_Key)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxInvalidIdentifier, pLexer->GetCurrDebugInfo());
			}

			if (!pLeftParen || pLeftParen->uType != Token_LeftParen)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireLeftParen, pLexer->GetCurrDebugInfo());
			}

			ASTAllocator* pAllocator = ASTAllocator::GetInstance();

			FunctionCallAST * pFunctionCall = (FunctionCallAST*)pAllocator->Alloc(SyntaxNodeType_FunctionCall, pFunctionName->sValue, pLexer->GetCurrDebugInfo());

				//解析函数参数
		#define FunctionCallFlag_Expr			0x0001
		#define FunctionCallFlag_Comma			0x0002
		#define FunctionCallFlag_RightParen		0x0004

			uint uSupportFlag = FunctionCallFlag_Expr | FunctionCallFlag_RightParen;

			while (true)
			{
				PToken pToken = pLexer->GetCurrToken(false);

				if (!pToken)
				{
					ScriptException::OnException(ScriptErrors::E_SyntaxRequireRightParen, pLexer->GetCurrDebugInfo());
				}

				if (pToken->uType == Token_RightParen)
				{
					if ((uSupportFlag & FunctionCallFlag_RightParen) == 0)
					{
						ScriptException::OnException(ScriptErrors::E_SyntaxRequireRightParen, pLexer->GetCurrDebugInfo());
					}

					pLexer->MoveNextToken();

					break;
				}

				if (pToken->uType == Token_Comma)
				{
					if ((uSupportFlag & FunctionCallFlag_Comma) == 0)
					{
						ScriptException::OnException(ScriptErrors::E_SyntaxInvalidIdentifier, pLexer->GetCurrDebugInfo());
					}

					uSupportFlag = FunctionCallFlag_Expr;

					pLexer->MoveNextToken();

					continue;
				}

				if ((uSupportFlag & FunctionCallFlag_Expr) == 0)
				{
					ScriptException::OnException(ScriptErrors::E_SyntaxInvalidIdentifier, pLexer->GetCurrDebugInfo());
				}

				PAST pExpr = ParseExpression(pLexer);

				pFunctionCall->AddArg(pExpr);

				uSupportFlag = FunctionCallFlag_Comma | FunctionCallFlag_RightParen;
			}

			return pFunctionCall;
		}

		static PAST ParseArrayAccess(Lexer* pLexer, PAST pArray)
		{
			PToken pArrayName = pLexer->GetCurrToken();
			PToken pLeftBracket = pLexer->GetCurrToken();

			if (!pLeftBracket || pLeftBracket->uType != Token_LeftBracket)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireLeftBracket, pLexer->GetCurrDebugInfo());
			}

			ArrayAccessAST * pArrayAccess = (ArrayAccessAST*)ASTAllocator::GetInstance()->Alloc(SyntaxNodeType_ArrayAccess, (tchar *)TEXT("array access"), pLexer->GetCurrDebugInfo());

			PAST pExpr = ParseExpression(pLexer);

			pArrayAccess->SetArray(pArray);
			pArrayAccess->SetIndex(pExpr);

			PToken pToken = pLexer->GetCurrToken();

			if (!pToken || pToken->uType != Token_RightBracket)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireRightBracket, pLexer->GetCurrDebugInfo());
			}

			return pArrayAccess;
		}

		static PAST ParseIf(Lexer* pLexer)
		{
			PToken pIf = pLexer->GetCurrToken();

			if (!pIf || pIf->uType != Token_Key || IsIf(pIf->sValue) == false)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxException, pLexer->GetCurrDebugInfo());
			}

			PToken pLeftParen = pLexer->GetCurrToken();

			if (!pLeftParen || pLeftParen->uType != Token_LeftParen)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireLeftParen, pLexer->GetCurrDebugInfo());
			}

			ConditionAST * pCondition = (ConditionAST*)ASTAllocator::GetInstance()->Alloc(SyntaxNodeType_Condition, (tchar*)TEXT("condition"), pLexer->GetCurrDebugInfo());

			PAST pCondExpr = ParseExpression(pLexer);

			if (!pCondExpr)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireExpression, pLexer->GetCurrDebugInfo());
			}

			pCondition->SetCondition(pCondExpr);

			PToken pRightParen = pLexer->GetCurrToken();

			if (!pRightParen || pRightParen->uType != Token_RightParen)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireRightParen, pLexer->GetCurrDebugInfo());
			}

			//解析 true body
			ParseBraceStatements(pLexer, [&pCondition](PAST pStatement) {
				if (pStatement)
				{
					pCondition->AddBodyTrue(pStatement);
				}
			});

			//解析 false body
			PToken pElse = pLexer->GetCurrToken(false);

			if (pElse && pElse->uType == Token_Key)
			{
				if (IsElse(pElse->sValue))
				{
					pLexer->MoveNextToken();

					ParseBraceStatements(pLexer, [&pCondition](PAST pStatement) {
						if (pStatement)
						{
							pCondition->AddBodyFalse(pStatement);
						}
					});
				}
			}

			return pCondition;
		}

		static PAST ParseWhile(Lexer* pLexer)
		{
			PToken pWhile = pLexer->GetCurrToken();

			if (!pWhile || pWhile->uType != Token_Key || IsWhile(pWhile->sValue) == false)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxException, pLexer->GetCurrDebugInfo());
			}

			PToken pLeftParen = pLexer->GetCurrToken();

			if (!pLeftParen || pLeftParen->uType != Token_LeftParen)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireLeftParen, pLexer->GetCurrDebugInfo());
			}

			LoopAST * pLoop = (LoopAST*)ASTAllocator::GetInstance()->Alloc(SyntaxNodeType_Loop, (tchar*)TEXT("loop"), pLexer->GetCurrDebugInfo());

			PAST pCondExpr = ParseExpression(pLexer);

			if (!pCondExpr)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireExpression, pLexer->GetCurrDebugInfo());
			}

			pLoop->SetCondition(pCondExpr);

			PToken pRightParen = pLexer->GetCurrToken();

			if (!pRightParen || pRightParen->uType != Token_RightParen)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxRequireRightParen, pLexer->GetCurrDebugInfo());
			}

			//解析 true body
			ParseBraceStatements(pLexer, [&pLoop](PAST pStatement) {
				if (pStatement)
				{
					pLoop->AddBody(pStatement);
				}
			});

			return pLoop;
		}
		
		static PAST ParseReturn(Lexer * pLexer)
		{
			PToken pReturn = pLexer->GetCurrToken();

			if (!pReturn || pReturn->uType != Token_Key || IsReturn(pReturn->sValue) == false)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxException, pLexer->GetCurrDebugInfo());
			}

			ReturnAST* pReturnAST = (ReturnAST*)ASTAllocator::GetInstance()->Alloc(SyntaxNodeType_Return, (tchar*)TEXT("return"), pLexer->GetCurrDebugInfo());

			if (ParseEnd(pLexer, false) == false)
			{
				//有返回值
				PAST pExpr = ParseExpression(pLexer);

				pReturnAST->SetValue(pExpr);
			}

			ParseEnd(pLexer);

			return pReturnAST;
		}

		static PAST ParseBreak(Lexer * pLexer)
		{
			PToken pBreak = pLexer->GetCurrToken();

			if (!pBreak || pBreak->uType != Token_Key || IsBreak(pBreak->sValue) == false)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxException, pLexer->GetCurrDebugInfo());
			}

			ParseEnd(pLexer);

			return (BreakAST*)ASTAllocator::GetInstance()->Alloc(SyntaxNodeType_Break, (tchar*)TEXT("break"), pLexer->GetCurrDebugInfo());
		}

		static PAST ParseContinue(Lexer * pLexer)
		{
			PToken pContinue = pLexer->GetCurrToken();

			if (!pContinue || pContinue->uType != Token_Key || IsContinue(pContinue->sValue) == false)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxException, pLexer->GetCurrDebugInfo());
			}

			ParseEnd(pLexer);

			return (ContinueAST*)ASTAllocator::GetInstance()->Alloc(SyntaxNodeType_Continue, (tchar*)TEXT("continue"), pLexer->GetCurrDebugInfo());
		}

		static PAST ParseNumber(Lexer * pLexer)
		{
			PToken pNumber = pLexer->GetCurrToken();

			if (!pNumber || pNumber->uType != Token_Number)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxInvalidIdentifier, pLexer->GetCurrDebugInfo());
			}

			NumberAST* pNumberAST = (NumberAST*)ASTAllocator::GetInstance()->Alloc(SyntaxNodeType_Number, (tchar*)TEXT("number"), pLexer->GetCurrDebugInfo());

			pNumberAST->SetValue(pNumber->sValue);

			return pNumberAST;
		}

		static PAST ParseString(Lexer * pLexer)
		{
			PToken pString = pLexer->GetCurrToken();

			if (!pString || pString->uType != Token_String)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxInvalidIdentifier, pLexer->GetCurrDebugInfo());
			}

			StringAST* pStringAST = (StringAST*)ASTAllocator::GetInstance()->Alloc(SyntaxNodeType_String, (tchar*)TEXT("string"), pLexer->GetCurrDebugInfo());

			pStringAST->SetValue(pString->sValue);

			return pStringAST;
		}

		static PAST ParseVariableRead(Lexer* pLexer)
		{
			PToken pVariable = pLexer->GetCurrToken();

			if (!pVariable || pVariable->uType != Token_Key)
			{
				ScriptException::OnException(ScriptErrors::E_SyntaxInvalidIdentifier, pLexer->GetCurrDebugInfo());
			}

			VariableReadAST* pVariableAST = (VariableReadAST*)ASTAllocator::GetInstance()->Alloc(SyntaxNodeType_VariableRead, pVariable->sValue, pLexer->GetCurrDebugInfo());

			return pVariableAST;
		}


	public:
		static PAST BuildAST(PAST * pRoot, tchar* sModuleScript)
		{
			uint uLength = (uint)tstrlen(sModuleScript);
			uint uAllocSize = sizeof(Token) * uLength + sizeof(tchar) * uLength + 1;

			pvoid pBuffer = (pvoid)PNew byte[uAllocSize];

			DebugInfo dbg = { 0 };

			if (pBuffer == NULL)
			{
				ScriptException::OnException(E_MemoryAllocateFailed, dbg);
				return NULL;
			}

			Lexer lexer;
			if (!lexer.Parse(sModuleScript, uLength, pBuffer)) return NULL;

			PToken pToken = lexer.GetCurrToken(false);
			PAST pFirstNode = NULL;

			while (pToken)
			{
				if (pToken->uType == Token_Key)
				{
					PAST pNode = ParseComponent(&lexer);
					if (pNode && pFirstNode == NULL) pFirstNode = pNode;
				}
				else
				{
					lexer.MoveNextToken();
				}

				pToken = lexer.GetCurrToken(false);
			}

			if (pRoot) *pRoot = pFirstNode;
			return pFirstNode;
		}
	};
}




#endif
