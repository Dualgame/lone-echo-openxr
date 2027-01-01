#pragma once
// Pieces of an actor outside the view are not drawn. The engine tests an actor as a whole; characters and the body of the player have many pieces.
// A skinned vertex lies between the places its bones move it to, so a piece is outside if one side of the view has the spheres of all its bones outside.
#include <stddef.h>
#include <stdint.h>
namespace NRadEngine { class CGVertexFormat; }

namespace NLeq {
struct SPieces;                                       // of one mesh list
extern bool gPieces;                                  // command "set pieces 0|1"
void PiecesLoad(const void *list, size_t buffer, const ::NRadEngine::CGVertexFormat &format, const void *vertices, size_t count);  // skinned vertex buffers only
void PiecesFree(const void *list);
void PiecesView(size_t viewport, const float *viewproj);  // row vectors, rows a b c d
const SPieces *PiecesOf(const void *list);
struct SPieceActor {
    const SPieces *pieces;
    const float *world;    // 4 x 4, row vectors
    const float *bones;    // 3 rows of 4 for each bone, column vectors; null: not skinned
    size_t numbones;
};
// The viewports of the mask in which the piece may be visible. sphere: x y z r before the move into the world, for a piece without bones.
uint16_t PieceViews(const SPieceActor &actor, size_t buffer, const float *sphere, uint16_t mask);
// Metres from a point of the world to the nearest sphere of the piece, 0 if it is not known.
float PieceDistance(const SPieceActor &actor, size_t buffer, const float *sphere, const float *point);
void PiecesCount(uint64_t &tested, uint64_t &dropped);  // since the last call
}  // namespace NLeq
