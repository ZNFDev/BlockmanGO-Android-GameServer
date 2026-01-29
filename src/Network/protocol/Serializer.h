#include <vector>
#include <string>
#include <cstring>
#include <memory>
#include <map>
#include <list>
#include <array>
#include <set>
#include <type_traits>
#include <stdexcept>
#include <iostream>
#include "TypeDef.h"

struct Vector3 { float x, y, z; };
struct Vector3i { int x, y, z; };
namespace LORD {
    // 3. Memory Macros
    #define LordNew(T) new T

    // 4. Smart Pointer Traits (Mocking BLOCKMAN namespace traits)
    namespace BLOCKMAN {
        template <typename T> struct is_smart_pointer : std::false_type {};
        template <typename T> struct is_smart_pointer<std::shared_ptr<T>> : std::true_type {};
        template <typename T> struct is_smart_pointer<std::unique_ptr<T>> : std::true_type {};

        template <typename T> struct remove_smart_pointer { using type = T; };
        template <typename T> struct remove_smart_pointer<std::shared_ptr<T>> { using type = T; };
        template <typename T> struct remove_smart_pointer<std::unique_ptr<T>> { using type = T; };
        template <typename T> using remove_smart_pointer_t = typename remove_smart_pointer<T>::type;
    }
}

using namespace LORD;

// =============================================================
// SECTION 2: The Serializer
// (Your original logic, cleaned up to use the mocks above)
// =============================================================

template<typename T>
struct is_encodableClass
{
private:
    template<typename U>
    static uint8_t test(decltype(&U::netWrite, &U::netRead)) { return 0; }
    template<typename U>
    static uint16_t test(...) { return 0; }
public:
    static constexpr bool value = sizeof(test<T>(0)) == sizeof(uint8_t);
};

template<typename T>
struct is_arrary_container { static constexpr bool value = false; };

template<typename T, typename A>
struct is_arrary_container< std::vector<T, A> > { static constexpr bool value = true; };

template<typename T, typename A>
struct is_arrary_container< std::list<T, A> > { static constexpr bool value = true; };

template<typename T>
struct is_map_container { static constexpr bool value = false; };

template<typename T1, typename T2, typename T3, typename T4>
struct is_map_container< std::map<T1, T2, T3, T4> > { static constexpr bool value = true; };

template<typename T>
struct is_std_array { static constexpr bool value = false; };

template<typename T, size_t size>
struct is_std_array<std::array<T, size>> { static constexpr bool value = true; };

class Serializer
{
public:
    Serializer() {};
    ~Serializer() {};

    template<typename T>
    static void write(const T& t, NetDataStream* dataStream)
    {
        innerWrite<T>(t, dataStream);
    }

    template<typename T>
    static void read(T& t, NetDataStream* dataStream)
    {
        innerRead(t, dataStream);
    }

    template<typename ... Args>
    static void writeMultiple(NetDataStream* dataStream, Args&& ... args)
    {
        using swallow_t = int[];
        (void)swallow_t {
            0, (write(std::forward<Args>(args), dataStream), 0) ...
        };
    }

    template<typename ... Args>
    static void readMultiple(NetDataStream* dataStream, Args&& ... args)
    {
        using swallow_t = int[];
        (void)swallow_t {
            0, (read(std::forward<Args>(args), dataStream), 0) ...
        };
    }

    // --- Enable_if dispatchers ---

    template<typename T>
    static typename std::enable_if<is_encodableClass<T>::value, void>::type innerWrite(const T& t, NetDataStream* dataStream)
    {
        t.netWrite(dataStream);
    }

    template<typename T>
    static typename std::enable_if<is_encodableClass<T>::value, void>::type innerRead(T& t, NetDataStream* dataStream)
    {
        t.netRead(dataStream);
    }

    template<typename T>
    static typename std::enable_if<std::is_integral<T>::value, void>::type innerWrite(const T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<std::is_integral<T>::value, void>::type innerRead(T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<std::is_enum<T>::value, void>::type innerWrite(const T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<std::is_enum<T>::value, void>::type innerRead(T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<is_arrary_container<T>::value, void>::type innerWrite(const T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<is_arrary_container<T>::value, void>::type innerRead(T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<is_std_array<T>::value, void>::type innerWrite(const T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<is_std_array<T>::value, void>::type innerRead(T& t, NetDataStream* NetDataStream);

    template<typename T, std::size_t size>
    static void writeFromArray(const std::array<T, size>& t, NetDataStream* NetDataStream);

    template<typename T, std::size_t size>
    static void readToArray(std::array<T, size>& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<is_map_container<T>::value, void>::type innerWrite(const T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<is_map_container<T>::value, void>::type innerRead(T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<std::is_pointer<T>::value, void>::type innerWrite(const T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<std::is_pointer<T>::value, void>::type innerRead(T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<BLOCKMAN::is_smart_pointer<T>::value, void>::type innerWrite(const T& t, NetDataStream* NetDataStream);

    template<typename T>
    static typename std::enable_if<BLOCKMAN::is_smart_pointer<T>::value, void>::type innerRead(T& t, NetDataStream* NetDataStream);
};

// --- Implementations ---

template<typename T>
inline typename std::enable_if<std::is_enum<T>::value, void>::type Serializer::innerWrite(const T& t, NetDataStream* NetDataStream)
{
    int wt = static_cast<int>(t);
    innerWrite(wt, NetDataStream);
}

template<typename T>
inline typename std::enable_if<std::is_enum<T>::value, void>::type Serializer::innerRead(T& t, NetDataStream* NetDataStream)
{
    int rt;
    innerRead(rt, NetDataStream);
    t = static_cast<T>(rt);
}

// Complex Integral encoding (ZigZag + VarInt)
template<typename T>
inline typename std::enable_if<std::is_integral<T>::value, void>::type Serializer::innerWrite(const T& t, NetDataStream* NetDataStream)
{
    T temp = t;
    // ZigZag encoding shift
    temp = (temp << 1) ^ (temp >> (sizeof(T) * 8 - 1));

    if ((((temp >> (sizeof(T) * 8 - 1)) & 0x1) == 1))
    {
        NetDataStream->Write((ui8)(temp | 0x80));
        temp = temp >> 7;
        T high = 0x7f;
        high = high << (sizeof(T) * 8 - 7);
        high = ~high;
        temp = temp & high;
    }

    ui8 wt = 0;
    while ((temp >> 7) != 0)
    {
        wt = (ui8)(temp | 0x80);
        NetDataStream->Write(wt);
        temp = temp >> 7;
    }

    NetDataStream->Write((ui8)(temp & 0x7f));
}

template<typename T>
inline typename std::enable_if<std::is_integral<T>::value, void>::type Serializer::innerRead(T& t, NetDataStream* NetDataStream)
{
    T temp = 0;
    T ret = 0;
    ui32 bitMask = 0;
    do
    {
        if (NetDataStream->GetNumberOfUnreadBits() == 0)
        {
            throw std::logic_error("7 bit decode error");
        }

        ui8 readByte;
        NetDataStream->Read(readByte);
        temp = readByte;
        ret |= ((temp & 0x7f) << bitMask);
        bitMask += 7;
    } while ((temp & 0x80) != 0);

    T retMask = ret & 0x1;
    ret = ret >> 1;

    T high = 1;
    high = high << (sizeof(T) * 8 - 1);
    high = ~high;
    ret &= high;

    if (retMask == 1)
    {
        if (std::is_unsigned<T>::value)
        {
            ret |= (retMask << (sizeof(T) * 8 - 1));
        }
        else
        {
            ret ^= -1;
        }
    }

    t = ret;
}

template<>
inline void Serializer::write(const std::string& t, NetDataStream* NetDataStream)
{
    ui32 len = (ui32)t.size();
    Serializer::write(len, NetDataStream);
    NetDataStream->Write(t.c_str(), t.size());
}

template<>
inline void Serializer::read(std::string& t, NetDataStream* NetDataStream)
{
    ui32 stringLen;
    Serializer::read(stringLen, NetDataStream);
    // Simple safety buffer reading
    std::vector<char> buffer(stringLen + 1, 0);
    NetDataStream->Read(buffer.data(), stringLen);
    t = std::string(buffer.data());
}

template<>
inline void Serializer::write(const bool& t, NetDataStream* NetDataStream)
{
    NetDataStream->Write(t);
}

template<>
inline void Serializer::read(bool& t, NetDataStream* NetDataStream)
{
    bool rt;
    NetDataStream->Read(rt);
    t = rt;
}

template<>
inline void Serializer::write(const Real& t, NetDataStream* NetDataStream)
{
    Real wt = t;
    NetDataStream->Write((char*)&wt, sizeof(Real));
}

template<>
inline void Serializer::read(Real& t, NetDataStream* NetDataStream)
{
    Real rt;
    NetDataStream->Read((char*)&rt, sizeof(rt));
    t = rt;
}

template<>
inline void Serializer::write(const Vector3i& t, NetDataStream* NetDataStream)
{
    Serializer::write(t.x, NetDataStream);
    Serializer::write(t.y, NetDataStream);
    Serializer::write(t.z, NetDataStream);
}

template<>
inline void Serializer::read(Vector3i& t, NetDataStream* NetDataStream)
{
    Serializer::read(t.x, NetDataStream);
    Serializer::read(t.y, NetDataStream);
    Serializer::read(t.z, NetDataStream);
}

template<>
inline void Serializer::write(const Vector3& t, NetDataStream* NetDataStream)
{
    Serializer::write(t.x, NetDataStream);
    Serializer::write(t.y, NetDataStream);
    Serializer::write(t.z, NetDataStream);
}

template<>
inline void Serializer::read(Vector3& t, NetDataStream* NetDataStream)
{
    Serializer::read(t.x, NetDataStream);
    Serializer::read(t.y, NetDataStream);
    Serializer::read(t.z, NetDataStream);
}

template<typename T>
inline typename std::enable_if<is_arrary_container<T>::value, void>::type Serializer::innerWrite(const T& t, NetDataStream* dataStream)
{
    Serializer::write((ui32)t.size(), dataStream);
    for (auto ele : t)
    {
        Serializer::write(ele, dataStream);
    }
}

template<typename T>
inline typename std::enable_if<is_arrary_container<T>::value, void>::type Serializer::innerRead(T& t, NetDataStream* dataStream)
{
    size_t size = 0;
    ui32 s32 = 0;
    Serializer::read(s32, dataStream); // read as ui32 first
    size = s32;

    t.clear();
    while (size != 0)
    {
        size--;
        typename T::value_type node = {};
        Serializer::read(node, dataStream);
        t.push_back(node);
    }
}

template<typename T>
inline typename std::enable_if<is_std_array<T>::value, void>::type Serializer::innerWrite(const T& t, NetDataStream* dataStream)
{
    Serializer::writeFromArray(t, dataStream);
}

template<typename T>
inline typename std::enable_if<is_std_array<T>::value, void>::type Serializer::innerRead(T& t, NetDataStream* dataStream)
{
    Serializer::readToArray(t, dataStream);
}

template<typename T, std::size_t size>
inline void Serializer::writeFromArray(const std::array<T, size>& t, NetDataStream* dataStream)
{
    for (const auto& element : t)
    {
        Serializer::write(element, dataStream);
    }
}

template<typename T, std::size_t size>
inline void Serializer::readToArray(std::array<T, size>& t, NetDataStream* dataStream)
{
    for (auto& element : t)
    {
        Serializer::read(element, dataStream);
    }
}

// Maps
template<typename T>
inline typename std::enable_if<is_map_container<T>::value, void>::type Serializer::innerWrite(const T& t, NetDataStream* NetDataStream)
{
    Serializer::write((ui32)t.size(), NetDataStream);
    for (auto const& [key, val] : t)
    {
        Serializer::write(key, NetDataStream);
        Serializer::write(val, NetDataStream);
    }
}

template<typename T>
inline typename std::enable_if<is_map_container<T>::value, void>::type Serializer::innerRead(T& t, NetDataStream* NetDataStream)
{
    ui32 size;
    Serializer::read(size, NetDataStream);
    t.clear();
    for (ui32 i = 0; i < size; ++i)
    {
        typename T::key_type k;
        typename T::mapped_type v;
        Serializer::read(k, NetDataStream);
        Serializer::read(v, NetDataStream);
        t[k] = v;
    }
}

// Pointers
template<typename T>
inline typename std::enable_if<std::is_pointer<T>::value, void>::type Serializer::innerWrite(const T& t, NetDataStream* dataStream)
{
    Serializer::write(*t, dataStream);
}

template<typename T>
inline typename std::enable_if<std::is_pointer<T>::value, void>::type Serializer::innerRead(T& t, NetDataStream* dataStream)
{
    t = LordNew(typename std::remove_pointer<T>::type);
    Serializer::read(*t, dataStream);
}

// Smart Pointers
template<typename T>
inline typename std::enable_if<BLOCKMAN::is_smart_pointer<T>::value, void>::type Serializer::innerWrite(const T& t, NetDataStream* dataStream)
{
    Serializer::write(*t, dataStream);
}

template<typename T>
inline typename std::enable_if<BLOCKMAN::is_smart_pointer<T>::value, void>::type Serializer::innerRead(T& t, NetDataStream* dataStream)
{
    // Reconstruct smart pointer
    using ElemType = typename BLOCKMAN::remove_smart_pointer_t<T>;
    t.reset(LordNew(ElemType));
    Serializer::read(*t, dataStream);
}
