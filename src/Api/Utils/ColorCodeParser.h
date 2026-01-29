#pragma once
#include "TypeDef.h"
#include <unordered_map>

class ColorCodeParser {
private:
    // Unicode symbols for color control
    static constexpr wchar_t COLOR_START = 0x25A2;  // ◢ - Color start
    static constexpr wchar_t COLOR_END = 0x25A5;    // ◥ - Color end
    
    // Minecraft color code to RGB mapping (no alpha)
    static std::unordered_map<char, ui32> colorMap;
    
    static void initColorMap();
    static String encodeUnicode(wchar_t wc);
    static String encodeRGB(ui32 rgb);
    
public:
    // Parse Minecraft color codes (§) to Unicode color format
    static String parseMinecraftColors(const String& input);
    
    // Helper to create colored text
    static String colorize(const String& text, char colorCode);
    
    // Reset color
    static String resetColor();
};