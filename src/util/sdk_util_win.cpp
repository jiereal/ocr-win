#include "pch.h"
#include "sdk_util.h"

#if defined(OS_WIN)
#include <windows.h>
#include <tchar.h>
#include <wchar.h>

#define MAX_LOGGER_BUF 1024

NAMESPACE_NIMSDK_BEGIN

bool NimSdk::CSdkUtil::ThrowExceptionArgsError(IN const TCHAR * file, IN const TCHAR * function, IN unsigned int line, IN Isolate* isolate, IN const std::wstring& exception_text)
{
	if (NULL == isolate)
		return false;

	TCHAR text[MAX_LOGGER_BUF] = { 0 };
	_stprintf_s(text, sizeof(text) / sizeof(TCHAR), _T("[%s - %s - %u] %s"), file, function, line, exception_text.c_str());
	std::string error_text = "";
#ifdef _UNICODE
	int size = WideCharToMultiByte(CP_UTF8, 0, text, wcslen(text), NULL, 0, NULL, NULL);
	char* str8 = (char *)malloc(size + 1);
	WideCharToMultiByte(CP_UTF8, 0, str, wcslen(text), str8, size, NULL, NULL);
	str8[size] = '\0';
	error_text = str8;
#else
	error_text = _strdup(text);
#endif
	isolate->ThrowException(Exception::TypeError(String::NewFromUtf8(isolate, error_text.c_str(), NewStringType::kNormal).ToLocalChecked()));
	return true;
}

std::string CSdkUtil::StringToUTF8(const std::string & str)
{
	int nwLen = ::MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, NULL, 0);

	wchar_t * pwBuf = new wchar_t[nwLen + 1];//一定要加1，不然会出现尾巴 
	ZeroMemory(pwBuf, nwLen * 2 + 2);

	::MultiByteToWideChar(CP_ACP, 0, str.c_str(), str.length(), pwBuf, nwLen);

	int nLen = ::WideCharToMultiByte(CP_UTF8, 0, pwBuf, -1, NULL, NULL, NULL, NULL);

	char * pBuf = new char[nLen + 1];
	ZeroMemory(pBuf, nLen + 1);

	::WideCharToMultiByte(CP_UTF8, 0, pwBuf, nwLen, pBuf, nLen, NULL, NULL);

	std::string retStr(pBuf);

	delete[]pwBuf;
	delete[]pBuf;

	pwBuf = NULL;
	pBuf = NULL;

	return retStr;
}

std::string CSdkUtil::UTF8ToString(const std::string & str)
{
	int nwLen = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, NULL, 0);

	wchar_t * pwBuf = new wchar_t[nwLen + 1];//一定要加1，不然会出现尾巴
	memset(pwBuf, 0, nwLen * 2 + 2);

	MultiByteToWideChar(CP_UTF8, 0, str.c_str(), str.length(), pwBuf, nwLen);

	int nLen = WideCharToMultiByte(CP_ACP, 0, pwBuf, -1, NULL, NULL, NULL, NULL);

	char * pBuf = new char[nLen + 1];
	memset(pBuf, 0, nLen + 1);

	WideCharToMultiByte(CP_ACP, 0, pwBuf, nwLen, pBuf, nLen, NULL, NULL);

	std::string retStr = pBuf;

	delete[]pBuf;
	delete[]pwBuf;

	pBuf = NULL;
	pwBuf = NULL;

	return retStr;
}

std::wstring CSdkUtil::String2Wstring(const std::string & str)
{
	std::wstring result;
	//获取缓冲区大小，并申请空间，缓冲区大小按字符计算  
	int len = MultiByteToWideChar(CP_ACP, 0, str.c_str(), str.size(), NULL, 0);
	wchar_t *buffer = new wchar_t[len + 1];
	//多字节编码转换成宽字节编码  
	MultiByteToWideChar(CP_ACP, 0, str.c_str(), str.size(), buffer, len);
	buffer[len] = '\0';             //添加字符串结尾  
	//删除缓冲区并返回值  
	result.append(buffer);
	delete[] buffer;
	return result;
}

std::string CSdkUtil::Wstring2String(const std::wstring & wstr)
{
	std::string result;
	//获取缓冲区大小，并申请空间，缓冲区大小事按字节计算的
	int len = WideCharToMultiByte(CP_ACP, 0, wstr.c_str(), wstr.size(), NULL, 0, NULL, NULL);
	char* buffer = new char[len + 1];
	//宽字节编码转换成多字节编码  
	WideCharToMultiByte(CP_ACP, 0, wstr.c_str(), wstr.size(), buffer, len, NULL, NULL);
	buffer[len] = '\0';
	//删除缓冲区并返回值  
	result.append(buffer);
	delete[] buffer;
	return result;
}

NAMESPACE_NIMSDK_END

#endif // OS_WIN