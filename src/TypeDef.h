#ifndef __TYPEDEF_H__
#define __TYPEDEF_H__

#include <cstdint>
#include <string>
#include <sstream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <functional>

typedef std::int8_t      i8;     
typedef std::int16_t     i16;    
typedef std::int32_t     i32;    
typedef std::int64_t     i64;    
typedef std::uint8_t     ui8;
typedef std::uint16_t    ui16;
typedef std::uint32_t    ui32;
typedef std::uint64_t    ui64;

typedef unsigned int     uint;
typedef unsigned long    ulong;
typedef float            real32;
typedef double           real64;
typedef ui8              bool8;

typedef bool             Bool;
typedef unsigned char    Byte;
typedef unsigned short   Word;

typedef float            Real;   // use double if you want high precision
//typedef double           Real;   // use float if you don't want high precision

typedef ::std::fstream       FStream;
typedef ::std::ifstream      IFStream;
typedef ::std::ofstream      OFStream;

typedef ui8   utf8;
typedef ui32  utf32;

typedef std::string              String;
typedef std::wstring             WString;
typedef std::stringstream        StringStream;
typedef std::basic_string<utf32, std::char_traits<utf32>> UTF32String;
typedef String UTF8String;

typedef std::vector<String>   StringArray;
typedef std::vector<WString>  WStringArray;

#define HashMap   ::std::unordered_map
#define HashSet   ::std::unordered_set
#define HashCode  ::std::hash

#endif // __TYPEDEF_H__
