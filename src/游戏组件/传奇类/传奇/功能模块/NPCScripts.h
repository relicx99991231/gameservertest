/*****************************************************************
* File Name		: NPCScripts.h
* Description	: 
* Author		: 
* Date			: 2022-10-30 10:10:11
*****************************************************************/
#ifndef NPCScripts_H_2022_10_30_10_10_11
#define NPCScripts_H_2022_10_30_10_10_11




/*
 * NPC参数：
 *		角色
 *		地图ID
 *		
 * 角色升级NPC
 * 地图传送NPC（10个地图）
 * 装备强化NPC
 * 
 * 
 * 
 * 
 */

/*



[@Main]
{
#IF
CHECKDC > 10000
CHECKITEM 1 1000
#ACT
TAKEITEM 1 1000
MAPMOVE 3 1 1
#ELSE
MSGBOX 条件不满足，无法进入该地图！
}

<NPCScript>
	<Staments>
		<Item id="">
			<Logic id="" >
		</Items>
	</Staments>
</NPCScript>





函数定义:
function 函数名()
{
	逻辑过程
}

逻辑过程定义:
函数(参数1, 参数2, ...)
函数(参数1, 参数2, ...)



变量定义:
let 变量名:变量类型 = 初始值;

函数定义:
function 函数名(参数:变量类型, 参数:变量类型)
{
	表达式
	表达式
}

表达式:
变量 = 值
变量 = 函数()

条件表达式
if (条件){
}
else if(条件)
{
}
else{
}

循环表达式
for (表达式;条件;表达式)
{
	表达式
}







*/


bool Parse(((((((((((((((((input) {
	let currentChar = input[0];
	let currentIndex = 0;

	while (currentIndex < input.length) {
		if (currentChar == = " ") {
			currentIndex++;
			currentChar = input[currentIndex];
			continue;
		}
		else if (currentChar == = "\n") {
			currentIndex++;
			currentChar = input[currentIndex];
			tokens.push({ type: "newline" });
			continue;
		}
		else if (currentChar == = ":") {
			tokens.push({ type: "colon" });
		}
		else if (currentChar == = "=") {
			tokens.push({ type: "equals" });
		}
		else if (currentChar == = "(") {
			tokens.push({ type: "lparen" });
		}
		else if (currentChar == = ")") {
			tokens.push({ type: "rparen" });
		}
		else if (currentChar == = "{") {
			tokens.push({ type: "lbrace" });
		}
		else if (currentChar == = "}") {
			tokens.push({ type: "rbrace" });
		}
		else if (currentChar == = ";") {
			tokens.push({ type: "semicolon" });
		}
		else if (currentChar.match(/ [a - zA - Z] / )) {
			let identifier = "";
			while (currentChar && currentChar.match(/ [a - zA - Z] / )) {
				identifier += currentChar;
				currentIndex++;
				currentChar = input[currentIndex];
			}
			tokens.push({ type: "identifier", value : identifier });
			continue;
		}
		currentIndex++;
		currentChar = input[currentIndex];
	}
}



bool Parse(char * sCodes)
{
	const char * sDelimiters = " \t\n";

	char * sToken = strtok(sCodes, sDelimiters);

	while (sToken != NULL)
	{
		if (strcmp(sToken, "function") == 0)
		{
			char functionName[100];
			char* parameters[100];
			int paramCount = 0;

			strcpy(functionName, strtok(NULL, delimiters));
			token = strtok(NULL, delimiters);

			while (strcmp(token, ")") != 0) {
				parameters[paramCount++] = token;
				token = strtok(NULL, delimiters);
			}

			parseFunction(functionName, parameters, paramCount);
		}
		else {
			printf("Variable: '%s'\n", token);
		}

		token = strtok(NULL, delimiters);
	}
}


#endif
