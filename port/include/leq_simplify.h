#pragma once
// Fewer triangles where nobody can see the difference. The static meshes of a level come with a few authored levels of detail, but a pipe six metres away still has all the
// triangles for a look from ten centimetres. When a level is loaded, each material section of a static mesh gets up to six coarser index lists with a known error (vertices stay);
// every frame the section takes the coarsest list whose error is smaller than a part of a pixel at the nearest visible instance. Prepass, main pass and shadows use the same list.
#include <stddef.h>
namespace NRadEngine { struct SGStaticInstancesData; class CGInstancedMesh; class CGMesh; class CGMeshListData; }

namespace NLeq {
typedef ::NRadEngine::SGStaticInstancesData Statics;
extern float gLevelPixels;                                    // allowed error in pixels, 0: all triangles; property debug.leq.simplify and command "set simplify", hundredths
extern float gLevelWidth;                                     // of the drawn picture of both eyes, in pixels; set once a frame
extern float gLevelCrowd;                                     // a section with fewer pixels a triangle may have four times that error, 0: never; property debug.leq.simplify.crowd and command "set crowd", hundredths
void LevelsLoad(Statics &data, const char *gpumem);           // before the index buffers are made; the key is the address of the data
void LevelsLoad(const void *key, ::NRadEngine::CGMeshListData &list, const char *gpumem);  // of actors: one place, or bones
const void *LevelsIndices(const void *key, unsigned indexsize, size_t buffer, const void *stored, unsigned &count);  // the longer list with the coarser ones at its end
void LevelsLoaded(const void *key);                           // the index buffers are made
void LevelsFree(const void *key);
struct SLevelSet *LevelsOf(const void *key);
void LevelsView(SLevelSet *set, const float *camera);         // in the space of the level, once a frame before the visible instances
void LevelsBegin(SLevelSet *set, size_t mesh);
void LevelsInstance(SLevelSet *set, size_t mesh, size_t instance);  // visible; index over all instances of the level
void LevelsApply(SLevelSet *set, size_t mesh, ::NRadEngine::CGInstancedMesh &drawn);
void LevelsApply(SLevelSet *set, size_t mesh, const ::NRadEngine::CGMesh &drawn, float distance, bool mirrored);  // metres to the nearest point of the mesh
void LevelsApply(SLevelSet *set, size_t mesh, const ::NRadEngine::CGMesh &drawn, const float *camera);  // a mesh of the level that stands still; camera in its space
// Instances that are drawn with arguments from a buffer: the indices of one section for the nearest and the largest instance of its type; false: as stored
bool LevelsChoose(const SLevelSet *set, size_t mesh, size_t section, const ::NRadEngine::CGMesh &drawn, float distance, float scale, bool mirrored, unsigned &start, unsigned &count);
void LevelsCount(unsigned long long &full, unsigned long long &drawn);  // triangles of the sections drawn since the last call, one instance each
}  // namespace NLeq
