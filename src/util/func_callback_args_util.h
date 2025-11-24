#ifndef FUNC_CALLBACK_ARGS_UTIL_H
#define FUNC_CALLBACK_ARGS_UTIL_H

#include <initializer_list>

NAMESPACE_NIMSDK_BEGIN

// 入参类型
enum EN_ARG_TYPE
{
	kArgsTypeUnknown,					// unknown
	kArgsTypeString,					// string
	kArgsTypeNumber,					// number
	kArgsTypeBool,						// bool
	kArgsTypeFunction,					// function
	kArgsTypeObject,					// object
	kArgsTypeArray,						// array
};

class CFuncCallbackArgsUtil
{
private:
	CFuncCallbackArgsUtil(void);
	DISALLOW_COPY_AND_ASSIGN(CFuncCallbackArgsUtil);

public:
	/*
	v8入参检查
	*/
	static bool ArgsCheck(IN const FunctionCallbackInfo<Value>& args, IN std::initializer_list<EN_ARG_TYPE> list_arg_type);

};

NAMESPACE_NIMSDK_END

#endif //FUNC_CALLBACK_ARGS_UTIL_H
