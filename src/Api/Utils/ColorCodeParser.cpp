/***********************
* Author: Claude 4.5 Sonnet
***********************/

#include "ColorCodeParser.h"
#include <sstream>
#include <iomanip>

std::unordered_map<char, ui32> ColorCodeParser::colorMap;

void ColorCodeParser::initColorMap() {
    if (!colorMap.empty()) {
        return;
    }
    
    // Minecraft color codes to RGB (Red, Green, Blue) - NO ALPHA
    colorMap['0'] = 0x000000;  // Black
    colorMap['1'] = 0x0000AA;  // Dark Blue
    colorMap['2'] = 0x00AA00;  // Dark Green
    colorMap['3'] = 0x00AAAA;  // Dark Aqua
    colorMap['4'] = 0xAA0000;  // Dark Red
    colorMap['5'] = 0xAA00AA;  // Dark Purple
    colorMap['6'] = 0xFFAA00;  // Gold
    colorMap['7'] = 0xAAAAAA;  // Gray
    colorMap['8'] = 0x555555;  // Dark Gray
    colorMap['9'] = 0x5555FF;  // Blue
    colorMap['a'] = 0x55FF55;  // Green
    colorMap['b'] = 0x55FFFF;  // Aqua
    colorMap['c'] = 0xFF5555;  // Red
    colorMap['d'] = 0xFF55FF;  // Light Purple
    colorMap['e'] = 0xFFFF55;  // Yellow
    colorMap['f'] = 0xFFFFFF;  // White
    
    // Format codes (treated as white for now)
    colorMap['k'] = 0xFFFFFF;  // Obfuscated
    colorMap['l'] = 0xFFFFFF;  // Bold
    colorMap['m'] = 0xFFFFFF;  // Strikethrough
    colorMap['n'] = 0xFFFFFF;  // Underline
    colorMap['o'] = 0xFFFFFF;  // Italic
    colorMap['r'] = 0xFFFFFF;  // Reset
}

String ColorCodeParser::encodeUnicode(wchar_t wc) {
    // Encode Unicode character as UTF-8
    String result;
    
    if (wc < 0x80) {
        // Single byte (ASCII)
        result += static_cast<char>(wc);
    } else if (wc < 0x800) {
        // Two bytes
        result += static_cast<char>(0xC0 | (wc >> 6));
        result += static_cast<char>(0x80 | (wc & 0x3F));
    } else if (wc < 0x10000) {
        // Three bytes
        result += static_cast<char>(0xE0 | (wc >> 12));
        result += static_cast<char>(0x80 | ((wc >> 6) & 0x3F));
        result += static_cast<char>(0x80 | (wc & 0x3F));
    } else {
        // Four bytes
        result += static_cast<char>(0xF0 | (wc >> 18));
        result += static_cast<char>(0x80 | ((wc >> 12) & 0x3F));
        result += static_cast<char>(0x80 | ((wc >> 6) & 0x3F));
        result += static_cast<char>(0x80 | (wc & 0x3F));
    }
    
    return result;
}

String ColorCodeParser::encodeRGB(ui32 rgb) {
    // Encode RGB as 6-character hex string (RRGGBB)
    std::ostringstream oss;
    oss << std::uppercase << std::hex << std::setfill('0') << std::setw(6) << rgb;
    return oss.str();
}

String ColorCodeParser::parseMinecraftColors(const String& input) {
    initColorMap();
    
    String result;
    bool inColorCode = false;
    
    for (size_t i = 0; i < input.length(); i++) {
        // Check for section sign character (U+00A7)
        bool isColorMarker = false;
        
        // Handle UTF-8 encoded section sign (0xC2 0xA7)
        if (i + 1 < input.length() && 
            static_cast<unsigned char>(input[i]) == 0xC2 && 
            static_cast<unsigned char>(input[i + 1]) == 0xA7) {
            isColorMarker = true;
            i++; // Skip the second byte of UTF-8 sequence
        }
        // Handle if someone uses literal section sign
        else if (input[i] == '\xA7') {
            isColorMarker = true;
        }
        
        if (isColorMarker && i + 1 < input.length()) {
            // Found color code marker
            char code = std::tolower(input[i + 1]);
            
            auto it = colorMap.find(code);
            if (it != colorMap.end()) {
                if (code == 'r') {
                    // Reset code
                    result += encodeUnicode(COLOR_END);
                    inColorCode = false;
                } else {
                    // Color code
                    if (inColorCode) {
                        // End previous color
                        result += encodeUnicode(COLOR_END);
                    }
                    
                    // Start new color
                    // Format: ◢RRGGBB (Unicode symbol + 6 hex chars)
                    result += "^";//encodeUnicode(COLOR_START);
                    result += encodeRGB(it->second);  // "RRGGBB" as string
                    inColorCode = true;
                }
                
                i++; // Skip the color code character
                continue;
            }
        }
        
        result += input[i];
    }
    
    // Close color if still open
    if (inColorCode) {
        result += encodeUnicode(COLOR_END);
    }
    
    return result;
}

String ColorCodeParser::colorize(const String& text, char colorCode) {
    initColorMap();
    
    char lowerCode = std::tolower(colorCode);
    auto it = colorMap.find(lowerCode);
    
    if (it == colorMap.end()) {
        return text; // Invalid color code, return original
    }
    
    String result;
    result += "^";//encodeUnicode(COLOR_START);
    result += encodeRGB(it->second);  // "RRGGBB" as string
    result += text;
    result += encodeUnicode(COLOR_END);
    
    return result;
}

String ColorCodeParser::resetColor() {
    return encodeUnicode(COLOR_END);
}