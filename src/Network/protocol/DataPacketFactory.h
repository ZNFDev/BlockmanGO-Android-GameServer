#include <map>
#include <memory>
#include <cstdint>
#include <type_traits>
#include <iostream>
#include "Util/UFactory.h"

#ifndef __DATAPACEKTFACTORY_H__
#define __DATAPACEKTFACTORY_H__


class C2SDataPacketFactory : public UFactory<DataPacket, ui16>
{
public:
	static C2SDataPacketFactory *getInstance() {
		static C2SDataPacketFactory object;
		return &object;
	}

private:
	// Private constructors enforce the Singleton pattern
	C2SDataPacketFactory(void) {};
	virtual ~C2SDataPacketFactory(void) {};
};

class S2CDataPacketFactory : public UFactory<DataPacket, ui16>
{
public:
	static S2CDataPacketFactory *getInstance() {
		static S2CDataPacketFactory object;
		return &object;
	}

private:
	// Private constructors enforce the Singleton pattern
	S2CDataPacketFactory(void) {};
	virtual ~S2CDataPacketFactory(void) {};
};

struct DataPacketFactory
{
	static UFactory<DataPacket, ui16> * getInstance(bool isServer)
	{
		// isServer == true means we are acting as the Server, 
        // receiving C2S packets (Client to Server)
		if (isServer)
			return C2SDataPacketFactory::getInstance();
		else
		// isServer == false means we are acting as the Client, 
        // receiving S2C packets (Server to Client)
			return S2CDataPacketFactory::getInstance();
	}
};

// Utility to check if a class can be default-constructed (IsClassDefined)
template<typename T>
struct IsClassDefined
{	 
	// SFINAE check: if U() is valid (default constructor exists), 
    // the first 'test' is chosen, resulting in a char size.
	template<typename U, typename  =  decltype(U()) >
    static char test(int);

	// Fallback for types without a default constructor or undefined types, 
    // resulting in an int size.
	template<typename U>
	static int test(...);

	const static bool value = sizeof(test<T>(0)) == sizeof(char);
};


#endif // !__PACKETFACTORY_H__


