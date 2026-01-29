#include "ChatUtils.h"
#include "ChatComponent.h"

ChatComponentString * ChatUtils::getChatString(int sendId, String msg)
{
	return new ChatComponentString(sendId, msg);
}

template<typename ... T>
ChatComponentTranslation * ChatUtils::getChatTranslation(String key, T ... args)
{
	ChatComponentTranslation* info = new ChatComponentTranslation;
	info->key = key;
	info->formatArgs = { args ... };
	return info;
}
