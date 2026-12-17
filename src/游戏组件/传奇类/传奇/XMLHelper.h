/*****************************************************************
* File Name		: XMLHelper.h
* Description	: 
* Author		: 
* Date			: 2022-02-27 17:10:54
*****************************************************************/
#ifndef XMLHelper_H_2022_02_27_17_10_54
#define XMLHelper_H_2022_02_27_17_10_54





class XMLHelper
{
private:
	tinyxml2::XMLDocument					m_doc;

public:
	XMLHelper()
	{

	}
	~XMLHelper()
	{

	}

public:
	XMLElement* OpenXML(const char* sFile)
	{
		XMLError xmlResult = this->m_doc.LoadFile(sFile);

		if (xmlResult != XML_SUCCESS)
		{
			switch (xmlResult)
			{
			case XML_NO_ATTRIBUTE:
				{
					ErrorLog(TEXT("读取配置文件(%S)失败, 未找到对应的属性"), sFile);
				}
				break;
			case XML_WRONG_ATTRIBUTE_TYPE:
				{
					ErrorLog(TEXT("读取配置文件(%S)失败, 错误的属性类型"), sFile);
				}
				break;
			case XML_ERROR_FILE_NOT_FOUND:
				{
					ErrorLog(TEXT("读取配置文件(%S)失败, 文件打开失败"), sFile);
				}
				break;
			case XML_ERROR_FILE_COULD_NOT_BE_OPENED:
				{
					ErrorLog(TEXT("读取配置文件(%S)失败, 文件名不正确"), sFile);
				}
				break;
			case XML_ERROR_FILE_READ_ERROR:
				{
					ErrorLog(TEXT("读取配置文件(%S)失败, 文件读取失败"), sFile);
				}
				break;
			case XML_ERROR_PARSING_ELEMENT:
			case XML_ERROR_PARSING_ATTRIBUTE:
			case XML_ERROR_PARSING_TEXT:
			case XML_ERROR_PARSING_CDATA:
			case XML_ERROR_PARSING_COMMENT:
			case XML_ERROR_PARSING_DECLARATION:
			case XML_ERROR_PARSING_UNKNOWN:
			case XML_ERROR_EMPTY_DOCUMENT:
			case XML_ERROR_MISMATCHED_ELEMENT:
			case XML_ERROR_PARSING:
			case XML_CAN_NOT_CONVERT_TEXT:
			case XML_NO_TEXT_NODE:
			case XML_ELEMENT_DEPTH_EXCEEDED:
				{
					ErrorLog(TEXT("读取配置文件(%S), 错误码：%d"), sFile, xmlResult);
				}
				break;
			default:
				{
					ErrorLog(TEXT("读取配置文件(%S), 错误码：%d"), sFile, xmlResult);
				}
			}

			return NULL;
		}

		XMLElement* pXmlRoot = this->m_doc.FirstChildElement("Root");

		if (pXmlRoot == NULL)
		{
			ErrorLog(TEXT("读取配置文件(%S)失败, Root节点不存在"), sFile);
		}

		return pXmlRoot;
	}

	uint GetChildElementCount(XMLElement* pXml, const char* sName)
	{
		uint uCount = 0;

		this->EnumChildElements(pXml, sName, [](XMLElement* pXMLChild, pvoid pCustomData) {
			uint* pCount = (uint *)pCustomData;

			*pCount = *pCount + 1;

			return true;
		}, &uCount);

		return uCount;
	}

	bool EnumChildElements(XMLElement* pXml, const char* sName, std::function<bool(XMLElement*, pvoid pCustomData)> pfnOnChildElement, pvoid pCustomData)
	{
		for (XMLElement* pXmlChild = pXml->FirstChildElement(sName); pXmlChild != NULL; pXmlChild = pXmlChild->NextSiblingElement(sName))
		{
			if (pfnOnChildElement(pXmlChild, pCustomData) == false) return false;
		}

		return true;
	}
};




#endif
