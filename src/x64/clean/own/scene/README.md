# own/scene - the scene tree, models, textures, terrain, camera

One module per file (`scene_*` in `../modules.json`, switches in `switches.tsv`). `scene_walk.cpp/.h` (module `hot_scene`) is the walk over the scene tree of one view (was own/hot_scene.cpp/.h; d3d9 cascade_walk/less_draws use the header). Kind numbers of `kind_rows.inc` are the names of `../weapons/object_kinds.h` (one table for weapons and scene); numbers without a known class stay decimal.

| file | module | what |
|---|---|---|
| `scene_walk.cpp` | `hot_scene` | the walk over the scene tree of one view: which nodes can be seen, and one draw entry for every visible surface, sorted into its batch. |
| `animation.cpp` | `scene_animation` | moving parts of models: the curves of a track, the pose of a node, and reading them from the model file. |
| `node_file.cpp` | `scene_node_file` | reading the structured files (models, scenes): thin wrapper around the game's reader. |
| `structured_reader.cpp` | `scene_structured_reader` | the reader below node_file.cpp: raw bytes, floats and the first word of a part of a structured file, closing a part, and the writer. |
| `memory_streams.cpp` | `scene_memory_streams` | a file that lies in memory as a whole, read like any other stream; making one from a stream, a range of it or a block of bytes. |
| `stream_words.cpp` | `scene_stream_words` | reading one 16-bit number from a stream of any kind (the font files are made of them). |
| `scene_tokenizer.cpp` | `scene_tokenizer` | the text of a scene, effect or settings file cut into tokens: the byte to come, the token to come, taking either. |
| `resources.cpp` | `scene_resources` | a loaded model file (Resource) and its use in the scene (ResourceInstance): making, reading the hierarchy, finding the items of a node, ending. |
| `resource_manager.cpp` | `scene_resource_manager` | the list of loaded model files and of the parsers that read them, the registry of generated resources. |
| `visibility.cpp` | `scene_visibility` | showing and hiding: terrain nodes against a plane of the camera, units, distant soldiers, and the people and cars that exist only while the camera sees their pl |
| `simple_functions.cpp` | `scene_simple` | functions the compiler of the game made once per class: type tests, deleting, the one-of-a-kind parsers. One body each here, the classes are in simple_rows.inc. |
| `pools.cpp` | `scene_pools` | taking and giving back nodes, models, groups ... from their pools, and the small functions around them. Which class has which pool: pool_rows.inc. |
| `kinds.cpp` | `scene_kinds` | the class of a game object: which kinds it counts as, its name, the lists of the world it stands in, and the ends of simple objects. One body each; the classes  |
| `texture_objects.cpp` | `scene_textures` | the objects around the Direct3D textures and surfaces: making, describing, locking, letting go. |
| `texture_loading.cpp` | `scene_texture_files` | textures from files, and textures the game makes itself. |
| `texture_cache.cpp` | `scene_texture_cache` | the three caches of the renderer (textures, effects, vertex declarations) and how a texture is asked for by name. |
| `texture_atlas.cpp` | `scene_atlas` | atlases: one large picture with many small ones. An .ats file says which picture lies where: |
| `texture_animation.cpp` | `scene_texture_animation` | textures that change with time. shaderfx\animtextures.lua names their pictures:  AnimatedTexture = { Fire = { FPS = 15, Textures = { "fire1.dds", "fire2.dds" }  |
| `models.cpp` | `scene_models` | nodes with content: groups, models whose parts or vertices follow bones, quad trees, and how the loader makes them. |
| `mesh.cpp` | `scene_mesh` | a mesh: sections (triangles with one material), streams of vertices and indices, LOD levels. Reading it from a model file, copying it, its size. |
| `nodes.cpp` | `scene_nodes` | the tree of the scene: nodes with place and size, their groups and animation, looking them up by name, copying them, and the roots of a scene. |
| `terrain_heights.cpp` | `scene_terrain` | height and slope of the ground at a place, the blocks of heights of the tiles, and the layer that craters and buildings raise. |
| `terrain_tree.cpp` | `scene_terrain_tree` | the tree over the tiles of the ground, and where a line hits the ground. |
| `node_places.cpp` | `scene_places` | where a node stands: its place beside its parent and in the world, moving it to another parent, the lights that reach it, and letting it go. |
| `camera.cpp` | `scene_camera` | making, turning and asking the camera; the six planes around what it sees. |
| `foliage.cpp` | `scene_foliage` | what of the bushes and trees is in the picture. For every camera the visible cells become sections of a mesh, anew in every picture. |
| `hits.cpp` | `scene_hits` | lines and spheres against triangles: where a line meets the ground of one tile, and how near a ball comes to the parts of a hull. |

## One text per address (17/12, lane E2)

Where a readable row of this folder and a generated text (auto_*, lanec_*) take over the same function, config/game/replace.ini pins one of them off.
The readable one is used for these, by the fault-sim judge (equal on 40 cases or all the cases there are; section "two texts: the readable one is used" of the ini):

* 0x4F3EF0 sharesOfCorners (hits)
* 0xB3DF40 0xB3E080 0xB3E190 0xB3E1F0 0xB3E230 (texture_loading)
* 0xB6FDF0 setKind (camera)
* 0xB8F8C0 0xB915A0 (models)
* 0xB937A0 readLight (mesh)
* 0xC302A0 setTime (texture_animation)
* 0xAE5550 readTreeCell (foliage: only the fields the exe writes; the judge sees 5 x87 values the exe leaves in 17 of 165 cases) (batch 2)
* 0xB729A0 copyIndices (mesh: count and size asked again as the exe; copyVertices 0xB72A70 the same, still a judge crash) (batch 2)
* 0xAE47E0 addTreesInPicture (foliage: the ground's place asked for each plane and once after, the part kept in the cell while its section is built) (batch 3)
* 0xB2C2D0 loadTextureFile (texture_loading: the file is opened by a copy of the name, as the exe does) (batch 3)
* 0xB72A70 copyVertices (mesh: the size of the copy is a 32-bit product) (batch 3)
* 0xAF73A0 drawParticles (a draw slot that returns nothing: the judge's 20 differing cases are only the eax the exe leaves, equal on all 224 cases when the row is taken as void) and 0xB72F80 drawMesh (levels walked as the exe for any count, the depth per entry, the count checked at every step) (batch 4)
* 0xB74B60 deleteModel, 0xB916C0 deleteSkinModel (models: no made-up case runs, equal on the 40 cases of a real memory dump lc6b1039) (batch 3)

Waived (the readable row stays off, the reason is written here):

* 0xB3FA90 reloadFlat: the exe hands D3DXGetImageInfoFromFileInMemory a picture info on its stack that it never clears; the judge's import fills nothing, so the exe reads stack bytes and the C++ zeros. Same calls otherwise (the name note 0xB3F5D0 and the support singleton are made as in the exe).

The readable rows that the judge still finds different stay off (section "two texts: the generated one is used"); the list is in MOD/agents/sub/laneC_status.txt (17.12 03:0x E2).

## Waivers and open rows of mesh.cpp (17/12, lane E5)

* 0xB93710 readLevels: waived. It reads each level as the exe (two floats, two numbers, through the game's reader) but appends it with
  appendLevel (B73270), which in the exe writes past the 4 level places of the mesh (+10 + count*16, no bound) when a file has more levels
  or the count is broken. Our appendLevel keeps the extra levels in a side list (own/shared/mesh_levels.h) instead of writing over the
  fields after them. The judge's 5 of 10 differing cases are made-up meshes with such counts: the exe overwrote the fields behind the levels.
  This is the bug fix on purpose; for 0..3 levels both are the same.
* 0xB93D30 readTexture: written call by call as the exe (lane E5 3dc10358a), but the judge has no comparable case: the exe itself faults in
  all its made-up cases in setTextureSlot (B18A03); with --calls both the old and the new text differ from the exe only in a made-up pool block
  of the answered reader. Not proven; stays as it was in replace.ini.
