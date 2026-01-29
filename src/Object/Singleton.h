#ifndef __LORD_SINGLETON_H__
#define __LORD_SINGLETON_H__

#include <cassert>

//namespace LORD {

template<class T>
class Singleton
{
public:
    Singleton()
    {
        assert(ms_pSingleton == nullptr);
        ms_pSingleton = static_cast<T*>(this);
    }

    ~Singleton()
    {
        assert(ms_pSingleton != nullptr);
        ms_pSingleton = nullptr;
    }

    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

    static T* Instance()
    {
        return ms_pSingleton;
    }

protected:
    static T* ms_pSingleton;
};

template<class T>
T* Singleton<T>::ms_pSingleton = nullptr;

//} // namespace LORD

#endif