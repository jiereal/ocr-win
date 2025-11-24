#include "pch.h"
#include "func_callback_args_util.h"
#include "sdk_util.h"

NAMESPACE_NIMSDK_BEGIN

bool CFuncCallbackArgsUtil::ArgsCheck(IN const FunctionCallbackInfo<Value>& args, IN std::initializer_list<EN_ARG_TYPE> list_arg_type)
{
    Isolate *isolate = args.GetIsolate();
    
    /* 入参数量检查 */
    if (args.Length() != list_arg_type.size())
    {
        THROW_EXCEPTION_ERROR(isolate, kExceptionArgsCountError);
        return false;
    }
    
    /* 入参类型检查 */
    bool success = true;
    int index = 0;
    for (const auto& it : list_arg_type)
    {
        switch (it)
        {
            case kArgsTypeUnknown:
                
                break;
                
            case kArgsTypeString:
                success = args[index]->IsString();
                break;
                
            case kArgsTypeNumber:
                success = args[index]->IsNumber();
                break;
                
            case kArgsTypeBool:
                success = args[index]->IsBoolean();
                break;
                
            case kArgsTypeFunction:
                success = args[index]->IsFunction();
                break;
                
            case kArgsTypeObject:
                success = args[index]->IsObject();
                break;
                
            case kArgsTypeArray:
                success = args[index]->IsArray();
                break;
                
            default:
                break;
        }
        
        if (!success)
        {
            THROW_EXCEPTION_ERROR(isolate, kExceptionArgsTypeError);
            return false;
        }
        
        ++index;
    }
    
    return true;
}

NAMESPACE_NIMSDK_END
