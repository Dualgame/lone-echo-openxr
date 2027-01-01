// Functions the PC linker has and no source file defines: it folded each with an identical function of another class, or MSVC inlined them everywhere.
// Bodies = code of LE PC 2536031109758600 at the address (from r14.pdb); without an address: [inferred] from the class.
#include "leq_port.h"
#include <atomic>  // before the engine headers: one of them includes it inside a namespace
#include <math.h>
#include <stdlib.h>
#include "engine/libs/animation/data/poseutils.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/archive/carchiveresource.h"
#include "engine/libs/audio/caudioshape.h"
#include "engine/libs/audio/cstubsound.h"
#include "engine/libs/audio/cstubsoundemitter.h"
#include "engine/libs/audio/wwise/cwwiseaudioinputcallbackregistry.h"
#include "engine/libs/audio/wwise/cwwiseengine.h"
#include "engine/libs/audio/wwise/cwwiselowlevelio.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/ccheckpointcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/script/cscriptinstance.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/numerics/ccapsule.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/os/csysheap.h"
#include "engine/libs/os/input/csysmotion.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphgeo.h"
#include "engine/libs/physics/data/spxdata.h"
#include "engine/libs/presence/cpresencereg.h"
#include "engine/libs/runtime/data/cvodata.h"
#include "engine/libs/scene/ccanvas.h"
#include "game/r14/r14components/cr14atmospherechangecs.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14components/cr14rotationconstraintcs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "game/r14/r14components/cr14positionconstraintcs.h"

namespace NRadEngine {
const CArchive &CArchiveResource::Archive() const { return archive; }

AkUInt32 CWwiseLowLevelIO::GetBlockSize(AkFileDesc &) { return 1; }  // 0x8b50d0

char &CString::operator[](unsigned __int64 i) { return Get()[i]; }  // 0x8ba60
const char &CString::operator[](unsigned __int64 i) const { return const_cast<CString *>(this)->Get()[i]; }  // 0x8ba60
CString::CString(const CMemParmsT<unsigned __int64> &p, const char *s, unsigned int external) : CString(s, external, p) {}
CString::CString(const CString &o) : CTable<char>(CMemParmsT<unsigned __int64>()) { *this = o; }
char *CString::AsciiPriv() { return Get(); }

CInputDevice *CInputListener::Device(unsigned __int64 idx) const { return devices[idx].device; }
CSymbol64 CInputDevice::Type() const { return id.type; }
EGamepadType CGamepadInputDevice::Type() const { return CSysGamepad::Type(index); }

void CPhBody::SetRigidCollision(float f) { data.rigidcol = f; }
int CPhGeo::Serialize(CSerializer &) { return 0; }  // tools only
int SPxCtShapeRangeData::Serialize(CSerializer &) { return 0; }  // tools only
void CPhysicsCS::DeferredWarpAllPhysics(SCompactPoolHandle hcomp, CTransfQ frame, unsigned int freeze) { WarpAllPhysics(hcomp, frame, freeze); }  // debug only: ResetAllFrisbees
CSymbol64 CAnimationCS::JointName(SCompactPoolHandle hcomp, unsigned int joint) { return Skeleton(hcomp).JointTree()[joint].name; }
unsigned int CCapsule::Intersects(const C3Vector &p) const {
    float along;
    return (p - CGeoMath::ClosestPointOnSegment(p0, p1, p, along)).SquaredMag() <= r * r;
}
template void CEventDB::UnregisterListener<SComponentEvent>(unsigned __int64);  // 0xa01a0
template void CCompactPool<NRadGame::SR14AtmosphereChangeCI, SComponentID>::Shutdown();  // 0x451530
// inline in a header that not every caller includes
void (*leqKeepBlendTransforms)(CTransfQ &, const CTransfQ &, float, float, float, float) = &BlendTransforms;  // 0x92b160
CPresenceTagged *(*leqKeepTagsToPresence)(unsigned int, unsigned int) = &CPresenceTagged::TagsToPresence;  // 0x2487a0, inline in cpresencereg.h
namespace NRadGame {
}
}  // namespace NRadEngine

namespace AK {
void *AllocHook(size_t size) { return ::NRadEngine::CGlobal<::NRadEngine::CWwiseEngine, 0>::Instance()->allocator.Alloc(size); }
}
extern "C" int D3DPERF_GetStatus() { return 0; }
struct AGSContext;
extern "C" int agsDriverExtensionsDX11_BeginUAVOverlap(AGSContext *) { return -1; }
