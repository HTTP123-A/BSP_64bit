// Cache one compiler input at a time. DoFile still resolves every include.
#ifdef _WIN32
#pragma comment(lib, "bcrypt.lib")   // tableHash; here, so that every tool with this compiler links (tools/checks/mission_run)
#endif
static bool tableChunk(const char* name) {
    if (*name == '@' || *name == '=') ++name;
    for (const char* p = name; *p; ++p)
        if (*p == '/' || *p == '\\') name = p + 1;
    return !_stricmp(name, "vehicleclasses.lua") || !_stricmp(name, "effects.lua") ||
           !_stricmp(name, "deviceclasses.lua") || !_stricmp(name, "bulletclasses.lua");
}

struct TableKey {
    unsigned version, length, precision, modeType;
    double mode;
    unsigned char source[32], chunk[32];
};

static bool tableHash(const void* bytes, unsigned length, unsigned char* digest) {
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    bool ok = BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) >= 0 &&
              BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0) >= 0 &&
              BCryptHashData(hash, (PUCHAR)bytes, length, 0) >= 0 &&
              BCryptFinishHash(hash, digest, 32, 0) >= 0;
    if (hash) BCryptDestroyHash(hash);
    if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    return ok;
}

static bool tableKey(lua_State* L, TableKey& key, const char* data, unsigned length, const char* name) {
    key.version = 1;
    key.length = length;
    key.precision = vm64_pc;
    // Look up GameMode without invoking a mod's global metatable.
    if (!ttistable(gt(L))) return false;
    Table* globals = hvalue(gt(L));
    for (int i = 0; i < sizenode(globals); ++i) {
        Node* node = gnode(globals, i);
        if (ttisstring(gkey(node)) && tsvalue(gkey(node))->len == 8 &&
            !memcmp(svalue(gkey(node)), "GameMode", 8)) {
            if (ttisnumber(gval(node))) {
                key.modeType = LUA_TNUMBER;
                key.mode = nvalue(gval(node));
            } else if (!ttisnil(gval(node))) return false;
            break;
        }
    }
    return tableHash(data, length, key.source) && tableHash(name, (unsigned)strlen(name), key.chunk);
}

static const unsigned maxTableBytes = 32 * 1024 * 1024;
struct TableBytes {
    char* data;
    unsigned used, capacity;
};

static int appendTable(lua_State*, const void* data, size_t n, void* context) {
    TableBytes& b = *(TableBytes*)context;
    if (n > maxTableBytes - b.used) return 1;
    if (b.used + n > b.capacity) {
        unsigned cap = 4096;
        while (cap < b.used + n) cap *= 2;
        char* next = (char*)realloc(b.data, cap);
        if (!next) return 1;
        b.data = next;
        b.capacity = cap;
    }
    if (n) memcpy(b.data + b.used, data, n);
    b.used += n;
    return 0;
}

static bool readTableChunk(lua_State* L, const wchar_t* path, const TableKey& key, const char* name) {
    FILE* file = _wfopen(path, L"rb");
    if (!file) return false;
    unsigned char stored[32], actual[32];
    const int64_t length = fseek(file, 0, SEEK_END) ? -1 : (int64_t)ftell(file);
    char* data = length > (int64_t)(32 + sizeof key) && length <= maxTableBytes + 32 ?
                 (char*)malloc(length) : nullptr;
    bool ok = data && !fseek(file, 0, SEEK_SET) && fread(stored, 1, 32, file) == 32 &&
              fread(data, 1, length - 32, file) == length - 32 && !memcmp(data, &key, sizeof key) &&
              tableHash(data, length - 32, actual) && !memcmp(actual, stored, 32) &&
              data[sizeof key] == LUA_SIGNATURE[0];
    if (fclose(file)) ok = false;
    if (ok && loadSource(L, data + sizeof key, length - 32 - sizeof key, name)) {
        lua_pop(L, 1);
        ok = false;
    }
    free(data);
    return ok;
}

static void saveTableChunk(lua_State* L, const wchar_t* dir, const wchar_t* path, const TableKey& key) {
    TableBytes b = {};
    unsigned char digest[32];
    wchar_t tmp[MAX_PATH];
    if (!appendTable(L, &key, sizeof key, &b) && !lua_dump(L, appendTable, &b) &&
        tableHash(b.data, b.used, digest) && GetTempFileNameW(dir, L"lua", 0, tmp)) {
        FILE* file = _wfopen(tmp, L"wb");
        if (file) {
            bool ok = fwrite(digest, 1, 32, file) == 32 && fwrite(b.data, 1, b.used, file) == b.used;
            if (!fclose(file) && ok && MoveFileExW(tmp, path, MOVEFILE_REPLACE_EXISTING)) tmp[0] = 0;
        }
        if (*tmp) DeleteFileW(tmp);
    }
    free(b.data);
}

static int loadTableChunk(lua_State* L, const char* data, unsigned length, const char* name) {
    TableKey key = {};
    wchar_t dir[MAX_PATH], path[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", dir, MAX_PATH);
    if (!n || n > MAX_PATH - 64 || !tableKey(L, key, data, length, name))
        return loadSource(L, data, length, name);
    wcscat_s(dir, L"\\BSP-TableCache");
    swprintf_s(path, L"%ls\\%02x%02x%02x%02x-%d.luac", dir, key.chunk[0], key.chunk[1],
               key.chunk[2], key.chunk[3], key.mode == 1);
    if (readTableChunk(L, path, key, name)) return 0;
    int status = loadSource(L, data, length, name);
    if (!status && (CreateDirectoryW(dir, nullptr) || GetLastError() == ERROR_ALREADY_EXISTS))
        saveTableChunk(L, dir, path, key);
    return status;
}
