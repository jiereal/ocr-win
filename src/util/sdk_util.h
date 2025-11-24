#ifndef SDK_UTIL_H
#define SDK_UTIL_H

#include "v8.h"
#include "base_build_config.h"

#if defined(OS_POSIX)
typedef char TCHAR;
#endif

NAMESPACE_NIMSDK_BEGIN

// 异常类型
enum EN_EXCEPTION_ERROR
{
	kExceptionCreateInstanceError,			// 创建实例错误

	kExceptionArgsCountError,				// 参数数量错误
	kExceptionArgsTypeError,				// 参数类型错误
	kExceptionArgsParseError,				// 参数解析错误
};

// v8对象转值返回码
enum EN_V8_OBJ_TO_VALUE_RET
{
	kV8ObjToValueRetSuccess,				// 成功
	kV8ObjToValueRetPropNotExist,			// 属性不存在
	kV8ObjToValueRetIndexNotExist,			// 索引不存在
	kV8ObjToValueRetError					// 错误
};

class CSdkUtil
{
private:
	CSdkUtil(void);
	DISALLOW_COPY_AND_ASSIGN(CSdkUtil);

public:
	/*
	v8参数转换
	args： v8入参
	index： args
	value： 出参
	*/
	template <class T>
	static bool V8ArgsToValue(IN const FunctionCallbackInfo<Value>& args, IN unsigned int index, OUT T& value);

	/*
	v8数据类型转换
	isolate： 
	*/
	static bool V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT std::list<std::string>& value);
	static bool V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT std::string& value);
	static bool V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT int32_t& value);
	static bool V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT int64_t& value);
	static bool V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT uint32_t& value);
	static bool V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT double& value);
	static bool V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT bool& value);

	/*
	数据类型转v8数据类型
	*/
	static bool ValueToV8LocalValue(IN Isolate* isolate, IN const std::string& value, OUT Local<Value>& v8_local_value);
	static bool ValueToV8LocalValue(IN Isolate* isolate, IN const int32_t& value, OUT Local<Value>& v8_local_value);
	static bool ValueToV8LocalValue(IN Isolate* isolate, IN const int64_t& value, OUT Local<Value>& v8_local_value);
	static bool ValueToV8LocalValue(IN Isolate* isolate, IN const uint32_t& value, OUT Local<Value>& v8_local_value);
	static bool ValueToV8LocalValue(IN Isolate* isolate, IN const double& value, OUT Local<Value>& v8_local_value);
	static bool ValueToV8LocalValue(IN Isolate* isolate, IN const bool& value, OUT Local<Value>& v8_local_value);

	/*
	通过key，获取v8对象本地值
	*/
	static bool GetV8ObjLocalValue(IN const Local<Object>& obj, IN const char* key_name, OUT Local<Value>& value);
	static bool GetV8ObjLocalValue(IN const Local<Object>& obj, IN uint32_t index, OUT Local<Value>& value);

	/*
	通过key，获取v8对象属性值
	*/
	template <class T>
	static EN_V8_OBJ_TO_VALUE_RET GetV8ObjPropToValue(IN const Local<Object>& obj, IN const char* key_name, OUT T& value);
	template <class T>
	static EN_V8_OBJ_TO_VALUE_RET GetV8ObjPropToValue(IN const Local<Object>& obj, IN uint32_t index, OUT T& value);

	/*
	通过key，设置v8对象本地值
	*/
	static bool SetV8ObjLocalValue(IN const char* key_name, IN const Local<Value>& value, IN OUT Local<Object>& obj);
	static bool SetV8ObjLocalValue(IN uint32_t index, IN const Local<Value>& value, IN OUT Local<Object>& obj);

	/* 
	通过key，设置v8对象本地值
	*/
	template <class T>
	static bool SetV8ObjPropToLocalValue(IN const T& value, IN const char* key_name, IN OUT Local<Object>& obj);

	// 抛出异常，参数错误
	static bool ThrowExceptionArgsError(IN const TCHAR * file, IN const TCHAR * function, IN unsigned int line, IN Isolate* isolate, IN EN_EXCEPTION_ERROR eType);
	static bool ThrowExceptionArgsError(IN const TCHAR * file, IN const TCHAR * function, IN unsigned int line, IN Isolate* isolate, IN const std::wstring& exception_text);

	// std::string 转换为 UTF-8 编码
	static std::string StringToUTF8(const std::string & str);

	// UTF-8 编码 转换为 std::string
	static std::string UTF8ToString(const std::string & str);

	// 将string转换成wstring  
	static std::wstring String2Wstring(const std::string & str);

	// 将wstring转换成string  
	static std::string Wstring2String(const std::wstring & wstr);
};

template <class T>
bool CSdkUtil::V8ArgsToValue(IN const FunctionCallbackInfo<Value>& args, IN unsigned int index, OUT T& value)
{
	if (args.Length() < index)
		return false;

	Isolate *isolate = args.GetIsolate();
	return V8LocalValueToValue(isolate, args[index], value);
}

template <class T>
EN_V8_OBJ_TO_VALUE_RET CSdkUtil::GetV8ObjPropToValue(IN const Local<Object>& obj, IN const char* key_name, OUT T& value)
{
	if (NULL == key_name)
		return kV8ObjToValueRetError;

	Isolate *isolate = obj->GetIsolate();
	if (NULL == isolate)
		return kV8ObjToValueRetError;

	Local<Context> context = isolate->GetCurrentContext();

	/* 属性值是否存在 */
	Local<String> prop_real_name = String::NewFromUtf8(isolate, key_name).ToLocalChecked();
	if (!obj->HasRealNamedProperty(context, prop_real_name).FromJust())
		return kV8ObjToValueRetPropNotExist;

	/* 获取v8本地值 */
	Local<Value> local_value;
	if (!CSdkUtil::GetV8ObjLocalValue(obj, key_name, local_value))
		return kV8ObjToValueRetError;

	/* v8本地值转换 */
	if (!CSdkUtil::V8LocalValueToValue(isolate, local_value, value))
		return kV8ObjToValueRetError;

	return kV8ObjToValueRetSuccess;
}

template <class T>
EN_V8_OBJ_TO_VALUE_RET NimSdk::CSdkUtil::GetV8ObjPropToValue(IN const Local<Object>& obj, IN uint32_t index, OUT T& value)
{
	Isolate *isolate = obj->GetIsolate();
	if (NULL == isolate)
		return kV8ObjToValueRetError;

	Local<Context> context = isolate->GetCurrentContext();

	/* 索引值是否存在 */
	if (!obj->HasRealIndexedProperty(context, index).FromJust())
		return kV8ObjToValueRetPropNotExist;

	/* 获取v8本地值 */
	Local<Value> local_value;
	if (!CSdkUtil::GetV8ObjLocalValue(obj, index, local_value))
		return kV8ObjToValueRetError;

	/* v8本地值转换 */
	if (!CSdkUtil::V8LocalValueToValue(isolate, local_value, value))
		return kV8ObjToValueRetError;

	return kV8ObjToValueRetSuccess;
}

template <class T>
bool CSdkUtil::SetV8ObjPropToLocalValue(IN const T& value, IN const char* key_name, IN OUT Local<Object>& obj)
{
	if (NULL == key_name)
		return false;

	Isolate *isolate = obj->GetIsolate();
	if (NULL == isolate)
		return false;

	/* 转换v8本地值 */
	Local<Value> v8_local_value;
	if (!ValueToV8LocalValue(isolate, value, v8_local_value))
		return false;

	/* 设置v8 object对象键值 */
	if (!SetV8ObjLocalValue(key_name, v8_local_value, obj))
		return false;

	return true;
}

NAMESPACE_NIMSDK_END

#define THROW_EXCEPTION_ERROR(isolate, error_type) \
{ \
	NimSdk::CSdkUtil::ThrowExceptionArgsError(__FILE__, __func__, __LINE__, isolate, error_type); \
}

#endif //SDK_UTIL_H
