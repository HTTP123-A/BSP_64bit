// node_file.cpp - reading the structured files (models, scenes): thin wrapper around the game's reader.
#include "game_calls.h"
#include "resources.h"

namespace game {
using namespace scene;
bool NodeFile::hasMore() { return call<bool>(kFileHasMore, this); }
u32 NodeFile::readNumber() { return call(kFileReadNumber, this); }
float NodeFile::readFloat() { return callFloat(kFileReadFloat, this); }
void NodeFile::readText(String& to) {
    String text;                                                          // the game makes it, we free it
    call(kFileReadText, this, {&text});
    to.assign(text.view());
    text.destroy();
}
void NodeFile::skip() { call(kFileSkip, this); }
FilePartReader::FilePartReader(NodeFile& inside) { call(kFileOpenPart, &inside, {&file_}); }
FilePartReader::~FilePartReader() { call(kFileClosePart, &file_); }
}  // namespace game
