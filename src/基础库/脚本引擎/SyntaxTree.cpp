#include "pch.h"

using namespace SimpleScript;

ASTAllocator* g_pASTAllocator = NULL;

ASTAllocator::ASTAllocator()
{
	InitListHead(&this->m_lstNeedFree);

	g_pASTAllocator = this;
}

ASTAllocator::~ASTAllocator()
{
	PListHead pTemp = this->m_lstNeedFree.Next;

	while (pTemp != &this->m_lstNeedFree)
	{
		PListHead next = pTemp->Next;
		PAST pAST = ListEntry(pTemp, AST, list);

		ListDel(&pAST->list);
		PDelete(pAST);

		pTemp = next;
	}
}

ASTAllocator* ASTAllocator::GetInstance()
{
	if (g_pASTAllocator == NULL)
	{
		g_pASTAllocator = PNew ASTAllocator();
	}

	return g_pASTAllocator;
}

PAST ASTAllocator::Alloc(uint uType, tchar* sName, DebugInfo debug)
{
	PAST pAST = NULL;

	switch (uType)
	{
	case SyntaxNodeType_Component:
		{
			pAST = PNew ComponentAST(sName, debug);
		}
		break;
	case SyntaxNodeType_NewComponent:
		{
			pAST = PNew NewComponentAST(sName, debug);
		}
		break;
	case SyntaxNodeType_VariableDefine:
		{
			pAST = PNew VariableDefineAST(sName, debug);
		}
		break;
	case SyntaxNodeType_FunctionDefine:
		{
			pAST = PNew FunctionDefineAST(sName, debug);
		}
		break;

	case SyntaxNodeType_Condition:
		{
			pAST = PNew ConditionAST(sName, debug);
		}
		break;

	case SyntaxNodeType_Loop:
		{
			pAST = PNew LoopAST(sName, debug);
		}
		break;

	case SyntaxNodeType_FunctionCall:
		{
			pAST = PNew FunctionCallAST(sName, debug);
		}
		break;
	case SyntaxNodeType_ArrayAccess:
		{
			pAST = PNew ArrayAccessAST(sName, debug);
		}
		break;

	case SyntaxNodeType_UnaryOp:
		{
			pAST = PNew UnaryOpAST(sName, debug);
		}
		break;
	case SyntaxNodeType_BinOp:
		{
			pAST = PNew BinOpAST(sName, debug);
		}
		break;
	case SyntaxNodeType_ConditionOp:
		{
			//暂时不支持
			//pAST = PNew ConditionOpAST(sName, debug);
		}
		break;

	case SyntaxNodeType_Number:
		{
			pAST = PNew NumberAST(sName, debug);
		}
		break;
	case SyntaxNodeType_String:
		{
			pAST = PNew StringAST(sName, debug);
		}
		break;
	case SyntaxNodeType_VariableRead:
		{
			pAST = PNew VariableReadAST(sName, debug);
		}
		break;
	case SyntaxNodeType_Return:
		{
			pAST = PNew ReturnAST(sName, debug);
		}
		break;
	case SyntaxNodeType_Break:
		{
			pAST = PNew BreakAST(sName, debug);
		}
		break;
	case SyntaxNodeType_Continue:
		{
			pAST = PNew ContinueAST(sName, debug);
		}
		break;
	}

	if (pAST == NULL)
	{
		ScriptException::OnException(E_MemoryAllocateFailed, debug);
	}

	ListAddTail(&pAST->list, &this->m_lstNeedFree);

	return pAST;
}

void ASTAllocator::Release(PAST pAST)
{
	ListDel(&pAST->list);

	PDelete(pAST);
}