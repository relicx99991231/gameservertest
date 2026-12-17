/*****************************************************************
* File Name		: SyntaxTree.h
* Description	: 
* Author		: 
* Date			: 2023-08-09 22:49:09
*****************************************************************/
#ifndef SyntaxTree_H_2023_08_09_22_49_09
#define SyntaxTree_H_2023_08_09_22_49_09








namespace SimpleScript
{
	/*
	 * 代码逻辑
	 *		所有的元素都是一个组件，组件是一个基础实体，可以包含子组件，组件有功能接口，变量，常量
	 *		
	 *		组件定义：
	 *			component 组件名
	 *			{
	 *			variables://如果存在export 则该变量可以被外部访问
	 *				变量类型 变量名 = 初始值（数字默认为0，字符串默认为空）;
	 * 
	 * 
	 *			functions://如果存在export 则该接口可以被外部访问
	 *				返回值 函数名(参数){
	 *					函数主体
	 *				}
	 *			}
	 * 
	 * 
	 * 
	 *		所有的组件都可以被引用，引用的组件可以被使用，引用的组件可以被继承，引用的组件可以被实例化
	 *		
	 * 
	 *		script engine:
	 *			load all script files.
	 *			build global comp list.
	 * 
	 *		
	 * 
	 *		var comp = new 组件名;
	 * 
	 */

	enum SyntaxNodeType
	{
		SyntaxNodeType_Component,							// 组件 component 组件名 {组件体}
		SyntaxNodeType_NewComponent,						// 组件实例 new 组件名

		SyntaxNodeType_VariableDefine,						// 变量 变量类型 变量名 = 变量初始值
		SyntaxNodeType_FunctionDefine,						// 函数 返回值 函数名(参数列表) {函数体}

		SyntaxNodeType_FunctionArgument,					// 函数参数 参数名:参数类型

		SyntaxNodeType_Condition,							// 条件语句 if (条件) {真语句} else {假语句}
		SyntaxNodeType_Loop,								// 循环语句 for (初始化; 条件; 迭代) {循环体}

		SyntaxNodeType_FunctionCall,						// 函数调用 函数名(参数列表)
		SyntaxNodeType_ArrayAccess,							// 数组访问 数组名[索引]

		SyntaxNodeType_UnaryOp,								// 一元运算符 ++ -- ! ~
		SyntaxNodeType_BinOp,								// 二元运算符 + - * / % & | ^ << >> && || == != < <= > >=
		SyntaxNodeType_ConditionOp,							// 条件运算符 ?:

		SyntaxNodeType_Number,								// 数字
		SyntaxNodeType_String,								// 字符串
		SyntaxNodeType_VariableRead,						// 标识符

		SyntaxNodeType_Return,								// 返回语句 return 表达式
		SyntaxNodeType_Break,								// 跳出语句 break
		SyntaxNodeType_Continue,							// 继续语句 continue

		SyntaxNodeType_Max
	};

	enum UnaryOpType
	{
		UnaryOpType_None,

		UnaryOpType_Negative,								// -  负号
		UnaryOpType_IncrementLeft,							// ++ 递增
		UnaryOpType_IncrementRight,							// ++ 递增
		UnaryOpType_DecrementLeft,							// -- 递减
		UnaryOpType_DecrementRight,							// -- 递减
		UnaryOpType_LogicalNot,								// !  逻辑非
		UnaryOpType_BitwiseNot,								// ^  按位取反
	};

	enum BinOpType
	{
		BinOpType_None,
		//算术操作 + - * / % 需要用全称
		BinOpType_Addition,									// +
		BinOpType_Subtraction,								// -
		BinOpType_Multiplication,							// *
		BinOpType_Division,									// /
		BinOpType_Modulus,									// %

		//关系操作符 == != < <= > >=
		BinOpType_Equal,									// ==
		BinOpType_NotEqual,									// !=
		BinOpType_Less,										// <
		BinOpType_LessEqual,								// <=
		BinOpType_Greater,									// >
		BinOpType_GreaterEqual,								// >=

		//逻辑操作符 && ||
		BinOpType_LogicalAnd,								// &&
		BinOpType_LogicalOr,								// ||

		//位操作符 & | ^ << >>
		BinOpType_BitwiseAnd,								// &
		BinOpType_BitwiseOr,								// |
		BinOpType_BitwiseXor,								// ^
		BinOpType_BitwiseShiftLeft,							// <<
		BinOpType_BitwiseShiftRight,						// >>

		//赋值操作符 = += -= *= /= %=
		BinOpType_Assignment,								// =
		BinOpType_AdditionAssignment,						// +=
		BinOpType_SubtractionAssignment,					// -=
		BinOpType_MultiplicationAssignment,					// *=
		BinOpType_DivisionAssignment,						// /=
		BinOpType_ModulusAssignment,						// %=
		BinOpType_BitwiseAndAssignment,						// &=
		BinOpType_BitwiseOrAssignment,						// |=
	};


	typedef class AST*						PAST;
	typedef std::map<std::tstring, PAST>	ASTMap;	
	typedef std::list<PAST>					ASTList;

	class AST
	{
	public:
		ListHead							list;

	private:
		uint								m_uType;
		tchar *								m_sName;

		DebugInfo							m_debug;

	public:
		AST(uint uType, tchar * sName, DebugInfo debug)
		{
			this->m_uType = uType;
			this->m_sName = sName;

			this->m_debug = debug;
		}

	public:
		uint GetType() { return this->m_uType; }
		tchar * GetName() { return this->m_sName; }
		DebugInfo GetDebug() { return this->m_debug; }
		bool IsSameName(tchar * sName) { return tstrcmp(this->m_sName, sName) == 0; }

		PAST FindAST(PListHead pHead, tchar * sName)
		{
			PListHead plhTemp = pHead->Next;

			while (plhTemp != pHead)
			{
				PAST pAST = ListEntry(plhTemp, AST, list);

				if (pAST->IsSameName(sName))
				{
					return pAST;
				}

				plhTemp = plhTemp->Next;
			}

			return NULL;
		}

		bool AddAST(PListHead pHead, PAST p)
		{
			if (this->FindAST(pHead, p->GetName()))
			{
				ScriptException::OnException(E_SyntaxRepeatDefine, p->GetDebug());
			}

			ListAddTail(&p->list, pHead);
		}
	};

	
	class ComponentAST : public AST
	{
		ListHead							m_listChilds;

	public:
		ComponentAST(tchar* sComponentName, DebugInfo debug) : AST(SyntaxNodeType_Component, sComponentName, debug)
		{
			InitListHead(&this->m_listChilds);
		}

		void AddChild(PAST p) { this->AddAST(&this->m_listChilds, p); }
		PAST FindChild(tchar* sName) { return this->FindAST(&this->m_listChilds, sName); }
	};

	class NewComponentAST : public AST
	{
	private:
		AST *								m_pComponent;

	public:
		NewComponentAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_NewComponent, sName, debug)
		{
			this->m_pComponent = NULL;
		}

		void SetComponent(PAST p) { this->m_pComponent = p; }

		PAST GetComponent() { return this->m_pComponent; }
	};

	class VariableDefineAST : public AST
	{
	private:
		tchar *								m_sVarType;
		PAST								m_pDefValue;

	public:
		VariableDefineAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_VariableDefine, sName, debug)
		{
			this->m_sVarType = NULL;
			this->m_pDefValue = NULL;
		}

		void SetVariable(tchar* sType, PAST pExpr) { this->m_sVarType = sType; this->m_pDefValue = pExpr; }
	};

	class FunctionDefineAST : public AST
	{
	private:
		tchar *								m_sReturnType;
		ListHead							m_lstArguments;

		ListHead							m_lstVariables;
		ListHead							m_lstStatements;


	public:
		FunctionDefineAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_FunctionDefine, sName, debug)
		{
			this->m_sReturnType = NULL;

			InitListHead(&this->m_lstArguments);
			InitListHead(&this->m_lstVariables);
			InitListHead(&this->m_lstStatements);
		}

		void SetReturnType(tchar * sType)
		{
			this->m_sReturnType = sType;
		}

		void AddArgument(AST* p)
		{
			this->AddAST(&this->m_lstArguments, p);
		}

		void AddVariable(AST* p)
		{
			this->AddAST(&this->m_lstVariables, p);
		}

		void AddStatement(AST* p)
		{
			ListAddTail(&p->list, &this->m_lstStatements);
		}
	};

	class FunctionArgumentAST : public AST
	{
	private:
		tchar *								m_sArgType;

	public:
		FunctionArgumentAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_FunctionArgument, sName, debug)
		{
			this->m_sArgType = NULL;
		}

		void SetArgumentType(tchar* sType)
		{
			this->m_sArgType = sType;
		}
	};

	class ConditionAST : public AST
	{
	private:
		AST *								m_pCond;
		ListHead							m_lstBodyTrue;
		ListHead							m_lstBodyFalse;

	public:
		ConditionAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_Condition, sName, debug)
		{
			this->m_pCond = NULL;

			InitListHead(&this->m_lstBodyTrue);
			InitListHead(&this->m_lstBodyFalse);
		}

		void SetCondition(AST* p) { this->m_pCond = p; }

		void AddBodyTrue(AST* p)
		{
			ListAddTail(&p->list, &this->m_lstBodyTrue);
		}

		void AddBodyFalse(AST* p)
		{
			ListAddTail(&p->list, &this->m_lstBodyTrue);
		}
	};

	class LoopAST : public AST
	{
	private:
		AST *								m_pCond;

		ListHead							m_lstInit;
		ListHead							m_lstIter;
		ListHead							m_lstBody;

	public:
		LoopAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_Loop, sName, debug)
		{
			this->m_pCond = NULL;

			InitListHead(&this->m_lstInit);
			InitListHead(&this->m_lstIter);
			InitListHead(&this->m_lstBody);
		}

		void SetCondition(AST* p) { this->m_pCond = p; }

		void AddInit(AST* p)
		{
			ListAddTail(&p->list, &this->m_lstInit);
		}

		void AddIter(AST* p)
		{
			ListAddTail(&p->list, &this->m_lstIter);
		}

		void AddBody(AST* p)
		{
			ListAddTail(&p->list, &this->m_lstBody);
		}
	};

	class FunctionCallAST : public AST
	{
	private:
		tchar *								m_sFuncName;
		ListHead							m_lstArgs;

	public:
		FunctionCallAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_FunctionCall, sName, debug)
		{
			this->m_sFuncName = NULL;
			InitListHead(&this->m_lstArgs);
		}

		void SetFunction(tchar * sFuncName) { this->m_sFuncName = sFuncName; }

		void AddArg(AST* p)
		{
			ListAddTail(&p->list, &this->m_lstArgs);
		}
	};

	class ArrayAccessAST : public AST
	{
	private:
		AST *								m_pArray;
		AST *								m_pIndex;

	public:
		ArrayAccessAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_ArrayAccess, sName, debug)
		{
			this->m_pArray = NULL;
			this->m_pIndex = NULL;
		}

		void SetArray(AST* p) { this->m_pArray = p; }

		void SetIndex(AST* p) { this->m_pIndex = p; }
	};
	class UnaryOpAST : public AST
	{
	private:
		uint								m_uOpType;
		AST*								m_pOperand;

	public:
		UnaryOpAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_UnaryOp, sName, debug)
		{
			this->m_uOpType = UnaryOpType_None;
			this->m_pOperand = NULL;
		}

		void SetOpType(uint u) { this->m_uOpType = u; }

		void SetOperand(AST* p) { this->m_pOperand = p; }
	};

	class BinOpAST : public AST
	{
	private:
		uint								m_uOpType;
		AST *								m_pLeft;
		AST *								m_pRight;

	public:
		BinOpAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_BinOp, sName, debug)
		{
			this->m_uOpType = BinOpType_None;
			this->m_pLeft = NULL;
			this->m_pRight = NULL;
		}

		void SetOpType(uint u) { this->m_uOpType = u; }

		void SetLeft(AST* p) { this->m_pLeft = p; }

		void SetRight(AST* p) { this->m_pRight = p; }
	};

	class NumberAST : public AST
	{
	private:
		tchar *								m_sValue;

	public:
		NumberAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_Number, sName, debug)
		{
			this->m_sValue = NULL;
		}

		void SetValue(tchar * s) { this->m_sValue = s; }
	};

	class StringAST : public AST
	{
	private:
		tchar *								m_sValue;

	public:
		StringAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_String, sName, debug)
		{
			this->m_sValue = NULL;
		}

		void SetValue(tchar * s) { this->m_sValue = s; }
	};

	class VariableReadAST : public AST
	{
	public:
		VariableReadAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_VariableRead, sName, debug)
		{
		}
	};

	class ReturnAST : public AST
	{
	private:
		AST *								m_pValue;

	public:
		ReturnAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_Return, sName, debug)
		{
			this->m_pValue = NULL;
		}

		void SetValue(AST* p) { this->m_pValue = p; }
	};

	class BreakAST : public AST
	{
	public:
		BreakAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_Break, sName, debug)
		{
		}
	};

	class ContinueAST : public AST
	{
	public:
		ContinueAST(tchar* sName, DebugInfo debug) : AST(SyntaxNodeType_Continue, sName, debug)
		{
		}
	};



	class ASTAllocator
	{
	private:
		ListHead							m_lstNeedFree;


	public:
		ASTAllocator();

		~ASTAllocator();

		static ASTAllocator* GetInstance();

		PAST Alloc(uint uType, tchar* sName, DebugInfo debug);
		void Release(PAST pAST);
	};


	/*
	typedef struct AST
	{
		uint					uType;

		tchar *					sName;

		DebugInfo				debug;

		struct AST*				pNext;
		struct AST*				pPrev;
		struct AST*				pParent;

		union {
			struct  
			{
				AST*			pImportModules;
				AST*			pExportVariables;
				AST*			pExportFunctions;
			}Module;

			struct
			{
				AST*			pArgs;
				AST*			pBody;
			}Function;

			struct
			{
				AST*			pCond;
				AST*			pTrue;
				AST*			pFalse;
			}Condition;

			struct
			{
				AST*			pInit;
				AST*			pCond;
				AST*			pIter;
				AST*			pBody;
			}Loop;

			struct 
			{
				uint			uType;
				int64			n64Value;
				tchar *			sValue;
			}Literal;

			struct
			{
				uint			uType;
				int64			n64Value;
				tchar *			sValue;
			}Variable;

			struct 
			{
				uint			uType;
				int64			n64Value;
				tchar *			sValue;
			}VariableSet;

			struct
			{
				AST*			pArgs;
				AST*			pFunc;
			}FunctionCall;

			struct
			{
				uint			uOp;

				AST*			pChild;
			}UnaryOp;

			struct
			{
				uint			uOp;

				AST*			pLeft;
				AST*			pRight;
			}BinOp;

			struct
			{
				AST*			pCond;
				AST*			pTrue;
				AST*			pFalse;
			}ConditionOp;

		}Data;
	}*PAST;
	*/



};






#endif
