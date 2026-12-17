// node_file.cpp - reading the structured files (models, scenes): thin wrapper around the game's reader.
#include "game_calls.h"
#include "resources.h"

namespace game {
using namespace scene;
bool NodeFile::hasMore() { return call<bool>(::game::exe::fn::scene::fileHasMore, this); }
u32 NodeFile::readNumber() { return call(::game::exe::fn::scene::fileReadNumber, this); }
float NodeFile::readFloat() { return callFloat(::game::exe::fn::scene::fileReadFloat, this); }
void NodeFile::readText(String& to) {
    String text;                                                          // the game makes it, we free it
    call(::game::exe::fn::scene::fileReadText, this, {&text});
    to.assign(text);                                                      // as B7ED40: resize to its length, then the bytes when it has any
    text.destroy();
}
void NodeFile::skip() { call(::game::exe::fn::scene::fileSkip, this); }
FilePartReader::FilePartReader(NodeFile& inside) { call(::game::exe::fn::scene::fileOpenPart, &inside, {&file_}); }
FilePartReader::~FilePartReader() { call(::game::exe::fn::scene::fileClosePart, &file_); }
}  // namespace game
