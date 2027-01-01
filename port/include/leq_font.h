#pragma once
// The global package holds the font sheets of all languages, uncompressed: 297 MB of them are Chinese, Japanese and Korean. Only the sheets of the text language are
// uploaded; the others become one transparent pixel (CreateDeviceResource), and CUI2::LoadFonts leaves out their fonts. A new text language needs a restart.
#include <stdio.h>
#include <unordered_map>
#include "leq_sym.h"

namespace NLeq {
inline unsigned long long FontSheetLanguage(unsigned long long texture) {  // language id (ctranslatetext.cpp) a texture is made for; 0: any or no font
    static const std::unordered_map<unsigned long long, unsigned> sheets = [] {
        const struct {
            const char *family;
            unsigned language;
        } families[] = {{"meiryo", 0x12}, {"meiryo_regular", 0x12}, {"malgun", 0x13}, {"malgun_regular", 0x13}, {"yahei", 0x14}, {"yahei_regular", 0x14}};
        std::unordered_map<unsigned long long, unsigned> map;
        char name[64];
        for (const auto &f : families)
            for (const int size : {24, 30, 36, 48, 60, 72, 96, 120, 160, 200}) {
                snprintf(name, sizeof(name), "ui_font_%s_%d_clr", f.family, size);
                map[::leq::Sym64(name)] = f.language;
            }
        return map;
    }();
    const auto it = sheets.find(texture);
    return it == sheets.end() ? 0 : it->second;
}
}  // namespace NLeq
