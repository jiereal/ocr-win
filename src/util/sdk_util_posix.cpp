#include "pch.h"
#include "sdk_util.h"

#if defined(OS_POSIX)

NAMESPACE_NIMSDK_BEGIN

bool NimSdk::CSdkUtil::ThrowExceptionArgsError(IN const TCHAR * file, IN const TCHAR * function, IN unsigned int line, IN Isolate* isolate, IN const std::wstring& exception_text)
{
	return true;
}

std::string CSdkUtil::StringToUTF8(const std::string & str)
{
    return NULL;
}

std::string CSdkUtil::UTF8ToString(const std::string & str)
{
    return NULL;
}

std::wstring CSdkUtil::String2Wstring(const std::string & str)
{
    return NULL;
}

std::string CSdkUtil::Wstring2String(const std::wstring & wstr)
{
    return NULL;
}

NAMESPACE_NIMSDK_END

#endif // OS_POSIX
