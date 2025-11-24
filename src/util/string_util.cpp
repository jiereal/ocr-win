#include "string_util.h"
#include <locale>
#include <codecvt>

std::wstring StringToWString(const std::string& utf8) {
    return std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(utf8);
}