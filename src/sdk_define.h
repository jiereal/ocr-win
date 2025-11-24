#ifndef DEFINE_SDK_DEFINE_H
#define DEFINE_SDK_DEFINE_H

#ifndef IN
#define IN
#endif

#ifndef OUT
#define OUT
#endif

#define NAMESPACE_NIMSDK_BEGIN	namespace NimSdk {
#define NAMESPACE_NIMSDK_END	} // namespace NimSdk

#define DISALLOW_COPY_AND_ASSIGN(TypeName) \
	TypeName(const TypeName&); \
	void operator=(const TypeName&)

#endif //DEFINE_SDK_DEFINE_H
