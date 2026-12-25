// storage.h - the storage of the game: it reads and writes the files of a player step by step and calls a function when it is ready.
// Folder of a player: Documents\Battlestations-Pacific\save\NAME with the files quick, player, game and the empty file valid: its time tells which player was the last one.
#pragma once
#include "mission_game.h"
#include <string>

namespace mission {
struct Storage {
    enum FileKind : s32 { kSettings = 0, kProfile = 1, kCheckpoint = 2 };
    enum Request : s32 { kNoRequest, kCheck, kRead, kWriteAll, kWriteOne, kErase };                                              // kWriteAll: settings and profile
    enum Step : s32 { kReady = 0, kFailed = 1, kWaitsForText = 2, kWaitsForAnswer = 3 };
    enum { kBlockSize = 65536, kYes = 1 };
    struct Block { Ref<u8> data; u32 size; };

    u32 table;
    s32 request, result;
    u8 hasPrompt, promptHasYes, promptHasNo, promptHasOk;                 // ? the buttons
    u8 isPromptShown, unknown11[3];
    String prompt;
    s32 answer;
    u8 hasFailed;
    u8 canWrite;                                                          // ? a place for the files was chosen
    u8 unknown22[2];
    String readName;
    s32 readKind;
    Ref<char> fileText;                                                   // of the file that was read last
    u32 fileTextSize;
    u8 scripts[0x500 - 0x38];                                             // a script state of its own, in which that file was run
    String writeName;
    s32 writeKind;
    Ref<u8> block;                                                        // text that is not packed yet; at the end the whole file
    Vector<Block> blocks;                                                 // the packed ones
    s32 blockUsed;
    s32 writeState;                                                       // 1 = text is expected, 2 = the file is complete
    String eraseName;
    String folder, pattern;                                               // ...\save and ...\save\*

    // ---- requests. then = function of the game without arguments
    bool hasFile(const String& name, FileKind kind) const { return callVirtual<bool>(this, kHasFileSlot, {&name, kind}); }
    void read(const String& name, FileKind kind, u32 then) { call(exe::fn::mission::storageRead, this, {&name, kind}); afterwards(then); }
    void write(const String& name, FileKind kind, u32 then) { call(exe::fn::mission::storageWriteOne, this, {&name, kind}); afterwards(then); }
    void writeAll(const String& name, u32 then) { call(exe::fn::mission::storageWriteTwo, this, {&name}); afterwards(then); }
    static void afterwards(u32 then) { call(exe::fn::mission::afterStorage, then); }
    void checkAgain() { call(exe::fn::mission::storageCheckAgain, this); }
    void requestRead(const String& name, s32 kind);
    void requestWrite(const String& name, s32 kind);
    void requestWriteAll(const String& name);
    void readNow(const String& name, s32 kind);
    void forgetFile();

    // ---- what the player is asked or told
    void ask(const String& text, u8 hasYes, u8 hasNo, u8 hasOk);
    void setAnswer(s32 to);

    // ---- the text of a file that is written
    void openBlock();
    void packBlock();
    void finishFile();
    void dropBlock();
    void writeFile();
    void loadFile();                                                      // readName -> fileText, run in its own script state
    void runFile();

    // ---- files on the disk
    void findFolder();
    std::string pathOf(const String& name, const char* file) const;
    bool isPlayer(const String& name) const;
    bool profileIsSound(const String& name) const;                         // storage.cpp: whole files, or the profile is set aside (once per name)
    bool hasStoredFile(const String& name, s32 kind) const;
    bool hasRoom() const;
    void listPlayers(Vector<String>& names) const;
    void newestPlayer(String& name) const;                                // name = raw memory
    void setValid(const String& name);
    void clearValid(const String& name);
    void giveBackValid(const String& name);                                // after a save that did not end: the files are the old ones, the player is offered again
    void giveBackValid();                                                 // the same for every folder (the game was ended in the middle of a save)
    void makeFolder(const String& name) const;
    void erasePlayer(const String& name);

    void update();                                                        // one step of the request
    enum { kCanWriteSlot = 2, kHasFileSlot = 7, kIsPlayerSlot = 8, kMakeFolderSlot = 9, kWriteFileSlot = 11, kErasePlayerSlot = 13, kClearValidSlot = 14, kSetValidSlot = 15 };   // slots of the table of a storage
private:
    void fail(const char* text);
    void updateWriting();
    void updateErasing();
};
AT(Storage, result, 8); AT(Storage, promptHasOk, 0xF); AT(Storage, prompt, 0x14); AT(Storage, canWrite, 0x21); AT(Storage, readKind, 0x2C); AT(Storage, fileText, 0x30); AT(Storage, scripts, 0x38); AT(Storage, writeName, 0x500);
AT(Storage, blocks, 0x510); AT(Storage, blockUsed, 0x520); AT(Storage, writeState, 0x524); AT(Storage, folder, 0x530); AT(Storage, pattern, 0x538);


// calls the function kept at this address, once
inline void callOnce(u32 keptAt) {
    u32& kept = game::global<u32>(keptAt);
    const u32 function = kept;
    kept = 0;
    if (function) call(function, 0);
}
}  // namespace mission
