#include <windows.h>
#include "save_profile.h"
#include <cstring>

extern "C" __declspec(dllexport) int rebuild(unsigned kind, const char* data, size_t size, char* dst) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    try {
        std::string_view text(data, size);
        std::string result, about, error;
        if (kind == 3) {
            save::OptionsTxt o;
            if (!save::ParseOptionsTxt(text, o, error)) return 1;
            result = save::WriteOptionsTxt(o);
        } else if (kind == 4) {
            save::FlatJson j;
            if (!save::ParseFlatJson(text, j, error)) return 1;
            result = save::WriteFlatJson(j);
        } else {
            std::string plain;
            std::vector<uint8_t> packed;
            if (!save::DecodeArchive(data, size, plain, error) ||
                !save::RebuildTyped(save::FileKind(kind), plain, result, about, error) ||
                !save::EncodeArchive(result, packed, error)) return 1;
            if (packed.size() != size) return 2;
            std::memcpy(dst, packed.data(), size);
            return 0;
        }
        if (result.size() != size) return 2;
        std::memcpy(dst, result.data(), size);
        return 0;
    } catch (...) { return 3; }
}

