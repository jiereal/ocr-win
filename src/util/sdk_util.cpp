#include "pch.h"
#include "sdk_util.h"

NAMESPACE_NIMSDK_BEGIN

bool CSdkUtil::V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT std::list<std::string>& value)
{
	if (NULL == isolate)
		return false;

	Local<Context> context = isolate->GetCurrentContext();
	Local<Array> ary = Local<Array>::Cast(v8_local_value);

	uint32_t length = ary->Length();
	for (uint32_t index = 0; index < length; ++index)
	{
		std::string prop;
		if (kV8ObjToValueRetError == GetV8ObjPropToValue(ary, index, prop))
		{
			return false;
		}

		value.push_back(prop);
	}

	return true;
}

bool CSdkUtil::V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT std::string& value)
{
	if (NULL == isolate)
		return false;

	Local<Context> context = isolate->GetCurrentContext();
	Local<String> v8_str = v8_local_value->ToString(context).ToLocalChecked();
	String::Utf8Value v8_utf8_str(isolate, v8_str);
	value = (char*)*v8_utf8_str;

	return true;
}

bool CSdkUtil::V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT int32_t& value)
{
	if (NULL == isolate)
		return false;

	Local<Context> context = isolate->GetCurrentContext();
	Local<Int32> v8_int32 = v8_local_value->ToInt32(context).ToLocalChecked();
	value = v8_int32->Value();

	return true;
}

bool CSdkUtil::V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT int64_t& value)
{
	if (NULL == isolate)
		return false;

	Local<Context> context = isolate->GetCurrentContext();
	Local<Integer> v8_int = v8_local_value->ToInteger(context).ToLocalChecked();
	value = v8_int->Value();

	return true;
}

bool CSdkUtil::V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT uint32_t& value)
{
	if (NULL == isolate)
		return false;

	Local<Context> context = isolate->GetCurrentContext();
	Local<Uint32> v8_int32 = v8_local_value->ToUint32(context).ToLocalChecked();
	value = v8_int32->Value();

	return true;
}

bool CSdkUtil::V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT double& value)
{
	if (NULL == isolate)
		return false;

	Local<Context> context = isolate->GetCurrentContext();
	Local<Number> v8_number = v8_local_value->ToNumber(context).ToLocalChecked();
	value = v8_number->Value();

	return true;
}

bool CSdkUtil::V8LocalValueToValue(IN Isolate* isolate, IN const Local<Value>& v8_local_value, OUT bool& value)
{
	if (NULL == isolate)
		return false;

	Local<Boolean> v8_boolean = v8_local_value->ToBoolean(isolate);
	value = v8_boolean->Value();

	return true;
}

bool CSdkUtil::ValueToV8LocalValue(IN Isolate* isolate, IN const std::string& value, OUT Local<Value>& v8_local_value)
{
	if (NULL == isolate)
		return false;

	v8_local_value = String::NewFromUtf8(isolate, value.c_str()).ToLocalChecked();

	return true;
}

bool CSdkUtil::ValueToV8LocalValue(IN Isolate* isolate, IN const int32_t& value, OUT Local<Value>& v8_local_value)
{
	if (NULL == isolate)
		return false;

	v8_local_value = Number::New(isolate, value);

	return true;
}

bool CSdkUtil::ValueToV8LocalValue(IN Isolate* isolate, IN const uint32_t& value, OUT Local<Value>& v8_local_value)
{
	if (NULL == isolate)
		return false;

	v8_local_value = Number::New(isolate, value);

	return true;
}

bool CSdkUtil::ValueToV8LocalValue(IN Isolate* isolate, IN const double& value, OUT Local<Value>& v8_local_value)
{
	if (NULL == isolate)
		return false;

	v8_local_value = Number::New(isolate, value);

	return true;
}

bool CSdkUtil::ValueToV8LocalValue(IN Isolate* isolate, IN const bool& value, OUT Local<Value>& v8_local_value)
{
	if (NULL == isolate)
		return false;

	v8_local_value = Boolean::New(isolate, value);

	return true;
}

bool CSdkUtil::ValueToV8LocalValue(IN Isolate* isolate, IN const int64_t& value, OUT Local<Value>& v8_local_value)
{
	if (NULL == isolate)
		return false;

	v8_local_value = Number::New(isolate, value);

	return true;
}

bool CSdkUtil::GetV8ObjLocalValue(IN const Local<Object>& obj, IN const char* key_name, OUT Local<Value>& value)
{
	if (NULL == key_name)
		return false;

	Isolate *isolate = obj->GetIsolate();
	Local<Context> context = isolate->GetCurrentContext();
	value = obj->Get(context, String::NewFromUtf8(isolate, key_name, NewStringType::kNormal).ToLocalChecked()).ToLocalChecked();

	return true;
}

bool CSdkUtil::GetV8ObjLocalValue(IN const Local<Object>& obj, IN uint32_t index, OUT Local<Value>& value)
{
	Isolate *isolate = obj->GetIsolate();
	Local<Context> context = isolate->GetCurrentContext();
	value = obj->Get(context, index).ToLocalChecked();

	return true;
}

bool CSdkUtil::SetV8ObjLocalValue(IN const char* key_name, IN const Local<Value>& value, IN OUT Local<Object>& obj)
{
	if (NULL == key_name)
		return false;

	Isolate *isolate = obj->GetIsolate();
	Local<Context> context = isolate->GetCurrentContext();
	bool ret = obj->Set(context, String::NewFromUtf8(isolate, key_name, NewStringType::kNormal).ToLocalChecked(), value).ToChecked();

	return ret;
}

bool NimSdk::CSdkUtil::SetV8ObjLocalValue(IN uint32_t index, IN const Local<Value>& value, IN OUT Local<Object>& obj)
{
	Isolate *isolate = obj->GetIsolate();
	Local<Context> context = isolate->GetCurrentContext();
	bool ret = obj->Set(context, index, value).ToChecked();

	return ret;
}

bool CSdkUtil::ThrowExceptionArgsError(IN const TCHAR * file, IN const TCHAR * function, IN unsigned int line, IN Isolate* isolate, IN EN_EXCEPTION_ERROR eType)
{
	if (NULL == isolate)
		return false;

	std::wstring exception_text;
	switch (eType)
	{
	case kExceptionCreateInstanceError:
		exception_text = L"Create Instance Error!";
		break;

	case kExceptionArgsCountError:
		exception_text = L"Args Count Error!";
		break;

	case kExceptionArgsTypeError:
		exception_text = L"Args Type Error!";
		break;

	case kExceptionArgsParseError:
		exception_text = L"Args Parse Error!";
		break;

	default:
		exception_text = L"Unknown Error!";
		break;
	}

	ThrowExceptionArgsError(file, function, line, isolate, exception_text);

	return true;
}

NAMESPACE_NIMSDK_END
