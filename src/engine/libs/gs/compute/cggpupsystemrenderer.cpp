#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/gs/compute/cggpupsystemrenderer.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/gs/cgcomputebarrier.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgdebugrenderoptions.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgengineresources.h"
#include "engine/libs/gs/cggpuparticleeffectinstance.h"
#include "engine/libs/gs/cgmesh.h"
#include "engine/libs/gs/cgmeshlistresource.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgsurfacemanager.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/cquantizer.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/gs/data/sggpupsysdata.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/simd/intrin.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/gs/cfrustumculler.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/cgreflectionprobes.h"
#include "engine/libs/gs/lighttypes.h"
#include "engine/libs/numerics/ccolor3f.h"
#include "engine/libs/gs/cgdynamicinstanceinstance.h"
#include "engine/libs/gs/cgdynamicinstanceresource.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgstandaloneshader.h"

#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c4ivector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/csphere.h"
#include <stddef.h>
namespace NRadEngine {
struct SPointSpriteConstants {
public:
    float k_bokeh_max_size;
    ::NRadEngine::C2Vector k_inverse_viewport_dimensions;
    unsigned int k_forceopaque;
};
}
static_assert(sizeof(::NRadEngine::SPointSpriteConstants) == 16, "sizeof NRadEngine::SPointSpriteConstants");
static_assert(offsetof(::NRadEngine::SPointSpriteConstants, k_bokeh_max_size) == 0, "offsetof NRadEngine::SPointSpriteConstants::k_bokeh_max_size");
static_assert(offsetof(::NRadEngine::SPointSpriteConstants, k_inverse_viewport_dimensions) == 4, "offsetof NRadEngine::SPointSpriteConstants::k_inverse_viewport_dimensions");
static_assert(offsetof(::NRadEngine::SPointSpriteConstants, k_forceopaque) == 12, "offsetof NRadEngine::SPointSpriteConstants::k_forceopaque");
namespace NRadEngine {
struct SUpdateBlockConstants {
public:
    unsigned int k_numblocks;
    float k_elapsedtime;
};
}
static_assert(sizeof(::NRadEngine::SUpdateBlockConstants) == 8, "sizeof NRadEngine::SUpdateBlockConstants");
static_assert(offsetof(::NRadEngine::SUpdateBlockConstants, k_numblocks) == 0, "offsetof NRadEngine::SUpdateBlockConstants::k_numblocks");
static_assert(offsetof(::NRadEngine::SUpdateBlockConstants, k_elapsedtime) == 4, "offsetof NRadEngine::SUpdateBlockConstants::k_elapsedtime");
namespace NRadEngine {
struct SUpdateConstants {
public:
    ::NRadEngine::C44Matrix view;
    ::NRadEngine::C44Matrix viewproj;
    ::NRadEngine::C44Matrix viewinv;
    ::NRadEngine::C44Matrix projinv;
    ::NRadEngine::C3Vector noiseoffset;
    float projectiona;
    ::NRadEngine::C3Vector particletranslation;
    float projectionb;
    float elapsedtime;
    unsigned int systemidx;
    unsigned int warmupstepsize;
    unsigned int warmuptotal;
    unsigned int numgforces;
    ::NRadEngine::C3Vector forcegridpos;
    float forcegridsize;
};
}
static_assert(sizeof(::NRadEngine::SUpdateConstants) == 324, "sizeof NRadEngine::SUpdateConstants");
static_assert(offsetof(::NRadEngine::SUpdateConstants, view) == 0, "offsetof NRadEngine::SUpdateConstants::view");
static_assert(offsetof(::NRadEngine::SUpdateConstants, viewproj) == 64, "offsetof NRadEngine::SUpdateConstants::viewproj");
static_assert(offsetof(::NRadEngine::SUpdateConstants, viewinv) == 128, "offsetof NRadEngine::SUpdateConstants::viewinv");
static_assert(offsetof(::NRadEngine::SUpdateConstants, projinv) == 192, "offsetof NRadEngine::SUpdateConstants::projinv");
static_assert(offsetof(::NRadEngine::SUpdateConstants, noiseoffset) == 256, "offsetof NRadEngine::SUpdateConstants::noiseoffset");
static_assert(offsetof(::NRadEngine::SUpdateConstants, projectiona) == 268, "offsetof NRadEngine::SUpdateConstants::projectiona");
static_assert(offsetof(::NRadEngine::SUpdateConstants, particletranslation) == 272, "offsetof NRadEngine::SUpdateConstants::particletranslation");
static_assert(offsetof(::NRadEngine::SUpdateConstants, projectionb) == 284, "offsetof NRadEngine::SUpdateConstants::projectionb");
static_assert(offsetof(::NRadEngine::SUpdateConstants, elapsedtime) == 288, "offsetof NRadEngine::SUpdateConstants::elapsedtime");
static_assert(offsetof(::NRadEngine::SUpdateConstants, systemidx) == 292, "offsetof NRadEngine::SUpdateConstants::systemidx");
static_assert(offsetof(::NRadEngine::SUpdateConstants, warmupstepsize) == 296, "offsetof NRadEngine::SUpdateConstants::warmupstepsize");
static_assert(offsetof(::NRadEngine::SUpdateConstants, warmuptotal) == 300, "offsetof NRadEngine::SUpdateConstants::warmuptotal");
static_assert(offsetof(::NRadEngine::SUpdateConstants, numgforces) == 304, "offsetof NRadEngine::SUpdateConstants::numgforces");
static_assert(offsetof(::NRadEngine::SUpdateConstants, forcegridpos) == 308, "offsetof NRadEngine::SUpdateConstants::forcegridpos");
static_assert(offsetof(::NRadEngine::SUpdateConstants, forcegridsize) == 320, "offsetof NRadEngine::SUpdateConstants::forcegridsize");
namespace NRadEngine {
struct SEmitConstants {
public:
    unsigned int k_systemidx;
    float k_elapsedtime;
};
}
static_assert(sizeof(::NRadEngine::SEmitConstants) == 8, "sizeof NRadEngine::SEmitConstants");
static_assert(offsetof(::NRadEngine::SEmitConstants, k_systemidx) == 0, "offsetof NRadEngine::SEmitConstants::k_systemidx");
static_assert(offsetof(::NRadEngine::SEmitConstants, k_elapsedtime) == 4, "offsetof NRadEngine::SEmitConstants::k_elapsedtime");
namespace NRadEngine {
struct SEmitBSpriteConstants {
public:
    unsigned int k_systemidx;
};
}
static_assert(sizeof(::NRadEngine::SEmitBSpriteConstants) == 4, "sizeof NRadEngine::SEmitBSpriteConstants");
static_assert(offsetof(::NRadEngine::SEmitBSpriteConstants, k_systemidx) == 0, "offsetof NRadEngine::SEmitBSpriteConstants::k_systemidx");
namespace NRadEngine {
struct SUpdateBSpriteConstants {
public:
    float k_elapsedtime;
    unsigned int k_systemidx;
    unsigned int k_warmupstepsize;
    unsigned int k_warmuptotal;
};
}
static_assert(sizeof(::NRadEngine::SUpdateBSpriteConstants) == 16, "sizeof NRadEngine::SUpdateBSpriteConstants");
static_assert(offsetof(::NRadEngine::SUpdateBSpriteConstants, k_elapsedtime) == 0, "offsetof NRadEngine::SUpdateBSpriteConstants::k_elapsedtime");
static_assert(offsetof(::NRadEngine::SUpdateBSpriteConstants, k_systemidx) == 4, "offsetof NRadEngine::SUpdateBSpriteConstants::k_systemidx");
static_assert(offsetof(::NRadEngine::SUpdateBSpriteConstants, k_warmupstepsize) == 8, "offsetof NRadEngine::SUpdateBSpriteConstants::k_warmupstepsize");
static_assert(offsetof(::NRadEngine::SUpdateBSpriteConstants, k_warmuptotal) == 12, "offsetof NRadEngine::SUpdateBSpriteConstants::k_warmuptotal");
namespace NRadEngine {
struct SBSpriteGlobalConstants {
public:
    ::NRadEngine::C44Matrix k_irradiancemtx[32];
    ::NRadEngine::C4Vector k_irradiancehalfdims[32];
    ::NRadEngine::C3Vector k_irradiancetint;
    unsigned int k_shadowbakemask;
    unsigned int k_shmask;
    unsigned int k_numirradiancetextures;
    unsigned int k_numpointlights;
    unsigned int k_numdirlights;
    unsigned int k_numspotlights;
    unsigned int k_forceopaque;
};
}
static_assert(sizeof(::NRadEngine::SBSpriteGlobalConstants) == 2600, "sizeof NRadEngine::SBSpriteGlobalConstants");
static_assert(offsetof(::NRadEngine::SBSpriteGlobalConstants, k_irradiancemtx) == 0, "offsetof NRadEngine::SBSpriteGlobalConstants::k_irradiancemtx");
static_assert(offsetof(::NRadEngine::SBSpriteGlobalConstants, k_irradiancehalfdims) == 2048, "offsetof NRadEngine::SBSpriteGlobalConstants::k_irradiancehalfdims");
static_assert(offsetof(::NRadEngine::SBSpriteGlobalConstants, k_irradiancetint) == 2560, "offsetof NRadEngine::SBSpriteGlobalConstants::k_irradiancetint");
static_assert(offsetof(::NRadEngine::SBSpriteGlobalConstants, k_shadowbakemask) == 2572, "offsetof NRadEngine::SBSpriteGlobalConstants::k_shadowbakemask");
static_assert(offsetof(::NRadEngine::SBSpriteGlobalConstants, k_shmask) == 2576, "offsetof NRadEngine::SBSpriteGlobalConstants::k_shmask");
static_assert(offsetof(::NRadEngine::SBSpriteGlobalConstants, k_numirradiancetextures) == 2580, "offsetof NRadEngine::SBSpriteGlobalConstants::k_numirradiancetextures");
static_assert(offsetof(::NRadEngine::SBSpriteGlobalConstants, k_numpointlights) == 2584, "offsetof NRadEngine::SBSpriteGlobalConstants::k_numpointlights");
static_assert(offsetof(::NRadEngine::SBSpriteGlobalConstants, k_numdirlights) == 2588, "offsetof NRadEngine::SBSpriteGlobalConstants::k_numdirlights");
static_assert(offsetof(::NRadEngine::SBSpriteGlobalConstants, k_numspotlights) == 2592, "offsetof NRadEngine::SBSpriteGlobalConstants::k_numspotlights");
static_assert(offsetof(::NRadEngine::SBSpriteGlobalConstants, k_forceopaque) == 2596, "offsetof NRadEngine::SBSpriteGlobalConstants::k_forceopaque");
namespace NRadEngine {
struct SBSpriteDrawConstants {
public:
    ::NRadEngine::C44Matrix k_world;
    unsigned int k_systemidx;
    unsigned int k_probeidx;
    unsigned int k_reversespawnorder;
};
}
static_assert(sizeof(::NRadEngine::SBSpriteDrawConstants) == 76, "sizeof NRadEngine::SBSpriteDrawConstants");
static_assert(offsetof(::NRadEngine::SBSpriteDrawConstants, k_world) == 0, "offsetof NRadEngine::SBSpriteDrawConstants::k_world");
static_assert(offsetof(::NRadEngine::SBSpriteDrawConstants, k_systemidx) == 64, "offsetof NRadEngine::SBSpriteDrawConstants::k_systemidx");
static_assert(offsetof(::NRadEngine::SBSpriteDrawConstants, k_probeidx) == 68, "offsetof NRadEngine::SBSpriteDrawConstants::k_probeidx");
static_assert(offsetof(::NRadEngine::SBSpriteDrawConstants, k_reversespawnorder) == 72, "offsetof NRadEngine::SBSpriteDrawConstants::k_reversespawnorder");
namespace NRadEngine {
struct SMeshEmitConstants {
public:
    unsigned int k_systemidx;
};
}
static_assert(sizeof(::NRadEngine::SMeshEmitConstants) == 4, "sizeof NRadEngine::SMeshEmitConstants");
static_assert(offsetof(::NRadEngine::SMeshEmitConstants, k_systemidx) == 0, "offsetof NRadEngine::SMeshEmitConstants::k_systemidx");
namespace NRadEngine {
struct SMeshUpdateConstants {
public:
    float k_elapsedtime;
    unsigned int k_systemidx;
    unsigned int k_warmupstepsize;
    unsigned int k_warmuptotal;
};
}
static_assert(sizeof(::NRadEngine::SMeshUpdateConstants) == 16, "sizeof NRadEngine::SMeshUpdateConstants");
static_assert(offsetof(::NRadEngine::SMeshUpdateConstants, k_elapsedtime) == 0, "offsetof NRadEngine::SMeshUpdateConstants::k_elapsedtime");
static_assert(offsetof(::NRadEngine::SMeshUpdateConstants, k_systemidx) == 4, "offsetof NRadEngine::SMeshUpdateConstants::k_systemidx");
static_assert(offsetof(::NRadEngine::SMeshUpdateConstants, k_warmupstepsize) == 8, "offsetof NRadEngine::SMeshUpdateConstants::k_warmupstepsize");
static_assert(offsetof(::NRadEngine::SMeshUpdateConstants, k_warmuptotal) == 12, "offsetof NRadEngine::SMeshUpdateConstants::k_warmuptotal");
namespace NRadEngine {
struct SMeshInstanceConstants {
public:
    unsigned int k_systemidx;
    ::NRadEngine::C3Vector k_world_translation;
    ::NRadEngine::CQuaternion k_world_rotation;
    unsigned int k_buffoffset;
    ::NRadEngine::C3Vector k_prev_world_translation;
    ::NRadEngine::CQuaternion k_prev_world_rotation;
    ::NRadEngine::C3Vector k_eyepos;
    unsigned int k_probeidx;
    ::NRadEngine::C4iVector k_lightmapindices[10];
};
}
static_assert(sizeof(::NRadEngine::SMeshInstanceConstants) == 240, "sizeof NRadEngine::SMeshInstanceConstants");
static_assert(offsetof(::NRadEngine::SMeshInstanceConstants, k_systemidx) == 0, "offsetof NRadEngine::SMeshInstanceConstants::k_systemidx");
static_assert(offsetof(::NRadEngine::SMeshInstanceConstants, k_world_translation) == 4, "offsetof NRadEngine::SMeshInstanceConstants::k_world_translation");
static_assert(offsetof(::NRadEngine::SMeshInstanceConstants, k_world_rotation) == 16, "offsetof NRadEngine::SMeshInstanceConstants::k_world_rotation");
static_assert(offsetof(::NRadEngine::SMeshInstanceConstants, k_buffoffset) == 32, "offsetof NRadEngine::SMeshInstanceConstants::k_buffoffset");
static_assert(offsetof(::NRadEngine::SMeshInstanceConstants, k_prev_world_translation) == 36, "offsetof NRadEngine::SMeshInstanceConstants::k_prev_world_translation");
static_assert(offsetof(::NRadEngine::SMeshInstanceConstants, k_prev_world_rotation) == 48, "offsetof NRadEngine::SMeshInstanceConstants::k_prev_world_rotation");
static_assert(offsetof(::NRadEngine::SMeshInstanceConstants, k_eyepos) == 64, "offsetof NRadEngine::SMeshInstanceConstants::k_eyepos");
static_assert(offsetof(::NRadEngine::SMeshInstanceConstants, k_probeidx) == 76, "offsetof NRadEngine::SMeshInstanceConstants::k_probeidx");
static_assert(offsetof(::NRadEngine::SMeshInstanceConstants, k_lightmapindices) == 80, "offsetof NRadEngine::SMeshInstanceConstants::k_lightmapindices");
namespace NRadEngine {
struct SMeshVisConstants {
public:
    ::NRadEngine::C4Vector k_frustumplanes[6];
    ::NRadEngine::CSphere k_boundspheres[10];
    unsigned int k_systemidx;
    unsigned int k_buffoffset;
    unsigned int k_indexbuffoffset;
    unsigned int k_maxinstances;
    unsigned int k_visidx;
    unsigned int k_visbuffercount;
};
}
static_assert(sizeof(::NRadEngine::SMeshVisConstants) == 280, "sizeof NRadEngine::SMeshVisConstants");
static_assert(offsetof(::NRadEngine::SMeshVisConstants, k_frustumplanes) == 0, "offsetof NRadEngine::SMeshVisConstants::k_frustumplanes");
static_assert(offsetof(::NRadEngine::SMeshVisConstants, k_boundspheres) == 96, "offsetof NRadEngine::SMeshVisConstants::k_boundspheres");
static_assert(offsetof(::NRadEngine::SMeshVisConstants, k_systemidx) == 256, "offsetof NRadEngine::SMeshVisConstants::k_systemidx");
static_assert(offsetof(::NRadEngine::SMeshVisConstants, k_buffoffset) == 260, "offsetof NRadEngine::SMeshVisConstants::k_buffoffset");
static_assert(offsetof(::NRadEngine::SMeshVisConstants, k_indexbuffoffset) == 264, "offsetof NRadEngine::SMeshVisConstants::k_indexbuffoffset");
static_assert(offsetof(::NRadEngine::SMeshVisConstants, k_maxinstances) == 268, "offsetof NRadEngine::SMeshVisConstants::k_maxinstances");
static_assert(offsetof(::NRadEngine::SMeshVisConstants, k_visidx) == 272, "offsetof NRadEngine::SMeshVisConstants::k_visidx");
static_assert(offsetof(::NRadEngine::SMeshVisConstants, k_visbuffercount) == 276, "offsetof NRadEngine::SMeshVisConstants::k_visbuffercount");
namespace NRadEngine {
struct SMeshGIConstants {
public:
    ::NRadEngine::C44Matrix k_irradiancemtx[32];
    ::NRadEngine::C4Vector k_irradiancehalfdims[32];
    ::NRadEngine::C4iVector k_irradiancevolindices[32];
    unsigned int k_shadowbakemask;
    unsigned int k_numirradiancetextures;
    unsigned int k_passidx;
    unsigned int k_systemidx;
    unsigned int k_buffoffset;
};
}
static_assert(sizeof(::NRadEngine::SMeshGIConstants) == 3092, "sizeof NRadEngine::SMeshGIConstants");
static_assert(offsetof(::NRadEngine::SMeshGIConstants, k_irradiancemtx) == 0, "offsetof NRadEngine::SMeshGIConstants::k_irradiancemtx");
static_assert(offsetof(::NRadEngine::SMeshGIConstants, k_irradiancehalfdims) == 2048, "offsetof NRadEngine::SMeshGIConstants::k_irradiancehalfdims");
static_assert(offsetof(::NRadEngine::SMeshGIConstants, k_irradiancevolindices) == 2560, "offsetof NRadEngine::SMeshGIConstants::k_irradiancevolindices");
static_assert(offsetof(::NRadEngine::SMeshGIConstants, k_shadowbakemask) == 3072, "offsetof NRadEngine::SMeshGIConstants::k_shadowbakemask");
static_assert(offsetof(::NRadEngine::SMeshGIConstants, k_numirradiancetextures) == 3076, "offsetof NRadEngine::SMeshGIConstants::k_numirradiancetextures");
static_assert(offsetof(::NRadEngine::SMeshGIConstants, k_passidx) == 3080, "offsetof NRadEngine::SMeshGIConstants::k_passidx");
static_assert(offsetof(::NRadEngine::SMeshGIConstants, k_systemidx) == 3084, "offsetof NRadEngine::SMeshGIConstants::k_systemidx");
static_assert(offsetof(::NRadEngine::SMeshGIConstants, k_buffoffset) == 3088, "offsetof NRadEngine::SMeshGIConstants::k_buffoffset");
namespace NRadEngine {
struct SMeshArgsConstants {
public:
    unsigned int k_visbuffercount;
    unsigned int k_firstvpvisidx;
};
}
static_assert(sizeof(::NRadEngine::SMeshArgsConstants) == 8, "sizeof NRadEngine::SMeshArgsConstants");
static_assert(offsetof(::NRadEngine::SMeshArgsConstants, k_visbuffercount) == 0, "offsetof NRadEngine::SMeshArgsConstants::k_visbuffercount");
static_assert(offsetof(::NRadEngine::SMeshArgsConstants, k_firstvpvisidx) == 4, "offsetof NRadEngine::SMeshArgsConstants::k_firstvpvisidx");
namespace NRadEngine {
struct SMergeSortConstants {
public:
    unsigned int k_srckeyoffs;
    unsigned int k_dstkeyoffs;
    unsigned int k_srcdataoffs;
    unsigned int k_dstdataoffs;
    unsigned int k_count;
    unsigned int k_srcsize;
};
}
static_assert(sizeof(::NRadEngine::SMergeSortConstants) == 24, "sizeof NRadEngine::SMergeSortConstants");
static_assert(offsetof(::NRadEngine::SMergeSortConstants, k_srckeyoffs) == 0, "offsetof NRadEngine::SMergeSortConstants::k_srckeyoffs");
static_assert(offsetof(::NRadEngine::SMergeSortConstants, k_dstkeyoffs) == 4, "offsetof NRadEngine::SMergeSortConstants::k_dstkeyoffs");
static_assert(offsetof(::NRadEngine::SMergeSortConstants, k_srcdataoffs) == 8, "offsetof NRadEngine::SMergeSortConstants::k_srcdataoffs");
static_assert(offsetof(::NRadEngine::SMergeSortConstants, k_dstdataoffs) == 12, "offsetof NRadEngine::SMergeSortConstants::k_dstdataoffs");
static_assert(offsetof(::NRadEngine::SMergeSortConstants, k_count) == 16, "offsetof NRadEngine::SMergeSortConstants::k_count");
static_assert(offsetof(::NRadEngine::SMergeSortConstants, k_srcsize) == 20, "offsetof NRadEngine::SMergeSortConstants::k_srcsize");
namespace NRadEngine {
struct SRibbonEmitConstants {
public:
    unsigned int k_systemidx;
};
}
static_assert(sizeof(::NRadEngine::SRibbonEmitConstants) == 4, "sizeof NRadEngine::SRibbonEmitConstants");
static_assert(offsetof(::NRadEngine::SRibbonEmitConstants, k_systemidx) == 0, "offsetof NRadEngine::SRibbonEmitConstants::k_systemidx");
namespace NRadEngine {
struct SRibbonUpdateConstants {
public:
    float k_elapsedtime;
};
}
static_assert(sizeof(::NRadEngine::SRibbonUpdateConstants) == 4, "sizeof NRadEngine::SRibbonUpdateConstants");
static_assert(offsetof(::NRadEngine::SRibbonUpdateConstants, k_elapsedtime) == 0, "offsetof NRadEngine::SRibbonUpdateConstants::k_elapsedtime");
namespace NRadEngine {
struct SRibbonVertConstants {
public:
    ::NRadEngine::C44Matrix k_worldmtx;
    ::NRadEngine::C3Vector k_facingdir;
    unsigned int k_systemidx;
};
}
static_assert(sizeof(::NRadEngine::SRibbonVertConstants) == 80, "sizeof NRadEngine::SRibbonVertConstants");
static_assert(offsetof(::NRadEngine::SRibbonVertConstants, k_worldmtx) == 0, "offsetof NRadEngine::SRibbonVertConstants::k_worldmtx");
static_assert(offsetof(::NRadEngine::SRibbonVertConstants, k_facingdir) == 64, "offsetof NRadEngine::SRibbonVertConstants::k_facingdir");
static_assert(offsetof(::NRadEngine::SRibbonVertConstants, k_systemidx) == 76, "offsetof NRadEngine::SRibbonVertConstants::k_systemidx");
namespace NRadEngine {
struct SRibbonDrawConstants {
public:
    unsigned int k_systemidx;
    unsigned int k_forceopaque;
};
}
static_assert(sizeof(::NRadEngine::SRibbonDrawConstants) == 8, "sizeof NRadEngine::SRibbonDrawConstants");
static_assert(offsetof(::NRadEngine::SRibbonDrawConstants, k_systemidx) == 0, "offsetof NRadEngine::SRibbonDrawConstants::k_systemidx");
static_assert(offsetof(::NRadEngine::SRibbonDrawConstants, k_forceopaque) == 4, "offsetof NRadEngine::SRibbonDrawConstants::k_forceopaque");
namespace NRadEngine {
struct SBinForcesConstants {
public:
    ::NRadEngine::C3Vector gridpos;
    float gridsize;
    unsigned int numforces;
};
}
static_assert(sizeof(::NRadEngine::SBinForcesConstants) == 20, "sizeof NRadEngine::SBinForcesConstants");
static_assert(offsetof(::NRadEngine::SBinForcesConstants, gridpos) == 0, "offsetof NRadEngine::SBinForcesConstants::gridpos");
static_assert(offsetof(::NRadEngine::SBinForcesConstants, gridsize) == 12, "offsetof NRadEngine::SBinForcesConstants::gridsize");
static_assert(offsetof(::NRadEngine::SBinForcesConstants, numforces) == 16, "offsetof NRadEngine::SBinForcesConstants::numforces");
#include "engine/libs/gui/gui.h"
#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/gs/cglight.h"
namespace NRadEngine {
static const CSymbol64 kComputeShaderNames[44] = {
    RAD_SYM("clearparticleblocks_cs"),
    RAD_SYM("updateparticleblocks_cs"),
    RAD_SYM("updatepblocklists_cs"),
    RAD_SYM("updateparticles_cs"),
    RAD_SYM("warmupparticles_cs"),
    RAD_SYM("updatebillboardsprites_cs"),
    RAD_SYM("warmupbillboardsprites_cs"),
    RAD_SYM("updatemeshparticles_cs"),
    RAD_SYM("warmupmeshparticles_cs"),
    RAD_SYM("meshparticleinstances_cs"),
    RAD_SYM("updateribbonparticles_cs"),
    RAD_SYM("updatesubemitters_cs"),
    RAD_SYM("emitparticles_cs"),
    RAD_SYM("emitparticles_sub_cs"),
    RAD_SYM("emitbillboardsprites_cs"),
    RAD_SYM("emitbillboardsprites_sub_cs"),
    RAD_SYM("emitmeshparticles_cs"),
    RAD_SYM("emitmeshparticles_sub_cs"),
    RAD_SYM("emitribbonparticles_cs"),
    RAD_SYM("emitribbonparticles_sub_cs"),
    RAD_SYM("countparticles_cs"),
    RAD_SYM("bspritedrawargs_cs"),
    RAD_SYM("bspritedrawargs_stereo_cs"),
    RAD_SYM("meshparticleargs_cs"),
    RAD_SYM("meshparticledrawargs_cs"),
    RAD_SYM("meshparticledrawargs_stereo_cs"),
    RAD_SYM("meshparticlevis_cs"),
    RAD_SYM("meshparticlegi_cs"),
    RAD_SYM("sortmeshparticles_firstpass_a_asc_cs"),
    RAD_SYM("sortmeshparticles_firstpass_a_desc_cs"),
    RAD_SYM("sortmeshparticles_firstpass_b_asc_cs"),
    RAD_SYM("sortmeshparticles_firstpass_b_desc_cs"),
    RAD_SYM("sortmeshparticles_iteration_asc_cs"),
    RAD_SYM("sortmeshparticles_iteration_desc_cs"),
    RAD_SYM("ribbonparticleargs_cs"),
    RAD_SYM("ribbonparticleargs_stereo_cs"),
    RAD_SYM("ribbonparticleverts_cs"),
    RAD_SYM("sortribbons_firstpass_a_cs"),
    RAD_SYM("sortribbons_firstpass_b_cs"),
    RAD_SYM("sortribbons_iteration_cs"),
    RAD_SYM("pointspriteargs_cs"),
    RAD_SYM("pointspriteargs_stereo_cs"),
    RAD_SYM("binparticleforces_cs"),
    RAD_SYM("copy_cs_win"),
};
}
namespace NRadEngine {

static const CSymbol64 kVertexShaderNames[8] = {
    RAD_SYM("renderparticles_vs"),
    RAD_SYM("renderbillboardsprites_vs"),
    RAD_SYM("renderbillboardsprites_flowmap_vs"),
    RAD_SYM("renderbillboardsprites_spec_vs"),
    RAD_SYM("renderbillboardsprites_spec_flowmap_vs"),
    RAD_SYM("renderbillboardsprites_tess_vs"),
    RAD_SYM("renderbillboardsprites_tess_flowmap_vs"),
    RAD_SYM("renderribbon_vs"),
};
}
namespace NRadEngine {

static const CSymbol64 kHullShaderNames[2] = {
    RAD_SYM("renderbillboardsprites_tess_hs"),
    RAD_SYM("renderbillboardsprites_tess_flowmap_hs"),
};
}
namespace NRadEngine {

static const CSymbol64 kDomainShaderNames[2] = {
    RAD_SYM("renderbillboardsprites_tess_ds"),
    RAD_SYM("renderbillboardsprites_tess_flowmap_ds"),
};
}
namespace NRadEngine {

static const CSymbol64 kPixelShaderNames[10] = {
    RAD_SYM("renderparticles_ps"),
    RAD_SYM("renderbillboardsprites_ps"),
    RAD_SYM("renderbillboardsprites_flowmap_ps"),
    RAD_SYM("renderbillboardsprites_emissive_ps"),
    RAD_SYM("renderbillboardsprites_emissive_flowmap_ps"),
    RAD_SYM("renderbillboardsprites_spec_ps"),
    RAD_SYM("renderbillboardsprites_spec_flowmap_ps"),
    RAD_SYM("renderbillboardsprites_spec_emissive_ps"),
    RAD_SYM("renderbillboardsprites_spec_emissive_flowmap_ps"),
    RAD_SYM("renderribbon_ps"),
};
}
namespace NRadEngine {

static const CSymbol64 kBSpriteIndexBufferName = RAD_SYM("GPU BSprite Index Buffer");
}

namespace NRadEngine {
static unsigned int MaxMeshDrawCalls(const SGParticleConfig &config) { return config.maxmeshsystems * config.avgdrawspermeshinst * 10; }
}

namespace NRadEngine {
inline unsigned int CalcNumBlocks(unsigned int numparticles)
{
    return numparticles == 0 ? 0 : (numparticles - 1) / 32 + 1;
}
}

namespace NRadEngine {
C44Matrix CalcSuperToSubMatrix(const CGGPUPSystem &supersys, const CGGPUPSystem &subsys)
{
    const unsigned int sublocal = subsys.IsLocalSpace();
    const unsigned int superlocal = supersys.IsLocalSpace();
    C44Matrix mat;
    if (sublocal == superlocal) {
        mat.Identity();
    } else {
        const CGGPUParticleEffectInstance &parent = supersys.Parent();
        parent.Transform().ToMatrix(mat);
        if (superlocal)
            mat.Inverse();
    }
    return mat;
}
}

namespace NRadEngine {
C3Vector ConvertRGBToHSV(const C3Vector &rgb);
unsigned int gDisableOptimizedGeom;

static void UpdateConstants(SGGPUPSystemConstants &consts, const CGGPUPSystem &psystem, unsigned int blocklistidx, unsigned int maxusedblocks, unsigned int randseed)
{
    const CGGPUParticleEffectInstance &effect = psystem.Parent();
    const CGGPUPSystem *supersys = psystem.SuperSystem();
    const SGGPUPSystemData &sysdata = psystem.SystemData();
    const CGGPUPSysAnimation &anim = psystem.AnimData();
    const SGGPUPSysEmitData &emitdata = psystem.EmissionData();

    const unsigned int hideparticles = sysdata.flags.True(0x400) || psystem.HideParticles() || sysdata.rendermode == SGGPUPSystemData::eDisabled;
    const unsigned int enablecollision = CGRenderConfig::NumActiveViewports() == 1 && sysdata.flags.True(0x100);
    const unsigned int snaptoemitter = sysdata.flags.True(0x40000000) && !supersys;

    consts.flags.SetTo(8, sysdata.flags.True(8));
    consts.flags.SetTo(0x10, sysdata.flags.True(0x10));
    consts.flags.SetTo(0x80, sysdata.flags.True(0x80));
    consts.flags.SetTo(0x100, enablecollision);
    consts.flags.SetTo(0x400, hideparticles);
    consts.flags.SetTo(0x1000, sysdata.flags.True(0x1000));
    consts.flags.SetTo(0x20, sysdata.flags.True(0x20));
    consts.flags.SetTo(0x4000, sysdata.flags.True(0x4000));
    consts.flags.SetTo(0x8000, sysdata.flags.True(0x8000));
    consts.flags.SetTo(0x10000, sysdata.flags.True(0x10000));
    consts.flags.SetTo(0x20000, sysdata.flags.True(0x20000));
    consts.flags.SetTo(0x40000, sysdata.flags.True(0x40000));
    consts.flags.SetTo(0x80000, sysdata.flags.True(0x80000));
    consts.flags.SetTo(0x100000, sysdata.flags.True(0x100000));
    consts.flags.SetTo(0x200000, sysdata.flags.True(0x200000));
    consts.flags.SetTo(0x400000, sysdata.billboard.fbduration == SGGPUPSystemData::eFixedRateFlipbook);
    consts.flags.SetTo(0x800000, sysdata.flags.True(0x800000));
    consts.flags.SetTo(0x1000000, psystem.FlowMapTexture() != nullptr);
    consts.flags.SetTo(0x2000000, sysdata.flags.True(0x2000000));
    consts.flags.SetTo(0x4000000, sysdata.flags.True(0x4000000));
    consts.flags.SetTo(0x8000000, sysdata.mesh.seqduration == SGGPUPSystemData::eFixedRateFlipbook);
    consts.flags.SetTo(0x10000000, sysdata.flags.True(0x10000000));
    consts.flags.SetTo(0x20000000, sysdata.flags.True(0x20000000));
    consts.flags.SetTo(0x40000000, snaptoemitter);

    consts.speed = effect.Speed();
    consts.blocklistidx = blocklistidx;
    consts.emitcount = emitdata.numparticles;
    unsigned int maxemitters = 1;
    if (supersys)
        maxemitters = CMath::Min((int)supersys->MaxEffectiveParticles(), 1024);
    consts.maxusedblocks_maxemitters = (maxusedblocks << 16) | maxemitters;
    consts.viewportmask = effect.ViewportMask();

    const C3Vector beginclr = ConvertRGBToHSV(sysdata.begincolor.To3D() * sysdata.begincolintensity);
    const C3Vector endclr = ConvertRGBToHSV(sysdata.endcolor.To3D() * sysdata.endcolintensity);
    consts.color.x.beginpt = beginclr.x;
    consts.color.x.endpt = endclr.x;
    consts.color.x.variance = sysdata.colorvar.x;
    consts.color.y.beginpt = beginclr.y;
    consts.color.y.endpt = endclr.y;
    consts.color.y.variance = sysdata.colorvar.y;
    consts.color.z.beginpt = beginclr.z;
    consts.color.z.endpt = endclr.z;
    consts.color.z.variance = sysdata.colorvar.z;
    consts.alpha.beginpt = sysdata.begincolor.w;
    consts.alpha.endpt = sysdata.endcolor.w;
    consts.alpha.variance = sysdata.colorvar.w;

    const C3Vector forcescale = effect.ForceScale() * anim.dirforcescale.GetValue();
    consts.force = sysdata.force.param;
    consts.force.x.beginpt *= forcescale.x;
    consts.force.x.endpt *= forcescale.x;
    consts.force.x.variance *= forcescale.x;
    consts.force.y.beginpt *= forcescale.y;
    consts.force.y.endpt *= forcescale.y;
    consts.force.y.variance *= forcescale.y;
    consts.force.z.beginpt *= forcescale.z;
    consts.force.z.endpt *= forcescale.z;
    consts.force.z.variance *= forcescale.z;
    const float dragscale = anim.dragscale.GetValue();
    consts.drag = sysdata.drag.param;
    consts.drag.beginpt *= dragscale;
    consts.drag.endpt *= dragscale;
    consts.drag.variance *= dragscale;
    consts.noisespeed = sysdata.noisespeed.param;
    consts.noiseamt = sysdata.noiseamt.param;
    consts.noisefrequency = anim.noisefreq.GetValue();
    consts.noiseamplitude = anim.noiseamp.GetValue();
    consts.noiseoffset = anim.noiseoffs.GetValue();
    consts.noiseoffsetvar = sysdata.noiseoffsvar;
    consts.deathchance = sysdata.collisiondeathpct;
    consts.depththreshold = sysdata.collisiondepththresh;

    C34Matrix locforcexform;
    float locforcescale = 1.0f;
    if (psystem.IsLocalSpace()) {
        locforcexform.Identity();
    } else {
        effect.Transform().ToMatrix(locforcexform);
        locforcescale = CMath::Max(effect.Transform().S().x, CMath::Max(effect.Transform().S().y, effect.Transform().S().z));
    }
    for (unsigned __int64 i = 0; i < 5; ++i) {
        SGGPUPSysForce force = anim.localforces[i].GetValue();
        force.pos = force.pos * locforcexform;
        force.endpos = force.endpos * locforcexform;
        force.radius *= locforcescale;
        force.killradius *= locforcescale;
        force.magnitude = force.magnitude * locforcescale * effect.LocalForceScale();
        consts.locforces[i] = force;
    }
    consts.gforcemagscale = 0;
    if (!psystem.IsLocalSpace())
        consts.gforcemagscale = CHalf(sysdata.gforcemagscale).Raw();
    consts.gforcemask = 0;
    if (sysdata.gforcefilter != (unsigned int)-1)
        consts.gforcemask = (unsigned short)(1 << sysdata.gforcefilter);

    consts.randseed = randseed + (unsigned int)psystem.ConstantsID();
    if (sysdata.emittershape == SGGPUPSystemData::eTextureEmitter && !psystem.EmitterTexture())
        consts.emittershape = SGGPUPSystemData::eBoxEmitter;
    else
        consts.emittershape = sysdata.emittershape;
    consts.emittertexmul = sysdata.emittertexmul;
    consts.emittertexadd = sysdata.emittertexadd;
    consts.pos = emitdata.pos;
    consts.lastpos = emitdata.lastpos;
    consts.basisx = emitdata.basisx;
    consts.lastbasisx = emitdata.lastbasisx;
    consts.basisz = emitdata.basisz;
    consts.lastbasisz = emitdata.lastbasisz;
    consts.emittervel = emitdata.emittervel;
    consts.initveldir = emitdata.ivelocity.dir;
    consts.initspeed = emitdata.ivelocity.speed;
    consts.initspeedvar = emitdata.ivelocity.speedvar;
    consts.velocityinherit = sysdata.velocityinherit;
    consts.velocityinheritvar = sysdata.velocityinheritvar;
    consts.minangle = emitdata.ivelocity.anglevar.minangle;
    consts.maxangle = emitdata.ivelocity.anglevar.maxangle;
    consts.emitouterrad = emitdata.emitouterrad;
    consts.emitinnerrad = emitdata.emitinnerrad;
    consts.emitoffs = emitdata.emitoffs;
    consts.lastemitoffs = emitdata.lastemitoffs;
    consts.emissionuniformity = sysdata.emissionuniformity;
    consts.particlelife = anim.particlelife.GetValue() * effect.ParticleLifeScale();
    consts.particlelifevariance = sysdata.particlelifevar * effect.ParticleLifeScale();
    consts.bounciness = sysdata.bounciness;
    consts.bouncinessvariance = sysdata.bouncinessvar;
    consts.colortint = C4Vector(anim.colortint.GetValue(), anim.alphatint.GetValue()) * effect.ColorScale();
    consts.initcolor = effect.SpawnColor();
    consts.lightgroup = sysdata.lightgroup;
    if (consts.lightgroup == 0)
        consts.lightgroup = 1;
    if (psystem.ParticleType() == CGGPUPSystem::eBillboardSprites)
        consts.minpixelsize = sysdata.billboard.minpixelsize;
    else
        consts.minpixelsize = sysdata.psprite.minpixelsize;
    consts.irradsampleoffs = emitdata.irradsampleoffs;

    if (sysdata.rendermode == SGGPUPSystemData::ePointSprites) {
        const SGGPUPSystemData::SPointSpriteOpts &opts = sysdata.psprite;
        consts.maxworldspacesz = opts.maxworldsize;
        consts.velocitystretchscale = opts.velstretchscale;
        consts.filterconst = opts.filterconst;
    } else if (sysdata.rendermode == SGGPUPSystemData::eInstancedMesh) {
        const SGGPUPSystemData::SMeshOpts &opts = sysdata.mesh;
        C3Vector rotaxis = anim.meshrotaxis.GetValue();
        rotaxis.y += 1.1920929e-07f;
        rotaxis.Normalize();
        consts.rotaxis = rotaxis;
        consts.rotaxisvar = anim.meshaxisvar.GetValue() * 0.0174532924f;
        consts.angleminmax = anim.meshangle.GetValue().minangle;
        const SGGPUPSysAngleVar angle = anim.meshangle.GetValue();
        consts.angleminmax.x = angle.minangle * 0.0174532924f;
        consts.angleminmax.y = angle.maxangle * 0.0174532924f;
        consts.spin = opts.spinamt * 0.0174532924f;
        consts.spinvar = opts.spinvar * 0.0174532924f;
        consts.spindamp = opts.spindamp.param;
        consts.scale = opts.scale.param;
        consts.systemscale = anim.meshsysscale.GetValue() * emitdata.particlescale * effect.ParticleScale();
        consts.billboardmode_rotationaxis = opts.meshfacing << 16;
        consts.firstfbpagemax_min = (opts.initmeshmax << 16) | opts.initmeshmin;
        consts.flipbookspeed = opts.sequencespeed;
        consts.flipbookspeedvar = opts.sequencespeedvar;
        consts.numflipbooks_numshapeverts = opts.nummeshes << 16;
    } else if (sysdata.rendermode == SGGPUPSystemData::eRibbon) {
        const SGGPUPSystemData::SRibbonOpts &opts = sysdata.ribbon;
        consts.scale = opts.width.param;
        consts.systemscale = C3Vector(anim.ribbonsysscale.GetValue() * emitdata.particlescale) * effect.ParticleScale();
        consts.normcurvature = opts.curvature;
        float fadeend = CMath::Cos(opts.edgefadeend * 0.0174532924f);
        float fadestart = CMath::Max(CMath::Cos(opts.edgefadestart * 0.0174532924f), fadeend);
        if (CMath::FuzzyCmpEQ(fadestart, fadeend, 4.76837158e-07f))
            consts.edgefadeslope = 10000.0f;
        else
            consts.edgefadeslope = 1.0f / (fadestart - fadeend);
        consts.edgefadeoffs = -fadeend * consts.edgefadeslope;
        fadestart = opts.farfadestart;
        fadeend = CMath::Max(opts.farfadeend, fadestart);
        if (CMath::FuzzyCmpEQ(fadestart, fadeend, 4.76837158e-07f))
            consts.distfadeslope = -10000.0f;
        else
            consts.distfadeslope = 1.0f / (fadestart - fadeend);
        consts.distfadeamt = opts.farfadeamt;
        consts.distfadeoffs = -fadeend * consts.distfadeslope;
        fadeend = opts.nearfadeend;
        fadestart = CMath::Max(opts.nearfadestart, fadeend);
        if (CMath::FuzzyCmpEQ(fadestart, fadeend, 4.76837158e-07f))
            consts.nearfadeslope = 10000.0f;
        else
            consts.nearfadeslope = 1.0f / (fadestart - fadeend);
        consts.nearfadeoffs = -fadestart * consts.nearfadeslope;
        consts.nearfadeamt = opts.nearfadeamt;
        consts.diffusemapmul = opts.diffusemul;
        consts.diffusemapadd = opts.diffuseadd;
        consts.texboundoffs = anim.ribbontexoffs.GetValue();
        consts.texboundscale = anim.ribbontexscale.GetValue();
    } else if (sysdata.rendermode == SGGPUPSystemData::eBillboardSprites) {
        const SGGPUPSystemData::SBillboardOpts &opts = sysdata.billboard;
        consts.billboardmode_rotationaxis = (opts.billboardmode << 16) | opts.axis;
        float fadestart = opts.distfadestart;
        float fadeend = CMath::Max(opts.distfadeend, fadestart);
        if (CMath::FuzzyCmpEQ(fadestart, fadeend, 4.76837158e-07f))
            consts.distfadeslope = -10000.0f;
        else
            consts.distfadeslope = 1.0f / (fadestart - fadeend);
        consts.distfadeamt = opts.distfadeamount;
        consts.distfadeoffs = -fadeend * consts.distfadeslope;
        fadeend = opts.nearfadeend;
        fadestart = CMath::Max(opts.nearfadestart, fadeend);
        if (CMath::FuzzyCmpEQ(fadestart, fadeend, 4.76837158e-07f))
            consts.nearfadeslope = 10000.0f;
        else
            consts.nearfadeslope = 1.0f / (fadestart - fadeend);
        consts.nearfadeoffs = -fadestart * consts.nearfadeslope;
        consts.nearfadeamt = opts.nearfadeamount;
        fadeend = CMath::Cos(opts.edgefadeend * 0.0174532924f);
        fadestart = CMath::Max(CMath::Cos(opts.edgefadestart * 0.0174532924f), fadeend);
        if (CMath::FuzzyCmpEQ(fadestart, fadeend, 4.76837158e-07f))
            consts.edgefadeslope = 10000.0f;
        else
            consts.edgefadeslope = 1.0f / (fadestart - fadeend);
        consts.edgefadeoffs = -fadeend * consts.edgefadeslope;
        consts.spritesize = opts.size.param;
        consts.scale = opts.scale.param;
        consts.systemscale = C3Vector(anim.bspritesysscale.GetValue() * emitdata.particlescale) * effect.ParticleScale();
        consts.pivotpoint = C3Vector(opts.pivotpt);
        consts.bspritevelstretch = opts.velstretchscale;
        const SGGPUPSysAngleVar spriteangle = anim.spriteangle.GetValue();
        consts.angleminmax.x = spriteangle.minangle * 0.0174532924f;
        consts.angleminmax.y = spriteangle.maxangle * 0.0174532924f;
        consts.spin = opts.spin * 0.0174532924f;
        consts.spinvar = opts.spinvar * 0.0174532924f;
        consts.spindamp = opts.spindamp.param;
        consts.texboundscale.x = opts.texright - opts.texleft;
        consts.texboundscale.y = opts.texbtm - opts.textop;
        consts.texboundoffs.x = opts.texleft;
        consts.texboundoffs.y = opts.textop;
        consts.spriteuvscale = opts.texscale.param;
        consts.spriteuvoffs = opts.texoffs.param;
        consts.spriteuvrot.beginpt = opts.texrot.param.beginpt * 0.0174532924f;
        consts.spriteuvrot.endpt = opts.texrot.param.endpt * 0.0174532924f;
        consts.spriteuvrot.variance = opts.texrot.param.variance * 0.0174532924f;
        consts.flowmapscale = opts.flowmapscale.param;
        consts.flowmapoffs = opts.flowmapoffs.param;
        consts.flowmaprot.beginpt = opts.flowmaprot.param.beginpt * 0.0174532924f;
        consts.flowmaprot.endpt = opts.flowmaprot.param.endpt * 0.0174532924f;
        consts.flowmaprot.variance = opts.flowmaprot.param.variance * 0.0174532924f;
        consts.flowmapintensity = opts.flowmapintensity.param;
        const float flowmapintensityscale = anim.flowmapintensity.GetValue();
        consts.flowmapintensity.beginpt *= flowmapintensityscale;
        consts.flowmapintensity.endpt *= flowmapintensityscale;
        consts.flowmapintensity.variance *= flowmapintensityscale;
        consts.flipbookrows_cols = (opts.fbrows << 16) | opts.fbcols;
        const unsigned int shapeverts = gDisableOptimizedGeom ? 4 : opts.numshapeverts;
        consts.numflipbooks_numshapeverts = (opts.numfbs << 16) | shapeverts;
        consts.firstfbpagemax_min = (opts.initfbpagemax << 16) | opts.initfbpagemin;
        consts.flipbookspeed = opts.fbspeed;
        consts.flipbookspeedvar = opts.fbspeedvar;
        consts.softscale = opts.softscale == 0.0f ? 0.0f : 1.0f / opts.softscale;
        consts.normcurvature = opts.normalcurvature;
        consts.normintensity = opts.normalintensity.param;
        consts.roughness = opts.roughness;
        consts.glossiness = opts.glossiness;
        consts.specintensity = opts.specintensity.param;
        consts.emissiveintensity = opts.emissiveintensity.param;
        consts.targettessres = opts.targettessres;
        consts.maxtessf = opts.maxtessf;
        consts.diffusemapmul = opts.diffusemul;
        consts.diffusemapadd = opts.diffuseadd;
        consts.normalmapmul = opts.normalmul;
        consts.normalmapadd = opts.normaladd;
        consts.specularmapmul = opts.specmul;
        consts.specularmapadd = opts.specadd;
        consts.emissivemapmul = opts.emissivemul;
        consts.emissivemapadd = opts.emissiveadd;
        consts.flowmapmul = opts.flowmapmul;
        consts.flowmapadd = opts.flowmapadd;
        consts.specularmapmul *= opts.spectint;
        consts.specularmapadd *= opts.spectint;
        consts.emissivemapmul *= opts.emissivecolor;
        consts.emissivemapadd *= opts.emissivecolor;
    }
}
}

namespace NRadEngine {
static unsigned int CalcNumMergeSortPasses(unsigned int numthreadgroups)
{
    return numthreadgroups <= 1 ? 1 : LastBitSet(numthreadgroups - 1) + 2;
}
}

namespace NRadEngine {
static void SortParticleSystems(const CTable<CGGPUPSystem *> &systems, CSimpleTable<CTable<CGGPUPSystem *> > &tblout, unsigned int &numhires, unsigned int &numlowres) {
    numhires = 0;
    numlowres = 0;
    const unsigned __int64 numsystems = systems.Used();
    if (numsystems == 0)
        return;

    struct SSortData {
        unsigned int idx : 31;
        unsigned int lowres : 1;
        float camdist;
    };
    CThreadData<CStackAllocator, 0> stackalloc;
    SSortData *sortslots = RAD_NEW_ARRAY_IN_(*stackalloc, SSortData, numsystems * 2);
    SSortData *tempslots = sortslots + numsystems;
    for (unsigned int sysidx = 0; sysidx < (unsigned int)numsystems; ++sysidx) {
        SSortData &slot = sortslots[sysidx];
        slot.idx = sysidx;
        slot.lowres = systems[sysidx]->SystemData().flags.True(0x40);
        if (slot.lowres)
            ++numlowres;
    }
    numhires = (unsigned int)numsystems - numlowres;

    const CGlobal<CGRenderer> renderer(0);
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
        const C44Matrix &viewinv = renderer->GetViewInv(vpidx, eRenderViewMono);
        const C3Vector &eyepos = viewinv.Row3AsVec3();
        const C3Vector &viewdir = viewinv.Row2AsVec3();
        for (unsigned __int64 i = 0; i < numsystems; ++i) {
            SSortData &slot = sortslots[i];
            const C3Vector &pos = systems[slot.idx]->EmissionData().sortpos;
            const SGGPUPSystemData &sysdata = systems[slot.idx]->SystemData();
            slot.camdist = viewdir.Dot(pos - eyepos) + sysdata.sortdepthbias;
        }
        StableSort(sortslots, tempslots, numsystems, [](const SSortData &a, const SSortData &b) -> int {
            if (a.lowres != b.lowres)
                return a.lowres ? -1 : 1;
            else if (a.camdist != b.camdist)
                return a.camdist > b.camdist ? -1 : 1;
            return 0;
        });
        CTable<CGGPUPSystem *> &tblsorted = tblout[vpidx];
        tblsorted.Grow((CGGPUPSystem *const *)NULL, numsystems);
        for (unsigned __int64 i = 0; i < numsystems; ++i)
            tblsorted[i] = systems[sortslots[i].idx];
    }
    RAD_DELETE_ARRAY_IN_(*stackalloc, sortslots);
}
}

namespace NRadEngine {

void CGGPUParticleConstantState::Initialize(unsigned int maxsystems_, unsigned int maxparticles)
{
    maxsystems = maxsystems_;
    nextguid = 0;
    SGStructuredBufferInit init(NULL, sizeof(SGGPUPSystemConstants), maxsystems, 1, 0, 0, 0, 0, "GPU particle system constants buffer");
    sbconstants.Initialize(init, CMemoryContext::GpuStack());
    psysconstants.InitConstruct(maxsystems, 0, CMemoryContext::CurrentPtr());
    psysconstantstate.InitConstruct(maxsystems, 0, CMemoryContext::CurrentPtr());
    freeconstants.Init(maxsystems, NULL);
    freeblocklists.Init(CalcNumBlocks((unsigned int)((float)maxparticles * 2.0f)), NULL);
}
}

namespace NRadEngine {
void CGGPUParticleConstantState::Shutdown()
{
    if (maxsystems == 0)
        return;
    sbconstants.Shutdown();
    psysconstants.Reset(0);
    psysconstantstate.Reset(0);
    freeconstants.Reset();
    freeblocklists.Reset();
}
}

namespace NRadEngine {
unsigned __int64 CGGPUParticleConstantState::AddOrUpdateSystem(CGGPUPSystem &psystem, unsigned int randseed)
{
    unsigned __int64 constantsid = psystem.ConstantsID();
    unsigned int idx = (unsigned int)-1;
    const CSymbol64 effectname = psystem.Parent().AssetID();
    const CSymbol64 sysname = psystem.SystemData().name;
    unsigned int blocklistidx = (unsigned int)-1;
    unsigned int newsystem = 0;
    unsigned int maxusedblocks = CalcNumBlocks(psystem.MaxEffectiveParticles());
    maxusedblocks = CMath::Min(maxusedblocks, (unsigned int)freeblocklists.MaxCount());
    if (ConstantsIDValid(constantsid)) {
        idx = (unsigned int)constantsid;
        blocklistidx = psysconstants[idx].blocklistidx;
        const unsigned int lastmaxusedblocks = psysconstants[idx].maxusedblocks_maxemitters >> 16;
        if (maxusedblocks == 0 || maxusedblocks > lastmaxusedblocks) {
            idx = (unsigned int)-1;
            blocklistidx = (unsigned int)-1;
            psystem.SetConstantsID((unsigned __int64)-1);
        } else {
            maxusedblocks = lastmaxusedblocks;
        }
    }
    if (idx == (unsigned int)-1) {
        if (maxusedblocks == 0)
            return (unsigned __int64)-1;
        if (maxusedblocks > 0 && freeconstants.AllocID(idx) && !freeblocklists.AllocRange(blocklistidx, maxusedblocks)) {
            freeconstants.FreeID(idx);
            idx = (unsigned int)-1;
        }
        if (idx == (unsigned int)-1 || blocklistidx == (unsigned int)-1) {
            if (logdelay == 0) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Failed to allocate buffer resources for a GPU particle system - %s|%s will not be rendered.", effectname.String(), sysname.String()); } while (0);
                logdelay = 5;
            }
            return (unsigned __int64)-1;
        }
        if (newcount >= CGRenderConfig::ParticleConfig().maxnewsystemsperframe) {
            if (logdelay == 0) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Adding too many new GPU particle systems in a frame - %s|%s will not be rendered.", effectname.String(), sysname.String()); } while (0);
                logdelay = 5;
            }
            freeblocklists.FreeRange(blocklistidx, maxusedblocks);
            freeconstants.FreeID(idx);
            return (unsigned __int64)-1;
        }
        ++newcount;
        constantsid = ((unsigned __int64)nextguid << 32) | idx;
        ++nextguid;
        psystem.SetConstantsID(constantsid);
        newsystem = 1;
    }
    UpdateConstants(psysconstants[idx], psystem, blocklistidx, maxusedblocks, randseed);
    SState &state = psysconstantstate[idx];
    const SGGPUPSystemData &sysdata = psystem.SystemData();
    float mintime = CMath::Max(sysdata.animdata.particlelife.baseval, sysdata.animdata.particlelife.offsetval);
    mintime += CMath::Abs(sysdata.particlelifevar) + 0.266400009f;
    state.effectname = effectname;
    state.systemname = sysname;
    state.flags.Set(1);
    state.flags.SetTo(2, newsystem);
    state.flags.SetTo(4, psystem.Parent().SceneInstance());
    state.timer = CMath::Max(state.timer, mintime);
    state.guid = constantsid;
    return constantsid;
}
}

namespace NRadEngine {
unsigned int CGGPUParticleConstantState::ConstantsIDValid(unsigned __int64 id) const
{
    if (id == (unsigned __int64)-1)
        return 0;
    const unsigned __int64 index = id & 0xffffffff;
    if (index >= psysconstantstate.Used())
        return 0;
    return psysconstantstate[index].guid == id;
}
}

namespace NRadEngine {
unsigned int CGGPUParticleConstantState::CheckForSystemInit(unsigned __int64 id)
{
    if (id == (unsigned __int64)-1)
        return 0;
    const unsigned __int64 index = id & 0xffffffff;
    if (index >= psysconstantstate.Used())
        return 0;
    SState &state = psysconstantstate[index];
    if (state.guid != id)
        return 0;
    const unsigned int needsinit = state.flags.True(2);
    state.flags.Clear(2);
    return needsinit;
}
}

namespace NRadEngine {
void CGGPUParticleConstantState::KillParticles(unsigned __int64 id, unsigned int kill)
{
    if (!ConstantsIDValid(id))
        return;
    SGGPUPSystemConstants &constants = psysconstants[id & 0xffffffff];
    constants.flags.SetTo(0x200, kill);
}
}

namespace NRadEngine {
void CGGPUParticleConstantState::Update(float elapsedtime)
{
    if (logdelay > 0)
        --logdelay;
    newcount = 0;
    const unsigned int lastused = (unsigned int)LastUsed();
    if (lastused == (unsigned int)-1)
        return;
    for (unsigned int i = 0; i <= lastused; ++i) {
        SState &state = psysconstantstate[i];
        psysconstants[i].emitcount = 0;
        if (state.flags.False(1))
            continue;
        state.timer -= elapsedtime;
        if (state.timer <= 0.0f) {
            state.flags.SetFlags(0);
            state.timer = 0.0f;
            state.guid = (unsigned __int64)-1;
            freeconstants.FreeID(i);
            SGGPUPSystemConstants &constants = psysconstants[i];
            freeblocklists.FreeRange(constants.blocklistidx, constants.maxusedblocks_maxemitters >> 16);
            constants.blocklistidx = 0xffffffff;
        }
    }
}
}

namespace NRadEngine {
void CGGPUParticleConstantState::UploadToGPU()
{
    const unsigned __int64 lastused = LastUsed();
    if (lastused == 0xffffffff)
        return;
    const unsigned __int64 count = (lastused / 32 + 1) * 32;
    void *gpumem = sbconstants.Map();
    const unsigned __int64 size = count * sizeof(SGGPUPSystemConstants);
    CMemory::Copy(gpumem, &psysconstants[0], size);
    sbconstants.Unmap();
}
}

namespace NRadEngine {
void CGGPUParticleConstantState::ClearKillFlags()
{
    const unsigned __int64 lastused = LastUsed();
    if (lastused == 0xffffffff)
        return;
    for (unsigned __int64 i = 0; i <= lastused; ++i)
        psysconstants[i].flags.Clear(0x200);
}
}

namespace NRadEngine {
unsigned __int64 CGGPUParticleConstantState::LastUsed() const
{
    unsigned int index = 0xffffffff;
    if (!freeconstants.GetLastUsed(index))
        return (unsigned __int64)-1;
    return index;
}
}

namespace NRadEngine {
unsigned __int64 CGGPUParticleConstantState::MaxCount() const { return maxsystems; }
}

namespace NRadEngine {
unsigned int CGGPUPSystemRenderer::IsRenderDisabled() const
{
    unsigned int debugdisabled = 0;
#ifndef GoldMaster_
    const CGlobal<CGDebugRenderOptions> debugoptions(0);
    debugdisabled = debugoptions->DisableGPUParticles();
#endif
    return disabled || debugdisabled;
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::InitParticleType(SParticleType &ptype, unsigned int maxparticles, unsigned int maxsystems, unsigned int numquantizers, CAllocator &allocator, const char *typestr)
{
    const unsigned int numblocks = CalcNumBlocks(maxparticles);
    maxparticles = numblocks * 32;
    ptype.maxparticles = maxparticles;
    ptype.numquantizers = numquantizers;
    const SGStructuredBufferInit pbuffinit(NULL, 0x44, maxparticles, 0, 1, 0, 0, 0, MakeTStrPrintF<512>("GPU particle buffer (%s)", typestr).Ascii());
    ptype.pbuffer.Initialize(pbuffinit, allocator);
    const SGStructuredBufferInit blockheaderinit(NULL, 8, numblocks, 0, 1, 0, 0, 0, "GPU particle block header buffer");
    ptype.blockheaderbuff.Initialize(blockheaderinit, allocator);
    const SGStructuredBufferInit freelistinit(NULL, 4, numblocks, 0, 1, 0, 1, 0, "GPU particle block freelist buffer");
    ptype.freeblockbuff.Initialize(freelistinit, allocator);
    const SGStructuredBufferInit usedlistinit(NULL, 4, numblocks, 0, 1, 1, 0, 0, "GPU particle block usedlist buffer");
    ptype.usedblockbuff.Initialize(usedlistinit, allocator);
    SGTypedBufferInit blocklistinit;
    blocklistinit.numelements = CalcNumBlocks((unsigned int)((float)maxparticles * 2.0f));
    blocklistinit.format = eR32eUINT;
    blocklistinit.computetarget = 1;
    blocklistinit.name = "GPU particle system block list buffer";
    ptype.blocklistbuff.Initialize(blocklistinit, allocator);
    SGTypedBufferInit pcountinit;
    pcountinit.numelements = maxsystems;
    pcountinit.format = eR32eUINT;
    pcountinit.computetarget = 1;
    pcountinit.name = "GPU particle system count buffer";
    ptype.pcountbuff.Initialize(pcountinit, allocator);
    pcountinit.name = "GPU particle system count copy buffer";
    ptype.pcountcopybuff.Initialize(pcountinit, allocator);
    const SGStructuredBufferInit subeminit(NULL, 0x8c, 0x400, 0, 1, 0, 0, 0, "GPU particle sub-emitter buffer");
    ptype.subemitterbuff.Initialize(subeminit, allocator);
    ptype.constants.Initialize(maxsystems, maxparticles);
    const SGDispatchIndirectInit updateargsinit;
    ptype.updateargs = CGSurfaceManager::CreateDispatchIndirectArgs(0, 0, allocator, &updateargsinit, 1, "GPU particle update args");
    unsigned __int64 memsize = 0;
    const unsigned __int64 width = 32;
    const unsigned int height = ptype.numquantizers;
    const ETextureFormat format = eR8eUNORM;
    CGSurfaceManager::CreateTexture2D(ptype.quantizertexture, width, height, memsize, format, 1, 0, 0, 0, maxsystems, 0, 0, (EMSAAMode)0, eEQAASamples1x, 0, allocator, NULL, "Particle Quantizer Texture");
    ptype.stagingtextures.Initialize(config.maxnewsystemsperframe, width, height, format, allocator);
    ptype.enabled = 0;
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::CreateArgsBufferOut(SArgsBufferOut &out, CAllocator &allocator, unsigned int draw, const char *name) {
    if (draw) {
        SGDrawIndirectInit init;
        out.args = CGSurfaceManager::CreateDrawIndirectArgs(0, 1, allocator, &init, 1, name);
    } else {
        SGDispatchIndirectInit init;
        out.args = CGSurfaceManager::CreateDispatchIndirectArgs(0, 1, allocator, &init, 1, name);
    }
    out.output = CGSurfaceManager::CreateBufferOutputFromIndirectArgs(out.args);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::DestroyArgsBufferOut(SArgsBufferOut &out) {
    CGSurfaceManager::DestroyIndirectArgs(out.args);
    CGSurfaceManager::DestroyBufferOutput(out.output);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::MapPSInputSemantics(const CMemBlock **pssemantics, const CMemBlock **vssemantics) {
    pssemantics[0] = vssemantics[0];
    pssemantics[1] = vssemantics[1];
    pssemantics[2] = vssemantics[2];
    pssemantics[3] = vssemantics[1];
    pssemantics[4] = vssemantics[2];
    pssemantics[5] = vssemantics[3];
    pssemantics[6] = vssemantics[4];
    pssemantics[7] = vssemantics[3];
    pssemantics[8] = vssemantics[4];
    pssemantics[9] = vssemantics[7];
}
}
namespace NRadEngine {
void CGGPUPSystemRenderer::DestroyShaders(CGStandaloneShader<SGComputeShader> *shaders, unsigned int count) {
    for (unsigned int i = 0; i < count; ++i)
        shaders[i].Shutdown();
}
}
namespace NRadEngine {
void CGGPUPSystemRenderer::DestroyShaders(CGStandaloneShader<SGVertexShader> *shaders, unsigned int count) {
    for (unsigned int i = 0; i < count; ++i)
        shaders[i].Shutdown();
}
}
namespace NRadEngine {
void CGGPUPSystemRenderer::DestroyShaders(CGStandaloneShader<SGHullShader> *shaders, unsigned int count) {
    for (unsigned int i = 0; i < count; ++i)
        shaders[i].Shutdown();
}
}
namespace NRadEngine {
void CGGPUPSystemRenderer::DestroyShaders(CGStandaloneShader<SGDomainShader> *shaders, unsigned int count) {
    for (unsigned int i = 0; i < count; ++i)
        shaders[i].Shutdown();
}
}
namespace NRadEngine {
void CGGPUPSystemRenderer::DestroyShaders(CGStandaloneShader<SGPixelShader> *shaders, unsigned int count) {
    for (unsigned int i = 0; i < count; ++i)
        shaders[i].Shutdown();
}
}

namespace NRadEngine {
unsigned int GetNumInstanceVisBuffers();
unsigned int GetInstanceVisIndexMain(unsigned __int64);

unsigned int CGGPUPSystemRenderer::InitMeshSortTable(CSimpleTable<SMergeSortSlot> &sortslots, const CTable<CGGPUPSystem *> &systems)
{
    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int numcountspersystem = numvisbuffers * 10;
    sortslots.Init(systems.Used() * 10 * numviewports, 0, CThreadData<CStackAllocator, 0>::Instance());

    unsigned int indexoffs = 0;
    unsigned int maxsortpasses = 0;
    for (CGGPUPSystem *sys : systems) {
        const SGGPUPSystemData::SMeshOpts &meshdata = sys->SystemData().mesh;
        unsigned int maxinstances = CalcNumBlocks(sys->MaxEffectiveParticles()) * 32;
        unsigned int numthreadgroups = (maxinstances - 1) / 512 + 1;
        unsigned int numsortpasses = CalcNumMergeSortPasses(numthreadgroups);
        const unsigned int constantsid = (unsigned int)sys->ConstantsID();
        for (unsigned __int64 instidx = 0; instidx < meshdata.nummeshes; ++instidx) {
            if (sys->IsInstanceTransparent(instidx)) {
                for (unsigned int view = 0; view < numviewports; ++view) {
                    sortslots.Grow();
                    SMergeSortSlot &newslot = sortslots.GetLast();
                    const unsigned int visidx = GetInstanceVisIndexMain(view);
                    newslot.indexoffset = indexoffs + visidx * maxinstances;
                    newslot.countidx = (unsigned int)instidx * numvisbuffers + (visidx + constantsid * numcountspersystem);
                    newslot.threadgroups = numthreadgroups;
                    newslot.numsortpasses = numsortpasses;
                    newslot.descending = meshdata.sortorder == 1 ? 1 : 0;
                    maxsortpasses = CMath::Max(maxsortpasses, numsortpasses);
                }
            }
            indexoffs += maxinstances * numvisbuffers;
        }
    }
    return maxsortpasses;
}
}

namespace NRadEngine {
unsigned int CGGPUPSystemRenderer::InitRibbonSortTable(CSimpleTable<SMergeSortSlot> &sortslots, const CTable<CGGPUPSystem *> &instances)
{
    CStackAllocator *stackallocator = CThreadData<CStackAllocator, 0>::Instance();
    sortslots.Init(instances.Used(), 0, stackallocator);

    unsigned int indexoffset = 0;
    unsigned int maxsortpasses = 0;
    for (const CGGPUPSystem *sys : instances) {
        const unsigned int numindices = CalcNumBlocks(sys->MaxEffectiveParticles()) * 32;
        SMergeSortSlot slot;
        slot.countidx = (unsigned int)sys->ConstantsID();
        slot.threadgroups = (numindices - 1) / 512 + 1;
        slot.numsortpasses = CalcNumMergeSortPasses(slot.threadgroups) | 1;
        slot.indexoffset = indexoffset;
        slot.descending = 1;
        sortslots.Grow(slot);
        indexoffset += numindices;
        maxsortpasses = CMath::Max(slot.numsortpasses, maxsortpasses);
    }
    return maxsortpasses;
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeSimulation()
{
    if (IsRenderDisabled())
        return;

    ++updatefenceval;
    if (updatefenceval > 2)
        CGRawInterface::WaitFenceCPU(updatefence, updatefenceval - 2);
    CGRawInterface::BeginComputeContext(cctxt);
    CGS::PushMarker(cctxt, "GPU Particles - Simulation");
    CGRawInterface::WaitFenceGPU(cctxt, updatefence, updatefenceval - 1);
    if (clearbuffers)
        ComputeClearBuffers();

    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        for (unsigned int j = 0; j < ptype.instances.Used(); ++j) {
            CGGPUPSystem &sys = *ptype.instances[j];
            if (ptype.constants.CheckForSystemInit(sys.ConstantsID()))
                CopyQuantizerData(sys, ptype);
        }
    }

    const unsigned int needstranslate = particleoffset.x != 0.0f && particleoffset.y != 0.0f && particleoffset.z != 0.0f ? 1 : 0;
    if (!pause || clearbuffers || needstranslate) {
        CGRawInterface::WaitFenceGPU(cctxt, renderfence, renderfenceval);
        ComputeUpdateBlocks1();
        ComputeUpdateBlocks2();
        {
            SGBufferOutput buffers[2] = { globalforcegridbuff.BufferOutput(), globalforceidxbuff.BufferOutput() };
            CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, 2);
            ComputeBinParticleForces();
            ComputeUpdateBlockLists1();
            ComputeUpdateBlockLists2();
        }
        ComputeUpdate();
        particleoffset = C3Vector(0.0f);

        if (!pause) {
            SGBufferOutput buffers[15];
            unsigned int numbuffers = 0;
            for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
                SParticleType &ptype = ptypes[i];
                if (!ptype.enabled || !ptype.emitlist.Used())
                    continue;
                buffers[numbuffers++] = ptype.pbuffer.BufferOutput();
                buffers[numbuffers++] = ptype.pcountbuff.BufferOutput();
                buffers[numbuffers++] = ptype.blockheaderbuff.BufferOutput();
                if (i == CGGPUPSystem::eBillboardSprites)
                    buffers[numbuffers++] = bspritebuff.BufferOutput();
                if (i == CGGPUPSystem::eMesh)
                    buffers[numbuffers++] = meshpbuff.BufferOutput();
                if (i == CGGPUPSystem::eRibbon)
                    buffers[numbuffers++] = ribbonpbuff.BufferOutput();
            }
            if (numbuffers > 0) {
                CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, numbuffers);
                CGRawInterface::DisableAutoSync(cctxt);
                for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i)
                    ComputeEmission(ptypes[i]);
                ComputeEmissionBSprite();
                ComputeEmissionMesh();
                ComputeEmissionRibbons();
                CGRawInterface::EnableAutoSync(cctxt);
            }
        }
        if (!pause)
            ComputeSubEmission();

        {
            SGBufferOutput buffers[8];
            unsigned int numbuffers = 0;
            SGBufferOutput pbuffers[2];
            unsigned int numpbuffers = 0;
            for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
                SParticleType &ptype = ptypes[i];
                if (!ptype.enabled || !ptype.warmups.Used())
                    continue;
                buffers[numbuffers++] = ptype.pbuffer.BufferOutput();
                buffers[numbuffers++] = ptype.blockheaderbuff.BufferOutput();
                if (i == CGGPUPSystem::eBillboardSprites)
                    pbuffers[numpbuffers++] = bspritebuff.BufferOutput();
                else if (i == CGGPUPSystem::eMesh)
                    pbuffers[numpbuffers++] = meshpbuff.BufferOutput();
            }
            if (numbuffers > 0) {
                {
                    CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, numbuffers);
                    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i)
                        ComputeWarmUps(ptypes[i]);
                }
                CGComputeBarrierT<CGSComputeContext> barrier(cctxt, pbuffers, numpbuffers);
                ComputeWarmUpsBSprite();
                ComputeWarmUpsMesh();
            }
        }
        {
            SGBufferOutput buffers[6];
            unsigned int numbuffers = 0;
            if (ptypes[CGGPUPSystem::eBillboardSprites].enabled && ptypes[CGGPUPSystem::eBillboardSprites].instances.Used() > 0)
                buffers[numbuffers++] = bspritebuff.BufferOutput();
            if (ptypes[CGGPUPSystem::eMesh].enabled && ptypes[CGGPUPSystem::eMesh].instances.Used() > 0)
                buffers[numbuffers++] = meshpbuff.BufferOutput();
            if (ptypes[CGGPUPSystem::eRibbon].enabled && ptypes[CGGPUPSystem::eRibbon].instances.Used() > 0) {
                buffers[numbuffers++] = ribbonpbuff.BufferOutput();
                buffers[numbuffers++] = ribbonidxcountbuff.BufferOutput();
                buffers[numbuffers++] = ribbonidxbuffs[0].BufferOutput();
                buffers[numbuffers++] = ribbonsortkeybuffs[0].BufferOutput();
            }
            if (numbuffers > 0) {
                CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, numbuffers);
                SGBufferOutput argbuffers[3] = { bspriteargs[0].output, meshargs.output, bspriteargs[1].output };
                const unsigned int numargbuffers = bspriteargs[1].output.IsNull() ? 2 : 3;
                CGRawInterface::BeginIndirectComputeTargets(cctxt, argbuffers, numargbuffers);
                ComputeUpdateBillboardSprites();
                ComputeUpdateMeshParticles();
                ComputeUpdateRibbons();
                CGRawInterface::EndIndirectComputeTargets(cctxt, argbuffers, numargbuffers);
            }
        }
        ComputeUpdateRibbons2();
    }

    clearbuffers = 0;
    CGS::PopMarker(cctxt);
    CGRawInterface::SignalFence(cctxt, updatefence, updatefenceval);
    CGRawInterface::SubmitComputeContext(cctxt, CGS::eAsyncPipe);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeClearBuffers()
{
    SGComputeMarker marker(cctxt, "Clear Buffers");
    SGBufferOutput buffers[CGGPUPSystem::eNumParticleTypes * 2];
    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        buffers[i * 2 + 0] = ptypes[i].pcountbuff.BufferOutput();
        buffers[i * 2 + 1] = ptypes[i].blockheaderbuff.BufferOutput();
    }
    CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, CGGPUPSystem::eNumParticleTypes * 2);
    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        CGRawInterface::ClearBufferOutput(cctxt, ptype.pcountbuff.BufferOutput(), 0);
        const SGComputeShader &shader = GetComputeShader(0);
        CGRawInterface::SetComputeShader(cctxt, shader);
        const unsigned int numblocks = CalcNumBlocks(ptype.maxparticles);
        CGRawInterface::SetCSOutputBuffers(cctxt, ptype.blockheaderbuff.BufferOutput(), 0, 0);
        SUpdateBlockConstants consts;
        consts.k_numblocks = numblocks;
        consts.k_elapsedtime = 0.0f;
        updateblockcbuffer.MapAndSetData(consts);
        updateblockcbuffer.ConstantBufferBind(cctxt);
        const unsigned int tgcount = (numblocks - 1) / 32 + 1;
        CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
        CGRawInterface::UnbindCSOutputs(cctxt, 1);
    }
}
}

namespace NRadEngine {
static const char *const kParticleTypeNames[CGGPUPSystem::eNumParticleTypes] = {
    "Point Sprites", "Billboard Sprites", "Mesh Particles", "Ribbon Particles",
};
static const EAppendConsumeOffset kAppendConsumeOffsets[CGGPUPSystem::eNumParticleTypes] = {
    eAppendConsumeOffsetAsyncCS0, eAppendConsumeOffsetAsyncCS1, eAppendConsumeOffsetAsyncCS2, eAppendConsumeOffsetAsyncCS3 };

void CGGPUPSystemRenderer::ComputeUpdateBlocks1()
{
    unsigned int numbuffers = 0;
    SGBufferOutput buffers[CGGPUPSystem::eNumParticleTypes * 3];
    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        if (!ptype.enabled)
            continue;
        buffers[numbuffers++] = ptype.blockheaderbuff.BufferOutput();
        buffers[numbuffers++] = ptype.freeblockbuff.BufferOutput();
        buffers[numbuffers++] = ptype.usedblockbuff.BufferOutput();
    }
    CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, numbuffers);
    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        if (!ptype.enabled)
            continue;

        const SGComputeShader &shader = GetComputeShader(1);
        CGRawInterface::SetComputeShader(cctxt, shader);
        CGRawInterface::SetAppendConsumeOffset(cctxt, kAppendConsumeOffsets[i]);
        const unsigned int numblocks = CalcNumBlocks(ptype.maxparticles);
        CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), 0);
        CGRawInterface::SetCSOutputBuffers(cctxt, ptype.blockheaderbuff.BufferOutput(), ptype.freeblockbuff.BufferOutput(), ptype.usedblockbuff.BufferOutput(), 0, 1);
        SUpdateBlockConstants constants;
        constants.k_numblocks = numblocks;
        constants.k_elapsedtime = elapsedtime;
        updateblockcbuffer.MapAndSetData(constants);
        updateblockcbuffer.ConstantBufferBind(cctxt);
        const unsigned int tgcount = (numblocks - 1) / 32 + 1;
        CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
        CGRawInterface::UnbindCSOutputs(cctxt, 3);
    }
    CGRawInterface::SetAppendConsumeOffset(cctxt, eAppendConsumeOffsetAsyncCS0);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeUpdateBlocks2()
{
    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        if (!ptype.enabled)
            continue;
        CGRawInterface::SetAppendConsumeOffset(cctxt, kAppendConsumeOffsets[i]);
        CGRawInterface::StoreAppendBufferCount(cctxt, ptype.freeblockbuff.BufferOutput(), 1);
        CGRawInterface::StoreAppendBufferCount(cctxt, ptype.usedblockbuff.BufferOutput(), 2);
        CGRawInterface::CopyAppendBufferCount(cctxt, ptype.updateargs, ptype.usedblockbuff.BufferOutput(), 0, 2);
        CGRawInterface::SetAppendConsumeOffset(cctxt, eAppendConsumeOffsetAsyncCS0);
    }
}
}

namespace NRadEngine {

void CGGPUPSystemRenderer::ComputeUpdateBlockLists1()
{
    const unsigned int kBuffersPerType = 5;
    SGBufferOutput buffers[CGGPUPSystem::eNumParticleTypes * kBuffersPerType];
    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        buffers[i * kBuffersPerType + 0] = ptype.blocklistbuff.BufferOutput();
        buffers[i * kBuffersPerType + 1] = ptype.pcountbuff.BufferOutput();
        buffers[i * kBuffersPerType + 2] = ptype.blockheaderbuff.BufferOutput();
        buffers[i * kBuffersPerType + 3] = ptype.freeblockbuff.BufferOutput();
        buffers[i * kBuffersPerType + 4] = ptype.usedblockbuff.BufferOutput();
    }
    CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, CGGPUPSystem::eNumParticleTypes * kBuffersPerType);
    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        if (!ptype.enabled)
            continue;

        const unsigned __int64 lastusedsys = ptype.constants.LastUsed();
        const SGComputeShader &shader = GetComputeShader(2);
        CGRawInterface::SetComputeShader(cctxt, shader);
        CGRawInterface::SetAppendConsumeOffset(cctxt, kAppendConsumeOffsets[i]);
        CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), 0);
        CGRawInterface::SetCSOutputBuffers(cctxt, ptype.blocklistbuff.BufferOutput(), ptype.pcountbuff.BufferOutput(), ptype.blockheaderbuff.BufferOutput(),
                                           ptype.freeblockbuff.BufferOutput(), ptype.usedblockbuff.BufferOutput(), 0, 0);
        const unsigned int numgroups = (unsigned int)lastusedsys / 32 + 1;
        CGRawInterface::Dispatch(cctxt, numgroups, 1, 1);
        CGRawInterface::UnbindCSInputs(cctxt, 1);
        CGRawInterface::UnbindCSOutputs(cctxt, 5);
    }
    CGRawInterface::SetAppendConsumeOffset(cctxt, eAppendConsumeOffsetAsyncCS0);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeUpdateBlockLists2()
{
    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        if (!ptype.enabled)
            continue;
        CGRawInterface::SetAppendConsumeOffset(cctxt, kAppendConsumeOffsets[i]);
        CGRawInterface::CopyAppendBufferCount(cctxt, ptype.updateargs, ptype.usedblockbuff.BufferOutput(), 0, 4);
    }
    CGRawInterface::SetAppendConsumeOffset(cctxt, eAppendConsumeOffsetAsyncCS0);
}
}

namespace NRadEngine {
extern const CSymbol64 kLowResDepth0;
extern const CSymbol64 kLowResDepth1;
extern const float kParticleForceGridSize;
void CGGPUPSystemRenderer::ComputeUpdate()
{
    unsigned int numbuffers = 0;
    SGBufferOutput buffers[CGGPUPSystem::eNumParticleTypes];
    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        if (ptypes[i].enabled)
            buffers[numbuffers++] = ptypes[i].pbuffer.BufferOutput();
    }
    CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, numbuffers);

    const CGlobal<CGRenderTargetManager> rtmgr(0);
    const CSymbol64 lastlowresdepth = rtmgr->CurrentLowResDepthIndex() ? kLowResDepth1 : kLowResDepth0;
    const SGTexture *depth = rtmgr->FindTexture(lastlowresdepth);
    const CGlobal<CGRenderer> renderer(0);
    const SGPerViewUniforms &uniforms = renderer->GetViewUniforms(0).Uniforms();
    for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        if (!ptype.enabled)
            continue;

        CGRawInterface::SetComputeShader(cctxt, GetComputeShader(3));
        SUpdateConstants updateconstants;
        updateconstants.view = uniforms.k_view[0];
        updateconstants.viewproj = uniforms.k_view_proj[0];
        updateconstants.viewinv = uniforms.k_view_inverse[0];
        updateconstants.projinv = uniforms.k_proj_inverse[0];
        updateconstants.projectiona = uniforms.k_projection_a;
        updateconstants.projectionb = uniforms.k_projection_b;
        updateconstants.elapsedtime = elapsedtime;
        updateconstants.systemidx = 0xffffffff;
        updateconstants.warmupstepsize = 0;
        updateconstants.warmuptotal = 0;
        updateconstants.noiseoffset = leveloffset;
        updateconstants.particletranslation = particleoffset;
        updateconstants.numgforces = (unsigned int)forcebuffercount;
        updateconstants.forcegridpos = forcegridaabb.GetMin();
        updateconstants.forcegridsize = kParticleForceGridSize;
        CGRawInterface::SetCSSamplers(cctxt, CGRawInterface::PointWrapSampler(), CGRawInterface::LinearClampSampler(), 0);
        CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.usedblockbuff.BufferInput(), 0);
        CGRawInterface::SetCSInputBuffers(cctxt, globalforcebuff.BufferInput(), globalforceidxbuff.BufferInput(), globalforcegridbuff.BufferInput(), 3);
        CGRawInterface::SetCSInputTextures(cctxt, permtable.GetTexture(), *depth, ptype.quantizertexture.Texture(), 6);
        CGRawInterface::SetCSOutputBuffers(cctxt, ptype.pbuffer.BufferOutput(), 0, 0);
        updatecbuffer.MapAndSetData(updateconstants);
        updatecbuffer.ConstantBufferBind(cctxt);
        CGRawInterface::DispatchIndirect(cctxt, ptype.updateargs, 0);
        CGRawInterface::UnbindCSInputs(cctxt, 9);
        CGRawInterface::UnbindCSOutputs(cctxt, 1);

        if (!ptype.emitlist.Used() && !ptype.subemitlist.Used())
            continue;
        CGRawInterface::SetComputeShader(cctxt, GetComputeShader(43));
        CGRawInterface::SetCSInputBuffers(cctxt, ptype.pcountbuff.BufferInput(), 0);
        CGRawInterface::SetCSOutputBuffers(cctxt, ptype.pcountcopybuff.BufferOutput(), 0, 0);
        const unsigned int tgcount = CGRawInterface::DispatchSize(64, uint32_(ptype.constants.MaxCount()));
        CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
        CGRawInterface::UnbindCSInputs(cctxt, 1);
        CGRawInterface::UnbindCSOutputs(cctxt, 1);
    }
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeEmission(SParticleType &ptype)
{
    if (!ptype.enabled || !ptype.emitlist.Used())
        return;

    const SGComputeShader &shader = GetComputeShader(12);
    CGRawInterface::SetComputeShader(cctxt, shader);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.pcountcopybuff.BufferInput(), ptype.blocklistbuff.BufferInput(), 0);
    CGRawInterface::SetCSSamplers(cctxt, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetCSOutputBuffers(cctxt, ptype.pbuffer.BufferOutput(), ptype.pcountbuff.BufferOutput(), ptype.blockheaderbuff.BufferOutput(), 0, 0);
    const CGlobal<CGEngineResources> engineresources(0);
    const SGTexture defaulttexture = engineresources->Default2DTexture();
    for (unsigned __int64 i = 0; i < ptype.emitlist.Used(); ++i) {
        const CGGPUPSystem &sys = *ptype.emitlist[i];
        const unsigned int emitcount = sys.EmissionData().numparticles;
        SEmitConstants emitconsts;
        emitconsts.k_systemidx = (unsigned int)sys.ConstantsID();
        emitconsts.k_elapsedtime = elapsedtime;
        const SGTexture emittertexture = sys.EmitterTexture() ? *sys.EmitterTexture()->Texture() : defaulttexture;
        CGRawInterface::SetCSInputTextures(cctxt, emittertexture, 4);
        emitcbuffer.MapAndSetData(emitconsts);
        emitcbuffer.ConstantBufferBind(cctxt);
        const unsigned int numgroups = CalcNumBlocks(emitcount) + 1;
        CGRawInterface::Dispatch(cctxt, numgroups, 1, 1);
        randseed += emitcount;
    }
    CGRawInterface::UnbindCSInputs(cctxt, 5);
    CGRawInterface::UnbindCSOutputs(cctxt, 3);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeEmissionBSprite()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eBillboardSprites];
    if (!ptype.enabled || !ptype.emitlist.Used())
        return;

    SGComputeMarker marker(cctxt, "Compute BSprite Emission");
    const SGComputeShader &shader = GetComputeShader(14);
    CGRawInterface::SetComputeShader(cctxt, shader);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.blocklistbuff.BufferInput(), ptype.pcountcopybuff.BufferInput(),
                                      ptype.subemitterbuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(cctxt, bspritebuff.BufferOutput(), 0, 0);
    for (unsigned __int64 i = 0; i < ptype.emitlist.Used(); ++i) {
        const CGGPUPSystem &sys = *ptype.emitlist[i];
        const unsigned int emitcount = sys.EmissionData().numparticles;
        SEmitBSpriteConstants emitconsts;
        emitconsts.k_systemidx = (unsigned int)sys.ConstantsID();
        emitbspritecbuffer.MapAndSetData(emitconsts);
        emitbspritecbuffer.ConstantBufferBind(cctxt);
        const unsigned int numgroups = CalcNumBlocks(emitcount) + 1;
        CGRawInterface::Dispatch(cctxt, numgroups, 1, 1);
        randseed += emitcount;
    }
    CGRawInterface::UnbindCSInputs(cctxt, 3);
    CGRawInterface::UnbindCSOutputs(cctxt, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeEmissionMesh()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eMesh];
    if (!ptype.enabled || !ptype.emitlist.Used())
        return;

    SGComputeMarker marker(cctxt, "Compute Mesh Emission");
    const SGComputeShader &shader = GetComputeShader(16);
    CGRawInterface::SetComputeShader(cctxt, shader);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.blocklistbuff.BufferInput(), ptype.pcountcopybuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(cctxt, meshpbuff.BufferOutput(), 0, 0);
    for (unsigned __int64 i = 0; i < ptype.emitlist.Used(); ++i) {
        const CGGPUPSystem &sys = *ptype.emitlist[i];
        const unsigned int emitcount = sys.EmissionData().numparticles;
        SMeshEmitConstants emitconsts;
        emitconsts.k_systemidx = (unsigned int)sys.ConstantsID();
        meshemitcbuffer.MapAndSetData(emitconsts);
        meshemitcbuffer.ConstantBufferBind(cctxt);
        const unsigned int numgroups = CalcNumBlocks(emitcount) + 1;
        CGRawInterface::Dispatch(cctxt, numgroups, 1, 1);
        randseed += emitcount;
    }
    CGRawInterface::UnbindCSInputs(cctxt, 3);
    CGRawInterface::UnbindCSOutputs(cctxt, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeEmissionRibbons()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eRibbon];
    if (!ptype.enabled || !ptype.emitlist.Used())
        return;

    SGComputeMarker marker(cctxt, "Compute Ribbon Emission");
    const SGComputeShader &shader = GetComputeShader(18);
    CGRawInterface::SetComputeShader(cctxt, shader);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.blocklistbuff.BufferInput(), ptype.pcountcopybuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(cctxt, ribbonpbuff.BufferOutput(), 0, 0);
    for (unsigned __int64 i = 0; i < ptype.emitlist.Used(); ++i) {
        const CGGPUPSystem &sys = *ptype.emitlist[i];
        const unsigned int emitcount = sys.EmissionData().numparticles;
        SRibbonEmitConstants emitconsts;
        emitconsts.k_systemidx = (unsigned int)sys.ConstantsID();
        ribbonemitcbuffer.MapAndSetData(emitconsts);
        ribbonemitcbuffer.ConstantBufferBind(cctxt);
        const unsigned int numgroups = CalcNumBlocks(emitcount) + 1;
        CGRawInterface::Dispatch(cctxt, numgroups, 1, 1);
        randseed += emitcount;
    }
    CGRawInterface::UnbindCSInputs(cctxt, 3);
    CGRawInterface::UnbindCSOutputs(cctxt, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeSubEmission() {
    unsigned int dosubemit = 0;
    for (unsigned __int64 i = 0; !dosubemit && i < CGGPUPSystem::eNumParticleTypes; ++i)
        dosubemit |= ptypes[i].subemitlist.Used() > 0 ? 1 : 0;
    if (!dosubemit)
        return;

    SGComputeMarker marker(cctxt, "Sub-emission");
    const CGlobal<CGEngineResources> engineresources(0);
    const SGTexture defaulttexture = engineresources->Default2DTexture();
    unsigned __int64 psysidx[CGGPUPSystem::eNumParticleTypes] = {0};
    while (1) {
        unsigned int done = 1;
        const CGGPUPSystem *subsystems[CGGPUPSystem::eNumParticleTypes] = {0};
        unsigned int emitcounts[CGGPUPSystem::eNumParticleTypes] = {0};
        unsigned int maxsuperparticles[CGGPUPSystem::eNumParticleTypes] = {0};
        for (unsigned __int64 i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
            if (!ptypes[i].enabled || psysidx[i] >= ptypes[i].subemitlist.Used())
                continue;
            const CGGPUPSystem *sys = ptypes[i].subemitlist[psysidx[i]++];
            const CGGPUPSystem *supersys = sys->SuperSystem();
            maxsuperparticles[i] = CMath::Min((int)supersys->MaxEffectiveParticles(), 1024);
            emitcounts[i] = sys->EmissionData().numparticles;
            subsystems[i] = sys;
            done = 0;
        }
        if (done)
            break;

        {
            SGBufferOutput buffers[CGGPUPSystem::eNumParticleTypes];
            unsigned int numbuffers = 0;
            for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
                if (subsystems[i])
                    buffers[numbuffers++] = ptypes[i].subemitterbuff.BufferOutput();
            }
            CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, numbuffers, NULL, 0);
            const SGComputeShader &updatesubemittercs = GetComputeShader(11);
            CGRawInterface::SetComputeShader(cctxt, updatesubemittercs);
            for (unsigned __int64 i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
                const CGGPUPSystem *sys = subsystems[i];
                SParticleType &ptype = ptypes[i];
                if (!sys)
                    continue;
                const CGGPUPSystem *supersys = sys->SuperSystem();
                SParticleType &supertype = ptypes[supersys->ParticleType()];
                SUpdateSubConstants &subconsts = updatesubconsts.Uniforms();
                subconsts.k_supertosub = CalcSuperToSubMatrix(*sys, *supersys);
                subconsts.k_systemidx = (unsigned int)sys->ConstantsID();
                subconsts.k_supersystemidx = (unsigned int)supersys->ConstantsID();
                subconsts.k_elapsed = elapsedtime;
                updatesubconsts.SetData();
                CGRawInterface::SetCSInputBuffers(cctxt, supertype.constants.ConstantInputBuffer(), ptype.constants.ConstantInputBuffer(), supertype.pbuffer.BufferInput(),
                                                  supertype.blocklistbuff.BufferInput(), supertype.pcountbuff.BufferInput(), 0);
                CGRawInterface::SetCSOutputBuffers(cctxt, ptype.subemitterbuff.BufferOutput(), 0, 0);
                updatesubconsts.Bind(cctxt);
                const unsigned int tgcount = CalcNumBlocks(maxsuperparticles[i]);
                CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
            }
            CGRawInterface::UnbindCSInputs(cctxt, 5);
            CGRawInterface::UnbindCSOutputs(cctxt, 1);
        }

        {
            SGBufferOutput buffers[14];
            unsigned int numbuffers = 0;
            for (unsigned int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
                if (!subsystems[i])
                    continue;
                buffers[numbuffers++] = ptypes[i].pbuffer.BufferOutput();
                buffers[numbuffers++] = ptypes[i].pcountbuff.BufferOutput();
                buffers[numbuffers++] = ptypes[i].blockheaderbuff.BufferOutput();
                if (i == CGGPUPSystem::eBillboardSprites)
                    buffers[numbuffers++] = bspritebuff.BufferOutput();
                else if (i == CGGPUPSystem::eMesh)
                    buffers[numbuffers++] = meshpbuff.BufferOutput();
                else if (i == CGGPUPSystem::eRibbon)
                    buffers[numbuffers++] = ribbonpbuff.BufferOutput();
            }
            CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, numbuffers, NULL, 0);
            const SGComputeShader &emitparticlessubcs = GetComputeShader(13);
            CGRawInterface::SetComputeShader(cctxt, emitparticlessubcs);
            for (unsigned __int64 i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
                const CGGPUPSystem *sys = subsystems[i];
                if (!sys)
                    continue;
                SEmitConstants emitconsts;
                emitconsts.k_systemidx = (unsigned int)sys->ConstantsID();
                emitconsts.k_elapsedtime = elapsedtime;
                const SGTexture emittertex = sys->EmitterTexture() ? *sys->EmitterTexture()->Texture() : defaulttexture;
                SParticleType &ptype = ptypes[i];
                CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.pcountcopybuff.BufferInput(), ptype.blocklistbuff.BufferInput(),
                                                  ptype.subemitterbuff.BufferInput(), 0);
                CGRawInterface::SetCSInputTextures(cctxt, emittertex, 4);
                CGRawInterface::SetCSSamplers(cctxt, CGRawInterface::LinearClampSampler(), 0);
                CGRawInterface::SetCSOutputBuffers(cctxt, ptype.pbuffer.BufferOutput(), ptype.pcountbuff.BufferOutput(), ptype.blockheaderbuff.BufferOutput(), 0, 0);
                emitcbuffer.MapAndSetData(emitconsts);
                emitcbuffer.ConstantBufferBind(cctxt);
                const unsigned int maxparticles = emitcounts[i] * maxsuperparticles[i];
                const unsigned int tgcount = CalcNumBlocks(maxparticles) + 1;
                CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
                randseed += maxparticles;
            }
            CGRawInterface::UnbindCSInputs(cctxt, 5);
            CGRawInterface::UnbindCSOutputs(cctxt, 3);

            if (subsystems[CGGPUPSystem::eBillboardSprites]) {
                const SGComputeShader &emitbspritecs = GetComputeShader(15);
                CGRawInterface::SetComputeShader(cctxt, emitbspritecs);
                const CGGPUPSystem &sys = *subsystems[CGGPUPSystem::eBillboardSprites];
                SParticleType &ptype = ptypes[CGGPUPSystem::eBillboardSprites];
                CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.blocklistbuff.BufferInput(), ptype.pcountcopybuff.BufferInput(),
                                                  ptype.subemitterbuff.BufferInput(), 0);
                CGRawInterface::SetCSOutputBuffers(cctxt, bspritebuff.BufferOutput(), 0, 0);
                SEmitBSpriteConstants emitconsts;
                emitconsts.k_systemidx = (unsigned int)sys.ConstantsID();
                emitbspritecbuffer.MapAndSetData(emitconsts);
                emitbspritecbuffer.ConstantBufferBind(cctxt);
                const unsigned int maxparticles = emitcounts[CGGPUPSystem::eBillboardSprites] * maxsuperparticles[CGGPUPSystem::eBillboardSprites];
                const unsigned int tgcount = CalcNumBlocks(maxparticles) + 1;
                CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
                CGRawInterface::UnbindCSInputs(cctxt, 4);
                CGRawInterface::UnbindCSOutputs(cctxt, 1);
            }
            if (subsystems[CGGPUPSystem::eMesh]) {
                const SGComputeShader &emitsubcs = GetComputeShader(17);
                CGRawInterface::SetComputeShader(cctxt, emitsubcs);
                const CGGPUPSystem &sys = *subsystems[CGGPUPSystem::eMesh];
                SParticleType &ptype = ptypes[CGGPUPSystem::eMesh];
                CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.blocklistbuff.BufferInput(), ptype.pcountcopybuff.BufferInput(),
                                                  ptype.subemitterbuff.BufferInput(), 0);
                CGRawInterface::SetCSOutputBuffers(cctxt, meshpbuff.BufferOutput(), 0, 0);
                SMeshEmitConstants emitconsts;
                emitconsts.k_systemidx = (unsigned int)sys.ConstantsID();
                meshemitcbuffer.MapAndSetData(emitconsts);
                meshemitcbuffer.ConstantBufferBind(cctxt);
                const unsigned int maxparticles = emitcounts[CGGPUPSystem::eMesh] * maxsuperparticles[CGGPUPSystem::eMesh];
                const unsigned int tgcount = CalcNumBlocks(maxparticles) + 1;
                CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
                CGRawInterface::UnbindCSInputs(cctxt, 4);
                CGRawInterface::UnbindCSOutputs(cctxt, 1);
            }
            if (subsystems[CGGPUPSystem::eRibbon]) {
                const SGComputeShader &emitsubcs = GetComputeShader(19);
                CGRawInterface::SetComputeShader(cctxt, emitsubcs);
                const CGGPUPSystem &sys = *subsystems[CGGPUPSystem::eRibbon];
                SParticleType &ptype = ptypes[CGGPUPSystem::eRibbon];
                CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.blocklistbuff.BufferInput(), ptype.pcountcopybuff.BufferInput(),
                                                  ptype.subemitterbuff.BufferInput(), 0);
                CGRawInterface::SetCSOutputBuffers(cctxt, ribbonpbuff.BufferOutput(), 0, 0);
                SRibbonEmitConstants emitconsts;
                emitconsts.k_systemidx = (unsigned int)sys.ConstantsID();
                ribbonemitcbuffer.MapAndSetData(emitconsts);
                ribbonemitcbuffer.ConstantBufferBind(cctxt);
                const unsigned int maxparticles = emitcounts[CGGPUPSystem::eRibbon] * maxsuperparticles[CGGPUPSystem::eRibbon];
                const unsigned int tgcount = CalcNumBlocks(maxparticles) + 1;
                CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
                CGRawInterface::UnbindCSInputs(cctxt, 4);
                CGRawInterface::UnbindCSOutputs(cctxt, 1);
            }
        }
    }
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeWarmUps(SParticleType &ptype)
{
    if (!ptype.enabled || !ptype.warmups.Used())
        return;

    CGRawInterface::SetComputeShader(cctxt, GetComputeShader(4));
    const CGlobal<CGRenderTargetManager> rtmgr(0);
    const CSymbol64 lastlowresdepth = rtmgr->CurrentLowResDepthIndex() ? kLowResDepth1 : kLowResDepth0;
    const SGTexture *depth = rtmgr->FindTexture(lastlowresdepth);
    const CGlobal<CGRenderer> renderer(0);
    const SGPerViewUniforms &uniforms = renderer->GetViewUniforms(0).Uniforms();
    for (unsigned __int64 i = 0; i < ptype.warmups.Used(); ++i) {
        const CGGPUPSystem &sys = *ptype.warmups[i];
        const SGGPUPSysEmitData &emitdata = sys.EmissionData();
        SUpdateConstants updateconstants;
        updateconstants.view = uniforms.k_view[0];
        updateconstants.viewproj = uniforms.k_view_proj[0];
        updateconstants.viewinv = uniforms.k_view_inverse[0];
        updateconstants.projinv = uniforms.k_proj_inverse[0];
        updateconstants.projectiona = uniforms.k_projection_a;
        updateconstants.projectionb = uniforms.k_projection_b;
        updateconstants.elapsedtime = emitdata.warmupdelta;
        updateconstants.systemidx = (unsigned int)sys.ConstantsID();
        updateconstants.warmupstepsize = emitdata.warmupstepsize;
        updateconstants.warmuptotal = emitdata.warmuptotal;
        updateconstants.noiseoffset = leveloffset;
        updateconstants.particletranslation = C3Vector(0.0f);
        updateconstants.numgforces = (unsigned int)forcebuffercount;
        updateconstants.forcegridpos = forcegridaabb.GetMin();
        updateconstants.forcegridsize = kParticleForceGridSize;
        CGRawInterface::SetCSSamplers(cctxt, CGRawInterface::PointWrapSampler(), CGRawInterface::LinearClampSampler(), 0);
        CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), 0);
        CGRawInterface::SetCSInputBuffers(cctxt, ptype.blocklistbuff.BufferInput(), globalforcebuff.BufferInput(), globalforceidxbuff.BufferInput(), globalforcegridbuff.BufferInput(), 2);
        CGRawInterface::SetCSInputTextures(cctxt, permtable.GetTexture(), *depth, ptype.quantizertexture.Texture(), 6);
        CGRawInterface::SetCSOutputBuffers(cctxt, ptype.pbuffer.BufferOutput(), ptype.blockheaderbuff.BufferOutput(), 0, 0);
        updatecbuffer.MapAndSetData(updateconstants);
        updatecbuffer.ConstantBufferBind(cctxt);
        const unsigned int numtgroups = CalcNumBlocks(emitdata.warmuptotal);
        CGRawInterface::Dispatch(cctxt, numtgroups, 1, 1);
    }
    CGRawInterface::UnbindCSInputs(cctxt, 9);
    CGRawInterface::UnbindCSOutputs(cctxt, 2);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeWarmUpsBSprite()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eBillboardSprites];
    if (!ptype.enabled || !ptype.warmups.Used())
        return;

    const SGComputeShader &shader = GetComputeShader(6);
    CGRawInterface::SetComputeShader(cctxt, shader);
    CGRawInterface::SetCSSamplers(cctxt, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.pbuffer.BufferInput(), 0);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.blocklistbuff.BufferInput(), 3);
    CGRawInterface::SetCSInputTextures(cctxt, ptype.quantizertexture.Texture(), 4);
    CGRawInterface::SetCSOutputBuffers(cctxt, bspritebuff.BufferOutput(), 0, 0);
    for (unsigned __int64 i = 0; i < ptype.warmups.Used(); ++i) {
        const CGGPUPSystem &sys = *ptype.warmups[i];
        const SGGPUPSysEmitData &emitdata = sys.EmissionData();
        SUpdateBSpriteConstants consts;
        consts.k_elapsedtime = emitdata.warmupdelta;
        consts.k_systemidx = (unsigned int)sys.ConstantsID();
        consts.k_warmupstepsize = emitdata.warmupstepsize;
        consts.k_warmuptotal = emitdata.warmuptotal;
        updatebspritecbuffer.MapAndSetData(consts);
        updatebspritecbuffer.ConstantBufferBind(cctxt);
        const unsigned int numtgroups = CalcNumBlocks(emitdata.warmuptotal);
        CGRawInterface::Dispatch(cctxt, numtgroups, 1, 1);
    }
    CGRawInterface::UnbindCSInputs(cctxt, 5);
    CGRawInterface::UnbindCSOutputs(cctxt, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeWarmUpsMesh()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eMesh];
    if (!ptype.enabled || !ptype.warmups.Used())
        return;

    const SGComputeShader &shader = GetComputeShader(8);
    CGRawInterface::SetComputeShader(cctxt, shader);
    CGRawInterface::SetCSSamplers(cctxt, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.pbuffer.BufferInput(), 0);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.blocklistbuff.BufferInput(), 3);
    CGRawInterface::SetCSInputTextures(cctxt, ptype.quantizertexture.Texture(), 4);
    CGRawInterface::SetCSOutputBuffers(cctxt, meshpbuff.BufferOutput(), 0, 0);
    for (unsigned __int64 i = 0; i < ptype.warmups.Used(); ++i) {
        const CGGPUPSystem &sys = *ptype.warmups[i];
        const SGGPUPSysEmitData &emitdata = sys.EmissionData();
        SMeshUpdateConstants consts;
        consts.k_elapsedtime = emitdata.warmupdelta;
        consts.k_systemidx = (unsigned int)sys.ConstantsID();
        consts.k_warmupstepsize = emitdata.warmupstepsize;
        consts.k_warmuptotal = emitdata.warmuptotal;
        meshupdatecbuffer.MapAndSetData(consts);
        meshupdatecbuffer.ConstantBufferBind(cctxt);
        const unsigned int numtgroups = CalcNumBlocks(emitdata.warmuptotal);
        CGRawInterface::Dispatch(cctxt, numtgroups, 1, 1);
    }
    CGRawInterface::UnbindCSInputs(cctxt, 5);
    CGRawInterface::UnbindCSOutputs(cctxt, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeUpdateBillboardSprites()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eBillboardSprites];
    if (!ptype.enabled || !ptype.instances.Used())
        return;

    SGComputeMarker marker(cctxt, "Update Billboard Sprites");
    const SGComputeShader &shader = GetComputeShader(5);
    CGRawInterface::SetComputeShader(cctxt, shader);
    SUpdateBSpriteConstants consts;
    consts.k_elapsedtime = elapsedtime;
    consts.k_systemidx = 0xffffffff;
    consts.k_warmupstepsize = 0;
    consts.k_warmuptotal = 0;
    CGRawInterface::SetCSSamplers(cctxt, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.pbuffer.BufferInput(), ptype.usedblockbuff.BufferInput(), 0);
    CGRawInterface::SetCSInputTextures(cctxt, ptype.quantizertexture.Texture(), 4);
    CGRawInterface::SetCSOutputBuffers(cctxt, bspritebuff.BufferOutput(), 0, 0);
    updatebspritecbuffer.MapAndSetData(consts);
    updatebspritecbuffer.ConstantBufferBind(cctxt);
    CGRawInterface::DispatchIndirect(cctxt, ptype.updateargs, 0);

    const unsigned int shaderidx = CGRenderConfig::VREnabled() ? 22 : 21;
    const SGComputeShader &bspritedrawargscs = GetComputeShader(shaderidx);
    CGRawInterface::SetComputeShader(cctxt, bspritedrawargscs);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.pcountbuff.BufferInput(), ptype.constants.ConstantInputBuffer(), 0);
    CGRawInterface::SetCSOutputBuffers(cctxt, bspriteargs[0].output, 0, 0);
    const unsigned int tgcount = (unsigned int)ptype.constants.LastUsed() / 32 + 1;
    CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
    if (CGRenderConfig::VREnabled() && CGRenderConfig::NumActiveViewports() > 1) {
        CGRawInterface::SetComputeShader(cctxt, GetComputeShader(21));
        CGRawInterface::SetCSOutputBuffers(cctxt, bspriteargs[1].output, 0, 0);
        CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
    }
    CGRawInterface::UnbindCSInputs(cctxt, 5);
    CGRawInterface::UnbindCSOutputs(cctxt, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeUpdateMeshParticles()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eMesh];
    if (!ptype.enabled || !ptype.instances.Used())
        return;

    SGComputeMarker marker(cctxt, "Update Mesh Particles");
    const SGComputeShader &shader = GetComputeShader(7);
    CGRawInterface::SetComputeShader(cctxt, shader);
    SMeshUpdateConstants consts1;
    consts1.k_elapsedtime = elapsedtime;
    consts1.k_systemidx = 0xffffffff;
    consts1.k_warmupstepsize = 0;
    consts1.k_warmuptotal = 0;
    CGRawInterface::SetCSSamplers(cctxt, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.pbuffer.BufferInput(), ptype.usedblockbuff.BufferInput(), 0);
    CGRawInterface::SetCSInputTextures(cctxt, ptype.quantizertexture.Texture(), 4);
    CGRawInterface::SetCSOutputBuffers(cctxt, meshpbuff.BufferOutput(), 0, 0);
    meshupdatecbuffer.MapAndSetData(consts1);
    meshupdatecbuffer.ConstantBufferBind(cctxt);
    CGRawInterface::DispatchIndirect(cctxt, ptype.updateargs, 0);

    const SGComputeShader &meshargscs = GetComputeShader(23);
    CGRawInterface::SetComputeShader(cctxt, meshargscs);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.pcountbuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(cctxt, meshargs.output, 0, 0);
    const unsigned int tgcount = (unsigned int)ptype.constants.LastUsed() / 32 + 1;
    CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
    CGRawInterface::UnbindCSInputs(cctxt, 5);
    CGRawInterface::UnbindCSOutputs(cctxt, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeUpdateRibbons()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eRibbon];
    if (!ptype.enabled || !ptype.instances.Used())
        return;

    SGComputeMarker marker(cctxt, "Update Ribbon Particles");
    unsigned int indexoffset = 0;
    unsigned int *offsets = (unsigned int *)ribbonidxoffsbuff.Map();
    CMemory::Fill32(offsets, 0xffffffff, config.maxribbonsystems * sizeof(unsigned int));
    for (const CGGPUPSystem *sys : ptype.instances) {
        const unsigned int sysidx = (unsigned int)sys->ConstantsID();
        offsets[sysidx] = indexoffset;
        indexoffset += CalcNumBlocks(sys->MaxEffectiveParticles()) * 32;
    }
    ribbonidxoffsbuff.Unmap();

    CGRawInterface::ClearBufferOutput(cctxt, ribbonidxcountbuff.BufferOutput(), 0);
    const SGComputeShader &shader = GetComputeShader(10);
    CGRawInterface::SetComputeShader(cctxt, shader);
    SRibbonUpdateConstants consts;
    consts.k_elapsedtime = elapsedtime;
    CGRawInterface::SetCSSamplers(cctxt, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetCSInputBuffers(cctxt, ptype.constants.ConstantInputBuffer(), ptype.pbuffer.BufferInput(), ptype.usedblockbuff.BufferInput(),
                                      ribbonidxoffsbuff.BufferInput(), 0);
    CGRawInterface::SetCSInputTextures(cctxt, ptype.quantizertexture.Texture(), 4);
    CGRawInterface::SetCSOutputBuffers(cctxt, ribbonpbuff.BufferOutput(), ribbonidxcountbuff.BufferOutput(), ribbonidxbuffs[0].BufferOutput(),
                                       ribbonsortkeybuffs[0].BufferOutput(), 0, 0);
    ribbonupdatecbuffer.MapAndSetData(consts);
    ribbonupdatecbuffer.ConstantBufferBind(cctxt);
    CGRawInterface::DispatchIndirect(cctxt, ptype.updateargs, 0);
    CGRawInterface::UnbindCSInputs(cctxt, 5);
    CGRawInterface::UnbindCSOutputs(cctxt, 4);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeUpdateRibbons2()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eRibbon];
    if (!ptype.enabled || !ptype.instances.Used())
        return;

    SGBufferOutput buffers[] = { ribbonidxbuffs[0].BufferOutput(), ribbonidxbuffs[1].BufferOutput(), ribbonsortkeybuffs[0].BufferOutput(),
                                 ribbonsortkeybuffs[1].BufferOutput() };
    SGBufferOutput argbuffers[] = { ribbonargs.output, ribbondrawargs[0].output, ribbondrawargs[1].output };
    const unsigned int numargbuffers = ribbondrawargs[1].output.IsNull() ? 2 : 3;
    CGRawInterface::BeginIndirectComputeTargets(cctxt, argbuffers, numargbuffers);
    CGComputeBarrierT<CGSComputeContext> barrier(cctxt, buffers, 4);
    CSimpleTable<SMergeSortSlot> sortslots;
    const unsigned int maxsortpasses = InitRibbonSortTable(sortslots, ptype.instances);
    ComputeUpdateRibbonIndirectArgs();
    ComputeSortRibbons(sortslots, 0);
    for (unsigned int i = 1; i < maxsortpasses; ++i) {
        barrier.SyncBetweenComputeAndCompute();
        ComputeSortRibbons(sortslots, i);
    }
    CGRawInterface::EndIndirectComputeTargets(cctxt, argbuffers, numargbuffers);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeUpdateRibbonIndirectArgs()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eRibbon];
    SGComputeMarker marker(cctxt, "Update Ribbon Indirect Args");
    const unsigned int vr = CGRenderConfig::VREnabled();
    const SGComputeShader &shader = vr ? GetComputeShader(35) : GetComputeShader(34);
    CGRawInterface::SetComputeShader(cctxt, shader);
    CGRawInterface::SetCSInputBuffers(cctxt, ribbonidxcountbuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(cctxt, ribbonargs.output, ribbondrawargs[0].output, 0, 0);
    const unsigned int tgcount = (unsigned int)ptype.constants.LastUsed() / 32 + 1;
    CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
    if (vr && CGRenderConfig::NumActiveViewports() > 1) {
        CGRawInterface::SetComputeShader(cctxt, GetComputeShader(34));
        CGRawInterface::SetCSOutputBuffers(cctxt, ribbonargs.output, ribbondrawargs[1].output, 0, 0);
        CGRawInterface::Dispatch(cctxt, tgcount, 1, 1);
    }
    CGRawInterface::UnbindCSInputs(cctxt, 1);
    CGRawInterface::UnbindCSOutputs(cctxt, 2);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::ComputeSortRibbons(CSimpleTable<SMergeSortSlot> &sortslots, unsigned int passidx)
{
    SGComputeMarker marker(cctxt, "Ribbon Sort Pass");
    SGBufferOutput outputs[2][4] = {
        { ribbonsortkeybuffs[1].BufferOutput(), ribbonsortkeybuffs[0].BufferOutput(), ribbonidxbuffs[1].BufferOutput(), ribbonidxbuffs[0].BufferOutput() },
        { ribbonsortkeybuffs[0].BufferOutput(), ribbonsortkeybuffs[1].BufferOutput(), ribbonidxbuffs[0].BufferOutput(), ribbonidxbuffs[1].BufferOutput() } };
    const unsigned int firstpass = passidx == 0 ? 1 : 0;
    for (const SMergeSortSlot &slot : sortslots) {
        const unsigned int oddpassct = slot.numsortpasses & 1;
        const unsigned int targetidx = oddpassct == (passidx & 1) ? 1 : 0;
        const SGComputeShader &cs = GetRibbonSortCS(firstpass, oddpassct);
        CGRawInterface::SetComputeShader(cctxt, cs);

        SMergeSortConstants constants;
        constants.k_srckeyoffs = slot.indexoffset;
        constants.k_dstkeyoffs = slot.indexoffset;
        constants.k_srcdataoffs = slot.indexoffset;
        constants.k_dstdataoffs = slot.indexoffset;
        constants.k_count = slot.countidx;
        constants.k_srcsize = firstpass ? 1 : 512 << (passidx - 1);
        mergesortcbuffer.MapAndSetData(constants);
        mergesortcbuffer.ConstantBufferBind(cctxt);
        CGRawInterface::SetCSInputBuffers(cctxt, ribbonidxcountbuff.BufferInput(), 0);
        CGRawInterface::SetCSOutputBuffers(cctxt, outputs[targetidx], 4, 0, 0);
        CGRawInterface::Dispatch(cctxt, slot.threadgroups, 1, 1);
    }
    CGRawInterface::UnbindCSInputs(cctxt, 6);
    CGRawInterface::UnbindCSOutputs(cctxt, 4);
}
}

namespace NRadEngine {
extern const float kParticleForceGridSize;

void CGGPUPSystemRenderer::ComputeBinParticleForces()
{
    SGComputeMarker marker(cctxt, "Bin Particle Forces");
    const SGComputeShader &shader = GetComputeShader(42);
    CGRawInterface::SetComputeShader(cctxt, shader);
    SBinForcesConstants consts;
    consts.gridpos = forcegridaabb.GetMin();
    consts.gridsize = kParticleForceGridSize;
    consts.numforces = (unsigned int)forcebuffercount;
    binpforcecbuffer.MapAndSetData(consts);
    binpforcecbuffer.ConstantBufferBind(cctxt);
    CGRawInterface::SetCSInputBuffers(cctxt, globalforcebuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(cctxt, globalforceidxbuff.BufferOutput(), globalforcegridbuff.BufferOutput(), 0, 0);
    const unsigned int numgroups = CGRawInterface::DispatchSize(4, 8);
    CGRawInterface::Dispatch(cctxt, numgroups, numgroups, numgroups);
    CGRawInterface::UnbindCSInputs(cctxt, 1);
    CGRawInterface::UnbindCSOutputs(cctxt, 2);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderUpdatePointSprites(SGThreadContext &context, unsigned __int64 vpidx)
{
    SGMarker marker(context, "Point Sprite Lighting");
    SParticleType &ptype = ptypes[CGGPUPSystem::ePointSprites];
    {
        CGComputeBarrierT<SGThreadContext> barrier(context, pspritebuffer.BufferOutput());
        CGlobal<CGComputeLighting> computelighting(0);
        computelighting->ComputeGpuParticleLighting(context, vpidx, ptype.pbuffer.BufferInput(), ptype.usedblockbuff.BufferInput(),
                                                    ptype.constants.ConstantInputBuffer(), ptype.quantizertexture.Texture(), ptype.updateargs,
                                                    pspritebuffer.BufferOutput());
    }
    CGRawInterface::CopyAppendBufferCount(context, tempdrawargs.Buffer(), pspritebuffer.BufferOutput(), 0, 0, eComputeShader);
    CGRawInterface::BeginIndirectComputeTarget(context, pspritedrawargs.output);
    const unsigned int vrviewport = CGRenderConfig::VREnabled() && vpidx == 0;
    const unsigned int shaderidx = vrviewport ? 41 : 40;
    const SGComputeShader &shader = GetComputeShader(shaderidx);
    CGRawInterface::SetComputeShader(context, shader);
    CGRawInterface::SetCSInputBuffers(context, tempdrawargs.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(context, pspritedrawargs.output, 0, 0);
    CGRawInterface::Dispatch(context, 1, 1, 1);
    CGRawInterface::UnbindCSInputs(context, 1);
    CGRawInterface::UnbindCSOutputs(context, 1);
    CGRawInterface::EndIndirectComputeTarget(context, pspritedrawargs.output);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderUpdateMeshInstances(SGThreadContext &context, SParticleType &ptype, const C3Vector &eyepos, unsigned int viewdependentonly)
{
    SGMarker marker(context, "Fill Instance Buffer");
    SGBufferOutput outputs[2] = { meshinstbuff.BufferOutput(), meshprevxformbuff.BufferOutput() };
    CGComputeBarrierT<SGThreadContext> barrier(context, outputs, 2);
    CGRawInterface::SetComputeShader(context, GetComputeShader(9));
    CGRawInterface::SetCSInputBuffers(context, meshpbuff.BufferInput(), ptype.constants.ConstantInputBuffer(), ptype.pcountbuff.BufferInput(), ptype.blocklistbuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(context, meshinstbuff.BufferOutput(), meshprevxformbuff.BufferOutput(), 0, 0);
    unsigned int totalinstances = 0;
    for (CGGPUPSystem *sys : ptype.instances) {
        const unsigned int numinst = CalcNumBlocks(sys->MaxEffectiveParticles()) * 32;
        const unsigned int bufferoffs = totalinstances;
        totalinstances += numinst;
        if (viewdependentonly && sys->SystemData().mesh.meshfacing != SGGPUPSystemData::eCamera)
            continue;

        const CGGPUParticleEffectInstance &effect = sys->Parent();
        const unsigned int sysidx = (unsigned int)sys->ConstantsID();
        unsigned __int64 probeidx = (unsigned __int64)-1;
        effect.GetReflectionProbes(probeidx);
        CTransfQS worldxform;
        CTransfQS prevworldxform;
        if (sys->IsLocalSpace()) {
            worldxform = effect.Transform();
            prevworldxform = effect.PrevTransform();
        }
        SMeshInstanceConstants consts;
        consts.k_world_translation = worldxform.T();
        consts.k_world_rotation = worldxform.R();
        consts.k_prev_world_translation = prevworldxform.T();
        consts.k_prev_world_rotation = prevworldxform.R();
        consts.k_eyepos = eyepos;
        consts.k_systemidx = (unsigned int)sys->ConstantsID();
        consts.k_buffoffset = bufferoffs;
        consts.k_probeidx = (unsigned int)probeidx;
        const CSimpleTable<CGDynamicInstanceInstance> &instances = effect.InstanceData();
        const unsigned __int64 numinstances = instances.Used();
        for (unsigned __int64 i = 0; i < numinstances; ++i) {
            const SGDynamicInstancesData &instdata = instances[i].Resource()->InstancesData();
            unsigned int lightmapidx = 0;
            if (instdata.meshlist.meshes.Used() > 0)
                lightmapidx = instdata.meshlist.meshes[0].lightmapindex;
            consts.k_lightmapindices[i] = C4iVector(lightmapidx, 0, 0, 0);
        }
        meshinstcbuffer.MapAndSetData(consts);
        meshinstcbuffer.ConstantBufferBind(context, 32);
        CGRawInterface::DispatchIndirect(context, meshargs.args, sysidx * 12);
    }
    CGRawInterface::UnbindCSInputs(context, 4);
    CGRawInterface::UnbindCSOutputs(context, 2);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderCalcMeshGI(SGThreadContext &context, SParticleType &ptype)
{
    SGMarker marker(context, "Calc Mesh Particle GI");
    CGRawInterface::SetComputeShader(context, GetComputeShader(27));
    const CGlobal<CGEngineResources> engres(0);
    const CGlobal<CGComputeLighting> clighting(0);
    const CFixedTable<SGIrradianceTexture, 32> &irradiancetextures = clighting->IrradianceTextures();
    SMeshGIConstants consts;
    consts.k_numirradiancetextures = uint32_(irradiancetextures.Used());
    consts.k_shadowbakemask = 0;
    for (unsigned __int64 i = 0; i < irradiancetextures.Used(); ++i) {
        consts.k_irradiancemtx[i] = irradiancetextures[i].invtransform;
        consts.k_irradiancehalfdims[i] = C4Vector(irradiancetextures[i].halfdims, 0.0f);
        consts.k_irradiancevolindices[i].x = irradiancetextures[i].volumeindex;
        if (irradiancetextures[i].bakeddirlightshadow)
            consts.k_shadowbakemask |= uint32_(1 << i);
    }
    CGRawInterface::SetCSInputBuffers(context, ptype.pbuffer.BufferInput(), ptype.constants.ConstantInputBuffer(), ptype.pcountbuff.BufferInput(), ptype.blocklistbuff.BufferInput(), 0);
    CGRawInterface::SetCSSamplers(context, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetCSOutputBuffers(context, meshgibuff.BufferOutput(), 0, 0);
    unsigned int totalinstances = 0;
    for (unsigned __int64 sysidx = 0; sysidx < ptype.instances.Used(); ++sysidx) {
        const CGGPUPSystem *sys = ptype.instances[sysidx];
        const unsigned int numinst = CalcNumBlocks(sys->MaxEffectiveParticles()) * 32;
        consts.k_systemidx = uint32_(sysidx);
        consts.k_buffoffset = totalinstances;
        totalinstances += numinst;
        for (unsigned int passidx = 0; passidx < 9; ++passidx) {
            consts.k_passidx = passidx;
            meshgicbuffer.MapAndSetData(consts);
            meshgicbuffer.ConstantBufferBind(context, 32);
            const SGTexture &default3d = engres->GetDefault3DTexture();
            for (unsigned int i = 0; i < 32; ++i) {
                const SGTexture &basis = i < irradiancetextures.Used() ? irradiancetextures[i].basistextures[passidx] : default3d;
                const SGTexture &dirlightshadow = i < irradiancetextures.Used() ? *irradiancetextures[i].dirlightshadow : default3d;
                const SGTexture &lightshadow = i < irradiancetextures.Used() ? *irradiancetextures[i].lightshadow : default3d;
                CGRawInterface::SetCSInputTextures(context, basis, i + 4);
                if (passidx == 0) {
                    CGRawInterface::SetCSInputTextures(context, dirlightshadow, i + 36);
                    CGRawInterface::SetCSInputTextures(context, lightshadow, i + 68);
                }
            }
            const unsigned int tgcount = CGRawInterface::DispatchSize(32, numinst);
            CGRawInterface::Dispatch(context, tgcount, 1, 1);
        }
    }
    CGRawInterface::UnbindCSInputs(context, 100);
    CGRawInterface::UnbindCSOutputs(context, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderCullMeshParticles(SGThreadContext &context, SParticleType &ptype, unsigned int numvisslots, const unsigned int *visindices, const C44Matrix *viewproj) {
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    SGMarker marker(context, "Cull and Generate Index Lists");
    const SGComputeShader &meshviscs = GetComputeShader(26);
    CGRawInterface::SetComputeShader(context, meshviscs);
    CGRawInterface::SetCSInputBuffers(context, meshpbuff.BufferInput(), ptype.constants.ConstantInputBuffer(), ptype.pcountbuff.BufferInput(), ptype.blocklistbuff.BufferInput(),
                                      meshinstbuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(context, meshindexbuff[0].BufferOutput(), meshinstcountbuff.BufferOutput(), 0, 0);

    CSimpleTable<CFrustumCuller> cullers;
    cullers.AllocTemp(CThreadData<CStackAllocator, 0>::Instance_(), numvisslots);
    for (unsigned int i = 0; i < numvisslots; ++i) {
        cullers.Grow(CFrustumCuller());
        cullers[i].Prepare(viewproj[i], 0);
    }

    unsigned int bufferoffs = 0;
    unsigned int indexoffs = 0;
    for (unsigned __int64 i = 0; i < ptype.instances.Used(); ++i) {
        CGGPUPSystem &sys = *ptype.instances[i];
        const unsigned int sysidx = (unsigned int)sys.ConstantsID();
        const CSimpleTable<CGDynamicInstanceInstance> &instances = sys.Parent().InstanceData();
        const SGGPUPSystemData::SMeshOpts &meshopts = sys.SystemData().mesh;
        const unsigned int maxinstances = CalcNumBlocks(sys.MaxEffectiveParticles()) * 32;
        for (unsigned int j = 0; j < numvisslots; ++j) {
            SMeshVisConstants consts;
            consts.k_systemidx = sysidx;
            consts.k_buffoffset = bufferoffs;
            consts.k_indexbuffoffset = indexoffs;
            consts.k_maxinstances = maxinstances;
            consts.k_visidx = visindices[j];
            consts.k_visbuffercount = numvisbuffers;
            CReal4 tempplanes[6];
            cullers[j].GetPlanes(tempplanes);
            CMemory::Copy(consts.k_frustumplanes, tempplanes, sizeof(tempplanes));
            for (unsigned __int64 k = 0; k < meshopts.nummeshes; ++k) {
                const CTable<CGMeshData> &meshes = instances[meshopts.meshindices[k]].Resource()->MeshListData().meshes;
                CBox aabb = meshes[0].aabb;
                for (unsigned __int64 m = 1; m < meshes.Used(); ++m)
                    aabb.Add(meshes[m].aabb);
                const C3Vector bmin = aabb.GetMin();
                const C3Vector bmax = aabb.GetMax();
                consts.k_boundspheres[k] = CSphere((bmin + bmax) * 0.5f, (bmax - bmin).Mag() * 0.5f);
            }
            meshviscbuffer.MapAndSetData(consts);
            meshviscbuffer.ConstantBufferBind(context, 32);
            CGRawInterface::DispatchIndirect(context, meshargs.args, sysidx * 12);
        }
        bufferoffs += maxinstances;
        indexoffs += maxinstances * meshopts.nummeshes * numvisbuffers;
    }
    CGRawInterface::UnbindCSInputs(context, 5);
    CGRawInterface::UnbindCSOutputs(context, 2);
    cullers.FreeTemp();
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderUpdateMeshDrawArgs(SGThreadContext &context, SParticleType &ptype)
{
    SGMarker marker(context, "Generate Draw Indirect Args");
    const unsigned int shaderidx = CGRenderConfig::VREnabled() ? 25 : 24;
    const SGComputeShader &meshdrawargscs = GetComputeShader(shaderidx);
    CGRawInterface::SetComputeShader(context, meshdrawargscs);
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    SMeshArgsConstants consts;
    consts.k_visbuffercount = numvisbuffers;
    consts.k_firstvpvisidx = GetInstanceVisIndexMain(0);
    meshargcbuffer.MapAndSetData(consts);
    meshargcbuffer.ConstantBufferBind(context, 32);
    CGRawInterface::SetCSInputBuffers(context, meshinstcountbuff.BufferInput(), meshdrawcalldatabuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(context, meshdrawargs.output, 0, 0);
    const unsigned int tgcount = (nummeshdrawcalls * numvisbuffers + 1) / 32 + 1;
    CGRawInterface::Dispatch(context, tgcount, 1, 1);
    CGRawInterface::UnbindCSInputs(context, 2);
    CGRawInterface::UnbindCSOutputs(context, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderSortMeshInstances(SGThreadContext &context, SParticleType &ptype, const CSimpleTable<SMergeSortSlot> &sortslots,
                                                   unsigned int pass, unsigned int maxsortpasses)
{
    SGMarker marker(context, "Sort Pass");
    for (unsigned __int64 i = 0; i < sortslots.Used(); ++i) {
        const SMergeSortSlot &slot = sortslots[i];
        if (pass >= slot.numsortpasses)
            continue;

        const unsigned int oddpasses = slot.numsortpasses & 1;
        const unsigned int dst = oddpasses == (pass & 1) ? 1 : 0;
        const SGComputeShader &shader = GetMeshSortCS(pass, oddpasses, slot.descending);
        CGRawInterface::SetComputeShader(context, shader);

        SMergeSortConstants sortconsts;
        sortconsts.k_srckeyoffs = slot.indexoffset;
        sortconsts.k_dstkeyoffs = slot.indexoffset;
        sortconsts.k_srcdataoffs = 0;
        sortconsts.k_dstdataoffs = 0;
        sortconsts.k_count = slot.countidx;
        sortconsts.k_srcsize = pass == 0 ? 1 : 512 << (pass - 1);
        CGRawInterface::SetCSInputBuffers(context, meshinstcountbuff.BufferInput(), 0);
        CGRawInterface::SetCSOutputBuffers(context, meshindexbuff[1 - dst].BufferOutput(), meshindexbuff[dst].BufferOutput(), 0, 0);
        mergesortcbuffer.MapAndSetData(sortconsts);
        mergesortcbuffer.ConstantBufferBind(context, 32);
        CGRawInterface::Dispatch(context, slot.threadgroups, 1, 1);
        CGRawInterface::UnbindCSInputs(context, 1);
        CGRawInterface::UnbindCSOutputs(context, 2);
    }
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderUpdateRibbonVerts(SGThreadContext &context, SParticleType &ptype, unsigned __int64 viewport)
{
    SGMarker marker(context, "Update Ribbons");
    CGComputeBarrierT<SGThreadContext> barrier(context, ribbonvertbuff.BufferOutput());
    CGRawInterface::SetComputeShader(context, GetComputeShader(36));
    const CGlobal<CGRenderer> renderer(0);
    const C3Vector viewdir = -renderer->GetViewInv(viewport, eRenderViewMono).Row2AsVec3();
    for (CGGPUPSystem *sys : ptype.instances) {
        const unsigned int facing = sys->SystemData().ribbon.facingmode;
        if (viewport > 0 && facing != SGGPUPSystemData::eRibbonFaceCamera)
            continue;

        const unsigned int sysidx = (unsigned int)sys->ConstantsID();
        const CGGPUParticleEffectInstance &effect = sys->Parent();
        C34Matrix worldmtx;
        effect.Transform().ToMatrix(worldmtx);
        C3Vector facingdir(0.0f);
        switch (facing) {
        case SGGPUPSystemData::eRibbonFaceCamera: facingdir = viewdir; break;
        case SGGPUPSystemData::eRibbonFaceWorldX: facingdir = C3Vector::unitx; break;
        case SGGPUPSystemData::eRibbonFaceWorldY: facingdir = C3Vector::unity; break;
        case SGGPUPSystemData::eRibbonFaceWorldZ: facingdir = C3Vector::unitz; break;
        case SGGPUPSystemData::eRibbonFaceLocalX: facingdir = worldmtx.Row0(); break;
        case SGGPUPSystemData::eRibbonFaceLocalY: facingdir = worldmtx.Row1(); break;
        case SGGPUPSystemData::eRibbonFaceLocalZ: facingdir = worldmtx.Row2(); break;
        }
        SRibbonVertConstants consts;
        if (!sys->IsLocalSpace())
            consts.k_worldmtx.Identity();
        else
            consts.k_worldmtx = C44Matrix(worldmtx);
        consts.k_facingdir = facingdir;
        consts.k_systemidx = sysidx;
        ribbonvertcbuffer.MapAndSetData(consts);
        ribbonvertcbuffer.ConstantBufferBind(context, 32);
        CGRawInterface::SetCSInputBuffers(context, ptype.constants.ConstantInputBuffer(), ribbonpbuff.BufferInput(), ribbonidxcountbuff.BufferInput(), ribbonidxoffsbuff.BufferInput(), ribbonidxbuffs[0].BufferInput(), 0);
        CGRawInterface::SetCSOutputBuffers(context, ribbonvertbuff.BufferOutput(), 0, 0);
        CGRawInterface::DispatchIndirect(context, ribbonargs.args, sysidx * 12);
    }
    CGRawInterface::UnbindCSInputs(context, 5);
    CGRawInterface::UnbindCSOutputs(context, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::FillGPUMemFromQuantizer(void *gpumem, const CQuantizer *quantizer)
{
    const unsigned __int64 kNumTexels = 32;
    if (!quantizer) {
        CMemory::Fill(gpumem, 0, kNumTexels);
        return;
    }
    unsigned char *texels = (unsigned char *)gpumem;
    for (unsigned __int64 i = 0; i < kNumTexels; ++i) {
        const float t = (float)i / 31.0f;
        const float value = quantizer->GetEntry(t);
        texels[i] = (unsigned char)(value * 255.0f);
    }
}

void CGGPUPSystemRenderer::CopyQuantizerData(CGGPUPSystem &sys, SParticleType &ptype)
{
    unsigned __int64 index = (unsigned __int64)-1;
    void *gpumem = 0;
    unsigned int pitch = 0;
    ptype.stagingtextures.Lock(gpumem, index, pitch);
    for (unsigned __int64 i = 0; i < ptype.numquantizers; ++i) {
        void *row = (char *)gpumem + i * pitch;
        const CQuantizer *quantizer = sys.GetQuantizer((CGGPUPSystem::EQuantizer)i);
        FillGPUMemFromQuantizer(row, quantizer);
    }
    ptype.stagingtextures.Unlock(index);
    ptype.stagingtextures.GPUCopyStageTexture(cctxt, index, ptype.quantizertexture, sys.ConstantsID() & 0xffffffff);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::UpdateMeshDrawData()
{
    SParticleType &ptype = ptypes[CGGPUPSystem::eMesh];
    meshrender.Reset();
    meshdrawcalldata.SetUsed(0);
    nummeshdrawcalls = 0;
    if (!ptype.enabled || !ptype.instances.Used())
        return;

    const unsigned int maxmeshdraws = MaxMeshDrawCalls(config);
    unsigned int totalinstances = 0;
    const unsigned int argstride = 20;
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int drawcallstride = numvisbuffers * 20;
    for (CGGPUPSystem *sys : ptype.instances) {
        const CSimpleTable<CGDynamicInstanceInstance> &instances = sys->Parent().InstanceData();
        const SGGPUPSystemData &sysdata = sys->SystemData();
        const unsigned int sysidx = (unsigned int)sys->ConstantsID();
        const unsigned int maxinstances = CalcNumBlocks(sys->MaxEffectiveParticles()) * 32;
        unsigned int sysmeshidx = 0;
        for (unsigned int j = 0; j < sysdata.mesh.nummeshes; ++j) {
            const unsigned int instoffset = totalinstances * numvisbuffers;
            const unsigned int instslot = meshrender.AddInstanceSlot(0, 0, instoffset, 0, maxinstances, 0);
            const unsigned int meshindex = sysdata.mesh.meshindices[j];
            const CGDynamicInstanceResource &instres = *instances[meshindex].Resource();
            const unsigned __int64 meshesininst = instres.InstancesData().lods[0].nummeshes;
            for (unsigned __int64 meshidx = 0; meshidx < meshesininst; ++meshidx) {
                SGMeshRuntimeData rtdata;
                instres.GetMeshRuntimeData(meshidx, rtdata);
                const unsigned int numdrawcalls = rtdata.meshdata->numrenderparams;
                if (nummeshdrawcalls + numdrawcalls > maxmeshdraws)
                    break;
                CGMesh &mesh = sys->Meshes()[sysmeshidx++];
                for (unsigned __int64 i = 0; i < numdrawcalls; ++i) {
                    const CGRenderParams &params = rtdata.renderparams[i];
                    meshdrawcalldata.Grow();
                    SMeshDrawCallData &drawdata = meshdrawcalldata.GetLast();
                    drawdata.lookupidx = (sysidx * 10 + j) * numvisbuffers;
                    drawdata.indexstart = params.idxstart;
                    drawdata.indexcount = params.idxcount;
                }
                const unsigned int argsoffs = nummeshdrawcalls * drawcallstride;
                meshrender.AddInstanceMesh(mesh, instslot, sys->Parent().ViewportMask(), sys->EmissionData().sortpos, &meshdrawargs.args, argsoffs, drawcallstride, argstride, 0xffffffff);
                nummeshdrawcalls += numdrawcalls;
            }
            totalinstances += maxinstances;
        }
    }
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::UpdateGlobalForces()
{
    forcebuffercount = 0;
    if (!globalforces.Used())
        return;

    SGGPUPSysForcePacked *forces = globalforcebuff.Map<SGGPUPSysForcePacked>();
    const CGlobal<CGRenderer> renderer(0);
    C3Vector gridcenter(0.0f);
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx)
        gridcenter += renderer->GetViewInv(0, eRenderViewMono).Row3AsVec3();
    gridcenter /= (float)numviewports;
    const float r = kParticleForceGridSize * 0.5f;
    forcegridaabb.SetMin(gridcenter - C3Vector(r));
    forcegridaabb.SetMax(gridcenter + C3Vector(r));
    for (unsigned __int64 i = 0; i < globalforces.Used(); ++i) {
        const SGGPUPSysForce &force = *globalforces[i];
        if (force.forcetype == SGGPUPSysForce::eDisabled)
            continue;
        const float maxradius = CMath::Max(force.killradius, force.radius);
        const unsigned short mask = (unsigned short)(1 << force.filterid);
        if (CMath::FuzzyCmpLE(maxradius, 0.0f, 4.76837158e-07f) || CMath::FuzzyCmpEQ(force.magnitude, 0.0f, 4.76837158e-07f) || !mask)
            continue;
        const CSphere sphere(force.pos, maxradius);
        const C3Vector axis = force.endpos - force.pos;
        if (CMath::FuzzyCmpNE(axis.SquaredMag(), 0.0f, 4.76837158e-07f) ? forcegridaabb.Intersects(sphere, axis) : forcegridaabb.Intersects(sphere)) {
            const SGGPUPSysForcePacked packed(force);
            forces[forcebuffercount] = packed;
            ++forcebuffercount;
        }
    }
    globalforcebuff.Unmap();
}
}

namespace NRadEngine {

int CGGPUPSystemRenderer::Initialize() {
    CAllocator &allocator = CMemoryContext::System();
    CAllocator &gpuallocator = CMemoryContext::GpuStack();
    CArchive *archive = CGlobal<CArchive>::Instance();

    config = CGRenderConfig::ParticleConfig();
    spinlock.Create(allocator);

    {
        const CMemBlock *vssemantics[8] = {};
        const CMemBlock *dssemantics[2] = {};
        const CMemBlock *pssemantics[10] = {};
        RAD_RETURN_ON_ERROR(LoadShaders(computeshaders, 44, kComputeShaderNames, allocator, archive));
        RAD_RETURN_ON_ERROR(LoadShaders(vertexshaders, vssemantics, 8, kVertexShaderNames, allocator, archive));
        RAD_RETURN_ON_ERROR(LoadShaders(hullshaders, 2, kHullShaderNames, allocator, archive));
        RAD_RETURN_ON_ERROR(LoadShaders(domainshaders, dssemantics, 2, kDomainShaderNames, allocator, archive));
        MapPSInputSemantics(pssemantics, vssemantics);
        RAD_RETURN_ON_ERROR(LoadShaders(pixelshaders, 10, kPixelShaderNames, pssemantics, allocator, archive));
    }

    InitParticleType(ptypes[0], config.maxpointspriteparticles, config.maxpspritesystems, 8, gpuallocator, kParticleTypeNames[0]);
    InitParticleType(ptypes[1], config.maxbspriteparticles, config.maxbspritesystems, 27, gpuallocator, kParticleTypeNames[1]);
    InitParticleType(ptypes[2], config.maxmeshparticles, config.maxmeshsystems, 11, gpuallocator, kParticleTypeNames[2]);
    InitParticleType(ptypes[3], config.maxribbonparticles, config.maxribbonsystems, 9, gpuallocator, kParticleTypeNames[3]);

    sortedbsprites.InitConstruct(CGRenderConfig::MaxViewports(), 0, &allocator);
    sortedribbons.InitConstruct(CGRenderConfig::MaxViewports(), 0, &allocator);

    SGStructuredBufferInit globalforceinit(NULL, sizeof(SGGPUPSysForcePacked), 1024, 1, 0, 0, 0, 0, "Global particle force buffer");
    globalforcebuff.Initialize(globalforceinit, gpuallocator);
    SGTypedBufferInit globalforceidxinit;
    globalforceidxinit.numelements = 4096;
    globalforceidxinit.format = eR16eUINT;
    globalforceidxinit.computetarget = 1;
    globalforceidxinit.gpuwritable = 1;
    globalforceidxinit.name = "Global force index buffer";
    globalforceidxbuff.Initialize(globalforceidxinit, gpuallocator);
    SGTypedBufferInit globalforcegridinit;
    globalforcegridinit.numelements = 512;
    globalforcegridinit.format = eR16eUINT;
    globalforcegridinit.computetarget = 1;
    globalforcegridinit.gpuwritable = 1;
    globalforcegridinit.name = "Global force count grid";
    globalforcegridbuff.Initialize(globalforcegridinit, gpuallocator);

    CreateArgsBufferOut(pspritedrawargs, gpuallocator, 1, "Point sprite dispatch args");
    SGTypedBufferInit tempargsinit;
    tempargsinit.numelements = 4;
    tempargsinit.format = eR32eUINT;
    tempargsinit.gpuwritable = 1;
    tempargsinit.name = "Temp draw args";
    tempdrawargs.Initialize(tempargsinit, gpuallocator);

    SGStructuredBufferInit bspriteinit(NULL, 100, config.maxbspriteparticles, 0, 1, 0, 0, 0, "GPU bsprite buffer");
    bspritebuff.Initialize(bspriteinit, gpuallocator);
    const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
    const unsigned __int64 numdrawargbuffers = CGRenderConfig::VREnabled() && maxviewports > 1 ? 2 : 1;
    for (unsigned __int64 i = 0; i < numdrawargbuffers; ++i) {
        bspriteargs[i].args = CGSurfaceManager::CreateDrawIndexedIndirectArgs(0, 1, gpuallocator, NULL, config.maxbspritesystems, "GPU bsprite args buffer");
        bspriteargs[i].output = CGSurfaceManager::CreateBufferOutputFromIndirectArgs(bspriteargs[i].args);
    }
    static unsigned short indices[] = {0, 1, 2, 0, 2, 3, 0, 3, 4, 0, 4, 5, 0, 5, 6, 0, 6, 7};
    bspriteindexbuff.Initialize(CGRawIndexBuffer::eU16, 18, 0, kBSpriteIndexBufferName, indices, 0, gpuallocator);

    SGStructuredBufferInit meshpbuffinit(NULL, 92, config.maxmeshparticles, 0, 1, 0, 0, 0, "Mesh particle buffer");
    meshpbuff.Initialize(meshpbuffinit, gpuallocator);
    SGStructuredBufferInit meshinstbuffinit(NULL, 4, config.maxmeshparticles * CGDynInstanceRenderer::kInstanceDataDwords, 0, 1, 0, 0, 0, "Mesh particle instance data buffer");
    meshinstbuff.Initialize(meshinstbuffinit, gpuallocator);
    SGStructuredBufferInit meshprevxformbuffinit(NULL, 4, config.maxmeshparticles * CGDynInstanceRenderer::kTransformDataDwords, 0, 1, 0, 0, 0, "Mesh particle prev transform data buffer");
    meshprevxformbuff.Initialize(meshprevxformbuffinit, gpuallocator);

    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    SGTypedBufferInit meshindexbuffinit;
    meshindexbuffinit.numelements = config.maxmeshparticles * 10 * numvisbuffers;
    meshindexbuffinit.format = eR32eUINT;
    meshindexbuffinit.computetarget = 1;
    meshindexbuffinit.gpuwritable = 1;
    meshindexbuffinit.name = "Mesh particle instance index buffer";
    meshindexbuff[0].Initialize(meshindexbuffinit, gpuallocator);
    meshindexbuffinit.name = "Mesh particle instance index buffer (temp)";
    meshindexbuff[1].Initialize(meshindexbuffinit, gpuallocator);

    SGStructuredBufferInit meshgibuffinit;
    meshgibuffinit.numelements = config.maxmeshparticles * 10;
    meshgibuffinit.stride = CGDynInstanceRenderer::kGIBufferDataDwords * 4;
    meshgibuffinit.computetarget = 1;
    meshgibuffinit.gpuwritable = 1;
    meshgibuffinit.name = "Mesh particle instance GI buffer";
    meshgibuff.Initialize(meshgibuffinit, gpuallocator);

    SGTypedBufferInit meshinstcountbuffinit;
    meshinstcountbuffinit.numelements = config.maxmeshsystems * 10 * numvisbuffers;
    meshinstcountbuffinit.format = eR32eUINT;
    meshinstcountbuffinit.computetarget = 1;
    meshinstcountbuffinit.gpuwritable = 1;
    meshinstcountbuffinit.name = "Mesh particle instance count buffer";
    meshinstcountbuff.Initialize(meshinstcountbuffinit, gpuallocator);

    const unsigned int maxmeshdraws = MaxMeshDrawCalls(config);
    SGStructuredBufferInit meshdrawcalldatainit(NULL, sizeof(SMeshDrawCallData), maxmeshdraws, 1, 0, 0, 0, 0, "Mesh particle draw call data");
    meshdrawcalldatabuff.Initialize(meshdrawcalldatainit, gpuallocator);
    meshdrawcalldata.Init(maxmeshdraws, 0, CMemoryContext::CurrentPtr());

    meshargs.args = CGSurfaceManager::CreateDispatchIndirectArgs(0, 1, gpuallocator, NULL, config.maxmeshsystems, "Mesh particle args");
    meshargs.output = CGSurfaceManager::CreateBufferOutputFromIndirectArgs(meshargs.args);
    meshdrawargs.args = CGSurfaceManager::CreateDrawIndexedIndirectArgs(0, 1, gpuallocator, NULL, config.maxmeshsystems * 10 * numvisbuffers, "Mesh particle draw args");
    meshdrawargs.output = CGSurfaceManager::CreateBufferOutputFromIndirectArgs(meshdrawargs.args);
    meshrender.Initialize(meshinstbuff, meshprevxformbuff, meshindexbuff[0], meshgibuff, config.maxmeshsystems * 10, maxmeshdraws, gpuallocator);

    SGStructuredBufferInit ribbonpbuffinit(NULL, 28, config.maxribbonparticles, 0, 1, 0, 0, 0, "Ribbon particle buffer");
    ribbonpbuff.Initialize(ribbonpbuffinit, gpuallocator);
    SGTypedBufferInit ribbonidxoffsinit;
    ribbonidxoffsinit.numelements = config.maxribbonsystems;
    ribbonidxoffsinit.format = eR32eUINT;
    ribbonidxoffsinit.dynamic = 1;
    ribbonidxoffsinit.name = "Ribbon Index Offsets Buffer";
    ribbonidxoffsbuff.Initialize(ribbonidxoffsinit, gpuallocator);
    SGTypedBufferInit ribbonidxcountsinit;
    ribbonidxcountsinit.numelements = config.maxribbonsystems;
    ribbonidxcountsinit.format = eR32eUINT;
    ribbonidxcountsinit.computetarget = 1;
    ribbonidxcountsinit.gpuwritable = 1;
    ribbonidxcountsinit.name = "Ribbon Index Counts Buffer";
    ribbonidxcountbuff.Initialize(ribbonidxcountsinit, gpuallocator);
    SGTypedBufferInit ribbonidxinit;
    ribbonidxinit.numelements = config.maxribbonparticles;
    ribbonidxinit.format = eR32eUINT;
    ribbonidxinit.computetarget = 1;
    ribbonidxinit.gpuwritable = 1;
    ribbonidxinit.name = "Ribbon Index Buffer";
    ribbonidxbuffs[0].Initialize(ribbonidxinit, gpuallocator);
    ribbonidxinit.name = "Ribbon Index Buffer (temp)";
    ribbonidxbuffs[1].Initialize(ribbonidxinit, gpuallocator);
    SGTypedBufferInit ribbonsortkeyinit;
    ribbonsortkeyinit.numelements = config.maxribbonparticles;
    ribbonsortkeyinit.format = eR32eUINT;
    ribbonsortkeyinit.computetarget = 1;
    ribbonsortkeyinit.gpuwritable = 1;
    ribbonsortkeyinit.name = "Ribbon Sort Key Buffer";
    ribbonsortkeybuffs[0].Initialize(ribbonsortkeyinit, gpuallocator);
    ribbonsortkeyinit.name = "Ribbon Sort Key Buffer (temp)";
    ribbonsortkeybuffs[1].Initialize(ribbonsortkeyinit, gpuallocator);
    SGStructuredBufferInit ribbonvertinit(NULL, 36, config.maxribbonparticles * 12, 0, 1, 0, 0, 0, "Ribbon particle vert buffer");
    ribbonvertbuff.Initialize(ribbonvertinit, gpuallocator);
    ribbonargs.args = CGSurfaceManager::CreateDispatchIndirectArgs(0, 1, gpuallocator, NULL, config.maxribbonsystems, "Ribbon particle args");
    ribbonargs.output = CGSurfaceManager::CreateBufferOutputFromIndirectArgs(ribbonargs.args);
    for (unsigned __int64 i = 0; i < numdrawargbuffers; ++i) {
        ribbondrawargs[i].args = CGSurfaceManager::CreateDrawIndirectArgs(0, 1, gpuallocator, NULL, config.maxribbonsystems, "Ribbon particle draw args");
        ribbondrawargs[i].output = CGSurfaceManager::CreateBufferOutputFromIndirectArgs(ribbondrawargs[i].args);
    }

    SGStructuredBufferInit pspriteinit(NULL, 36, config.maxpointspriteparticles, 0, 1, 1, 0, 0, "GPU point sprite buffer");
    pspritebuffer.Initialize(pspriteinit, gpuallocator);
    disabled = 0;

    SGConstantBufferInit cbinit;
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    cbinit.slot = eUpdatePerDraw;
    cbinit.size = sizeof(SUpdateBlockConstants);
    updateblockcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SUpdateConstants);
    updatecbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SEmitConstants);
    emitcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SEmitBSpriteConstants);
    emitbspritecbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SUpdateBSpriteConstants);
    updatebspritecbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SBSpriteDrawConstants);
    bspritedrawcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SBSpriteGlobalConstants);
    cbinit.slot = eUpdateDynamicSH;
    bspriteglobalcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SPointSpriteConstants);
    cbinit.slot = eUpdatePerDraw;
    pspritecbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SMeshEmitConstants);
    meshemitcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SMeshUpdateConstants);
    meshupdatecbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SMeshVisConstants);
    meshviscbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SMeshGIConstants);
    meshgicbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SMeshArgsConstants);
    meshargcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SMergeSortConstants);
    mergesortcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SMeshInstanceConstants);
    meshinstcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SRibbonEmitConstants);
    ribbonemitcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SRibbonUpdateConstants);
    ribbonupdatecbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SRibbonVertConstants);
    ribbonvertcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SRibbonDrawConstants);
    ribbondrawcbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SBinForcesConstants);
    binpforcecbuffer.Initialize(cbinit, gpuallocator);
    updatesubconsts.Initialize(gpuallocator, eTemporary);
    permtable.Initialize(gpuallocator);

    CGS::InitializeComputeContext(cctxt, 0x200000, "Particle compute context", NULL, 0);
    updatefence.Initialize(CMemoryContext::Shared(), 0, "GPU Particle Update");
    renderfence.Initialize(CMemoryContext::Shared(), 0, "GPU Particle Render");
    updatefenceval = 0;
    renderfenceval = 0;
    return 0;
}
}

namespace NRadEngine {

int CGGPUPSystemRenderer::Shutdown() {
    meshrender.Shutdown();

    DestroyShaders(computeshaders, 44);
    DestroyShaders(vertexshaders, 8);
    DestroyShaders(hullshaders, 2);
    DestroyShaders(domainshaders, 2);
    DestroyShaders(pixelshaders, 10);

    for (unsigned __int64 i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        ptypes[i].instances.Reset();
        ptypes[i].constants.Shutdown();
        ptypes[i].pbuffer.Shutdown();
        ptypes[i].blockheaderbuff.Shutdown();
        ptypes[i].freeblockbuff.Shutdown();
        ptypes[i].usedblockbuff.Shutdown();
        ptypes[i].blocklistbuff.Shutdown();
        ptypes[i].pcountbuff.Shutdown();
        ptypes[i].pcountcopybuff.Shutdown();
        ptypes[i].subemitterbuff.Shutdown();
        CGSurfaceManager::DestroyTexture(ptypes[i].quantizertexture, 0, 1);
        ptypes[i].stagingtextures.Shutdown();
        CGSurfaceManager::DestroyIndirectArgs(ptypes[i].updateargs);
        ptypes[i].maxparticles = 0;
        ptypes[i].numquantizers = 0;
    }

    for (unsigned __int64 i = 0; i < sortedbsprites.Used(); ++i)
        CMemory::Destruct(&sortedbsprites[i]);
    sortedbsprites.Reset(0);
    for (unsigned __int64 i = 0; i < sortedribbons.Used(); ++i)
        CMemory::Destruct(&sortedribbons[i]);
    sortedribbons.Reset(0);

    globalforcebuff.Shutdown();
    globalforceidxbuff.Shutdown();
    globalforcegridbuff.Shutdown();
    DestroyArgsBufferOut(pspritedrawargs);
    tempdrawargs.Shutdown();
    bspritebuff.Shutdown();
    for (unsigned __int64 i = 0; i < 2; ++i)
        DestroyArgsBufferOut(bspriteargs[i]);
    bspriteindexbuff.Shutdown(kBSpriteIndexBufferName);

    meshpbuff.Shutdown();
    meshinstbuff.Shutdown();
    meshprevxformbuff.Shutdown();
    meshindexbuff[0].Shutdown();
    meshindexbuff[1].Shutdown();
    meshgibuff.Shutdown();
    meshinstcountbuff.Shutdown();
    meshdrawcalldatabuff.Shutdown();
    meshdrawcalldata.Reset(0);
    DestroyArgsBufferOut(meshargs);
    CGSurfaceManager::DestroyBufferOutput(meshdrawargs.output);
    CGSurfaceManager::DestroyIndirectArgs(meshdrawargs.args);

    ribbonpbuff.Shutdown();
    ribbonidxoffsbuff.Shutdown();
    ribbonidxcountbuff.Shutdown();
    ribbonidxbuffs[0].Shutdown();
    ribbonidxbuffs[1].Shutdown();
    ribbonsortkeybuffs[0].Shutdown();
    ribbonsortkeybuffs[1].Shutdown();
    ribbonvertbuff.Shutdown();
    DestroyArgsBufferOut(ribbonargs);
    for (unsigned __int64 i = 0; i < 2; ++i)
        DestroyArgsBufferOut(ribbondrawargs[i]);

    pspritebuffer.Shutdown();
    updateblockcbuffer.Shutdown();
    updatecbuffer.Shutdown();
    emitcbuffer.Shutdown();
    emitbspritecbuffer.Shutdown();
    updatebspritecbuffer.Shutdown();
    bspritedrawcbuffer.Shutdown();
    bspriteglobalcbuffer.Shutdown();
    pspritecbuffer.Shutdown();
    meshemitcbuffer.Shutdown();
    meshupdatecbuffer.Shutdown();
    meshviscbuffer.Shutdown();
    meshgicbuffer.Shutdown();
    meshargcbuffer.Shutdown();
    mergesortcbuffer.Shutdown();
    meshinstcbuffer.Shutdown();
    ribbonemitcbuffer.Shutdown();
    ribbonupdatecbuffer.Shutdown();
    ribbonvertcbuffer.Shutdown();
    ribbondrawcbuffer.Shutdown();
    binpforcecbuffer.Shutdown();
    updatesubconsts.Shutdown();
    permtable.Shutdown();
    CGS::ShutdownComputeContext(cctxt);
    updatefence.Shutdown();
    renderfence.Shutdown();
    spinlock.Destroy();
    return 0;
}
}

namespace NRadEngine {

unsigned int CGGPUPSystemRenderer::AddPSystem(CGGPUPSystem &psysinst)
{
    CSpinLocker _locker(spinlock, 0, 1);
    SParticleType &ptype = ptypes[psysinst.ParticleType()];
    const unsigned int warmup = psysinst.EmissionData().warmuptotal > 0;
    if (warmup) {
        ptype.constants.KillParticles(psysinst.ConstantsID(), 1);
        if (ptype.warmups.Used() == 16)
            return 0;
    }
    const unsigned __int64 constantsid = ptype.constants.AddOrUpdateSystem(psysinst, randseed);
    if (constantsid == (unsigned __int64)-1)
        return 0;
    ptype.instances.Grow(&psysinst);
    if (warmup)
        ptype.warmups.Grow(&psysinst);
    return 1;
}
}

namespace NRadEngine {
unsigned int CGGPUPSystemRenderer::RemovePSystem(CGGPUPSystem &psysinst)
{
    CSpinLocker _locker(spinlock, 0, 1);
    SParticleType &ptype = ptypes[psysinst.ParticleType()];
    unsigned int found = 0;
    for (unsigned __int64 i = 0; i < ptype.instances.Used(); ++i) {
        if (ptype.instances[i] == &psysinst) {
            const unsigned __int64 last = ptype.instances.Used() - 1;
            ptype.instances[i] = ptype.instances[last];
            ptype.instances.SetUsed(last, 0);
            found = 1;
            break;
        }
    }
    switch (psysinst.ParticleType()) {
    case CGGPUPSystem::eMesh:
        for (const CGMesh &mesh : psysinst.Meshes())
            meshrender.RemoveMesh(mesh);
        break;
    case CGGPUPSystem::eBillboardSprites:
        for (CTable<CGGPUPSystem *> &systems : sortedbsprites) {
            for (unsigned __int64 i = 0; i < systems.Used(); ++i) {
                if (systems[i] == &psysinst) {
                    if (psysinst.SystemData().flags.True(0x40))
                        --numloresbsprites;
                    else
                        --numhiresbsprites;
                    systems.Remove(i, 1);
                    --i;
                }
            }
        }
        break;
    case CGGPUPSystem::eRibbon:
        for (CTable<CGGPUPSystem *> &systems : sortedribbons) {
            for (unsigned __int64 i = 0; i < systems.Used(); ++i) {
                if (systems[i] == &psysinst) {
                    if (psysinst.SystemData().flags.True(0x40))
                        --numloresribbons;
                    else
                        --numhiresribbons;
                    systems.Remove(i, 1);
                    --i;
                }
            }
        }
        break;
    }
    return found;
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::AddLight(CGLightInstance *light)
{
    lights.Grow(light);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::AddForce(SGGPUPSysForce *force)
{
    CSpinLocker _locker(spinlock, 0, 1);
    globalforces.Grow(&force);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::OnSimulation(float elapsedtime_)
{
    elapsedtime = Paused() ? 0.0f : elapsedtime_;
    for (CTable<CGGPUPSystem *> &systems : sortedbsprites)
        systems.SetUsed(0, 0);
    for (CTable<CGGPUPSystem *> &systems : sortedribbons)
        systems.SetUsed(0, 0);
    systemssorted = 0;
    for (int i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        ptype.instances.SetUsed(0, 0);
        ptype.emitlist.SetUsed(0, 0);
        ptype.subemitlist.SetUsed(0, 0);
        ptype.warmups.SetUsed(0);
        ptype.constants.Update(elapsedtime);
    }
    globalforces.SetUsed(0, 0);
}
}

namespace NRadEngine {
unsigned __int64 CGGPUParticleConstantState::Used() const { return freeconstants.Used(); }
void CGGPUPSystemRenderer::OnSimulationAfter()
{
    for (unsigned __int64 i = 0; i < CGGPUPSystem::eNumParticleTypes; ++i) {
        SParticleType &ptype = ptypes[i];
        ptype.enabled = ptype.constants.Used() > 0 ? 1 : 0;
        if (!ptype.enabled)
            continue;

        for (CGGPUPSystem *sys : ptype.instances) {
            if (!sys->Visible() || sys->EmissionData().numparticles == 0)
                continue;
            const CGGPUPSystem *supersys = sys->SuperSystem();
            if (!supersys) {
                ptype.emitlist.Grow(sys);
            } else {
                const SParticleType &superptype = ptypes[supersys->ParticleType()];
                if (superptype.constants.ConstantsIDValid(supersys->ConstantsID()))
                    ptype.subemitlist.Grow(sys);
                else
                    ptype.constants.Constants(sys->ConstantsID()).emitcount = 0;
            }
        }
        for (CGGPUPSystem *sys : ptype.warmups)
            sys->SetWarmedUp(1);
    }

    if (logdelay > 0)
        --logdelay;
    auto checkovercommit = [this](unsigned __int64 type) -> unsigned int {
        SParticleType &ptype = ptypes[type];
        unsigned int total = 0;
        for (unsigned __int64 sysidx = 0; sysidx < ptype.instances.Used(); ++sysidx) {
            const CGGPUPSystem *sys = ptype.instances[sysidx];
            const unsigned int numparticles = CalcNumBlocks(sys->MaxEffectiveParticles()) * 32;
            total += numparticles;
            if (total > ptype.maxparticles) {
                if (logdelay == 0)
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "There is not enough space in the %s buffer to hold all systems' max particles. Some particles will be disappearing.\nDouble-check system maxes to be sure you're not wasting space.", kParticleTypeNames[type]); } while (0);
                ptype.instances.SetUsed(sysidx, 0);
                return 1;
            }
        }
        return 0;
    };
    unsigned int overcommitted = checkovercommit(CGGPUPSystem::eMesh);
    overcommitted |= checkovercommit(CGGPUPSystem::eRibbon);
    if (overcommitted)
        logdelay = 20;
    UpdateMeshDrawData();
}
}

namespace NRadEngine {

void CGGPUPSystemRenderer::UploadConstants()
{
    for (SParticleType &ptype : ptypes) {
        if (!ptype.enabled)
            continue;
        ptype.constants.UploadToGPU();
        if (!Paused())
            ptype.constants.ClearKillFlags();
    }
    UpdateGlobalForces();
    if (!IsRenderDisabled())
        ComputeSimulation();
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::UpdateFinished()
{
    if (Paused()) {
        elapsedtime = 0.0f;
        if (clearbuffers) {
            OnSimulation(0.0f);
            OnSimulationAfter();
        }
    }
    if (!systemssorted) {
        SParticleType &bsprites = ptypes[CGGPUPSystem::eBillboardSprites];
        SortParticleSystems(bsprites.instances, sortedbsprites, numhiresbsprites, numloresbsprites);
        SParticleType &ribbons = ptypes[CGGPUPSystem::eRibbon];
        SortParticleSystems(ribbons.instances, sortedribbons, numhiresribbons, numloresribbons);
        systemssorted = 1;
    }
    if (meshdrawcalldata.Used()) {
        const unsigned __int64 size = meshdrawcalldata.Used() * sizeof(SMeshDrawCallData);
        meshdrawcalldatabuff.MapAndSetData(meshdrawcalldata.Get(), size);
    }
    meshrender.UpdateFinished(1);
    lights.SetUsed(0, 0);
}
}

namespace NRadEngine {
int CGGPUPSystemRenderer::LoadShaders(CGStandaloneShader<SGComputeShader> *shaders, unsigned int num, const CSymbol64 names[], CAllocator &alloc, CArchive *archive) {
    for (unsigned int i = 0; i < num; ++i) {
        RAD_RETURN_ON_ERROR(shaders[i].Initialize(names[i], archive, alloc, 0));
    }
    return 0;
}
int CGGPUPSystemRenderer::LoadShaders(CGStandaloneShader<SGVertexShader> *shaders, const CMemBlock **vssemantics, unsigned int num, const CSymbol64 names[], CAllocator &alloc, CArchive *archive) {
    for (unsigned int i = 0; i < num; ++i) {
        RAD_RETURN_ON_ERROR(shaders[i].Initialize(names[i], archive, alloc, 0));
        vssemantics[i] = shaders[i].Semantics();
    }
    return 0;
}
int CGGPUPSystemRenderer::LoadShaders(CGStandaloneShader<SGHullShader> *shaders, unsigned int num, const CSymbol64 names[], CAllocator &alloc, CArchive *archive) {
    for (unsigned int i = 0; i < num; ++i) {
        RAD_RETURN_ON_ERROR(shaders[i].Initialize(names[i], archive, alloc, 0));
    }
    return 0;
}
int CGGPUPSystemRenderer::LoadShaders(CGStandaloneShader<SGDomainShader> *shaders, const CMemBlock **dssemantics, unsigned int num, const CSymbol64 names[], CAllocator &alloc, CArchive *archive) {
    for (unsigned int i = 0; i < num; ++i) {
        RAD_RETURN_ON_ERROR(shaders[i].Initialize(names[i], archive, alloc, dssemantics[i]));
        dssemantics[i] = shaders[i].Semantics();
    }
    return 0;
}
int CGGPUPSystemRenderer::LoadShaders(CGStandaloneShader<SGPixelShader> *shaders, unsigned int num, const CSymbol64 names[], const CMemBlock **semantics, CAllocator &alloc, CArchive *archive) {
    for (unsigned int i = 0; i < num; ++i) {
        RAD_RETURN_ON_ERROR(shaders[i].Initialize(names[i], archive, alloc, semantics[i]));
    }
    return 0;
}
void CGGPUPSystemRenderer::BeginRender(SGThreadContext &context) {
    if (IsRenderDisabled())
        return;
    CGRawInterface::WaitFenceGPU(context, updatefence, updatefenceval);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::EndRender(SGThreadContext &context)
{
    if (IsRenderDisabled())
        return;
    ++renderfenceval;
    CGRawInterface::SignalFence(context, renderfence, renderfenceval);
}
}

namespace NRadEngine {
#ifdef LEQ_ANDROID
unsigned int CGGPUPSystemRenderer::DrawsLowRes() const { return numloresbsprites || numloresribbons || ptypes[CGGPUPSystem::ePointSprites].enabled; }
#endif
void CGGPUPSystemRenderer::RenderPointSprites(SGThreadContext &context, C2Vector invviewportdims, unsigned __int64 vpidx)
{
    if (IsRenderDisabled() || !ptypes[CGGPUPSystem::ePointSprites].enabled)
        return;

    RenderUpdatePointSprites(context, vpidx);
    SGMarker(context, "Render Point Sprites");
    SParticleType &ptype = ptypes[CGGPUPSystem::ePointSprites];
    const SGVertexShader &vshader = GetVertexShader(0);
    const SGPixelShader &pshader = GetPixelShader(0);
    CGRawInterface::SetVertexShader(context, vshader);
    CGRawInterface::SetPixelShader(context, pshader);
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::SetPrimitiveType(context, eTriangles);

    SPointSpriteConstants renderconsts;
    CGlobal<CGFullScreenEffectSettings> settings(0);
    const CGlobal<CGEngineResources> engineresources(0);
    unsigned int forceopaque = 0;
#ifndef GoldMaster_
    forceopaque = CGlobal<CGDebugRenderOptions>::Instance_().Wireframe();
#endif
    renderconsts.k_bokeh_max_size = settings->lensbokeh.maxsize;
    renderconsts.k_inverse_viewport_dimensions = invviewportdims;
    renderconsts.k_forceopaque = forceopaque;
    const CGTexture &bokehtexture = engineresources->BokehTexture(7);
    CGRawInterface::SetVSInputBuffers(context, pspritebuffer.BufferInput(), ptype.constants.ConstantInputBuffer(), 0, 0, 0);
    CGRawInterface::SetPSInputTextures(context, *bokehtexture.Texture(), 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearClampSampler(), 0);
    pspritecbuffer.MapAndSetData(renderconsts);
    pspritecbuffer.ConstantBufferBind(context, 17);
    CGRawInterface::DrawIndirect(context, pspritedrawargs.args, 0);
    CGRawInterface::UnbindVSInputs(context, 2, 0, 0);
    CGRawInterface::UnbindPSInputs(context, 1);
    CGDrawDataBase::ResetCachedState();
}
}

namespace NRadEngine {
extern const CSymbol64 kLowResDepth;
class CGLevelCache;
void CGGPUPSystemRenderer::RenderBillboardSprites(unsigned __int64 viewportidx, SGThreadContext &context, unsigned int lowres) {
    if (IsRenderDisabled())
        return;
    SParticleType &ptype = ptypes[CGGPUPSystem::eBillboardSprites];
    if (!ptype.enabled || (lowres && !numloresbsprites) || (!lowres && !numhiresbsprites))
        return;

    const char *markername = lowres ? "GPU particle billboard sprites (low res)" : "GPU particle billboard sprites (high res)";
    SGMarker marker(context, markername);
    CGRawInterface::UnbindIAResources(context);
    const CGlobal<CGComputeLighting> clighting(0);
    const CGlobal<CGFullScreenEffectSettings> fssettings(0);
    const CGlobal<CGEngineResources> engres(0);
    const CGlobal<CGShadowMapPool> shadowpool(0);
    const CGlobal<CGLevelCache> levelcache(0);
    const CGlobal<CGRenderTargetManager> rtmgr(0);
    const CGlobal<CGRenderer> renderer(0);
    const C3Vector eyepos = renderer->GetViewInv(viewportidx, eRenderViewMono).Row3AsVec3();
    RAD_ASSERT(clighting.ConstInstance());
    RAD_ASSERT(fssettings.ConstInstance());
    RAD_ASSERT(engres.ConstInstance());
    RAD_ASSERT(shadowpool.ConstInstance());
    RAD_ASSERT(levelcache.ConstInstance());
    RAD_ASSERT(rtmgr.ConstInstance());
    const SGTexture *depth = rtmgr->FindTexture(kLowResDepth);
    RAD_ASSERT(depth);

    SBSpriteGlobalConstants globalconsts;
    const CFixedTable<SGIrradianceTexture, 32> &irradiancetextures = clighting->IrradianceTextures();
    const CAmbientParams &amb = fssettings->ambient;
    unsigned int forceopaque = 0;
#ifndef GoldMaster_
    forceopaque = CGlobal<CGDebugRenderOptions>::Instance_().Wireframe();
#endif
    globalconsts.k_numirradiancetextures = (unsigned int)irradiancetextures.Used();
    if (amb.enableparticletint)
        globalconsts.k_irradiancetint = amb.particletint * amb.particleintensity;
    else
        globalconsts.k_irradiancetint = amb.irradiancetint * amb.irradianceintensity;
    globalconsts.k_numpointlights = clighting->GetNumParticleLights(ePointLight, viewportidx);
    globalconsts.k_numdirlights = clighting->GetNumParticleLights(eDirectionalLight, viewportidx);
    globalconsts.k_numspotlights = clighting->GetNumParticleLights(eSpotLight, viewportidx);
    globalconsts.k_forceopaque = forceopaque;
    unsigned int shadowbakemask = 0;
    unsigned int shmask = 0;
    for (unsigned __int64 i = 0; i < irradiancetextures.Used(); ++i) {
        globalconsts.k_irradiancemtx[i] = irradiancetextures[i].invtransform;
        globalconsts.k_irradiancehalfdims[i] = C4Vector(irradiancetextures[i].halfdims, 0.0f);
        if (irradiancetextures[i].bakeddirlightshadow)
            shadowbakemask |= 1 << i;
        if (irradiancetextures[i].sh)
            shmask |= 1 << i;
    }
    globalconsts.k_shadowbakemask = shadowbakemask;
    globalconsts.k_shmask = shmask;

    const SGBufferInput &lights = clighting->GetParticleLightBufferInput();
    const SGBufferInput &primarydirlights = clighting->GetSortedIrradianceDirLightsBufferInput();
    const SGTexture &shadowmap = shadowpool->ShadowMapTexture();
    const SGTexture &shadowmapcascade = shadowpool->CascadeMapTexture();
    const SGTexture &scattermap = engres->GetDiffuseScatterMap();
    const SGTexture &fogramp = engres->Fog().Texture();
    const SGSamplerState &shadowsampler = CGRawInterface::ShadowCompareSampler();
    const SGSamplerState &clampsampler = CGRawInterface::LinearClampSampler();
    const SGSamplerState &wrapsampler = CGRawInterface::LinearWrapSampler();
    bspriteglobalcbuffer.MapAndSetData(globalconsts);

    unsigned int tess = 0;
    unsigned __int64 start = lowres ? 0 : numloresbsprites;
    unsigned __int64 count = lowres ? numloresbsprites : numhiresbsprites;
    for (unsigned __int64 i = 0; i < count; ++i) {
        CGGPUPSystem *sys = sortedbsprites[viewportidx][start + i];
        const SGGPUPSystemData &sysdata = sys->SystemData();
        if (sys->HideParticles())
            continue;
        if (!(sys->Parent().ViewportMask() & (1 << viewportidx)))
            continue;
        const CGGPUParticleEffectInstance &effect = sys->Parent();
        unsigned int sysidx = (unsigned int)sys->ConstantsID();
        unsigned int lit = sysdata.flags.True(0x40000);
        const CGTexture *diffusetex = sys->DiffuseTexture();
        const CGTexture *normaltex = sys->NormalTexture();
        const CGTexture *spectex = sys->SpecularTexture();
        const CGTexture *emissivetex = sys->EmissiveTexture();
        const CGTexture *flowmaptex = sys->FlowMapTexture();
        if (!diffusetex)
            continue;

        unsigned int enablespec = lit && spectex && normaltex ? 1 : 0;
        unsigned int enableemissive = emissivetex ? 1 : 0;
        unsigned int enableflowmap = flowmaptex ? 1 : 0;
        CTransfQS worldxform = effect.Transform();
        unsigned __int64 probeidx = 0xffffffffffffffff;
        const SGProbeResources *proberes = effect.GetReflectionProbes(probeidx);
        if (!proberes)
            proberes = CGReflectionProbes::GetDefaultProbeBinding(probeidx);
        RAD_ASSERT(proberes);
        proberes->boundingboxes->ConstantBufferBind(context, 16);

        unsigned int lasttess = tess;
        tess = lit && !enablespec && sysdata.billboard.maxtessf > 1.0f ? 1 : 0;
        if (tess && sysdata.billboard.tesscutoff > 0.0f) {
            float cutoffsq = sysdata.billboard.tesscutoff;
            cutoffsq *= cutoffsq;
            const SGGPUParticleVisBox &visbox = effect.EffectData().VisibilityBox();
            float distsq = (visbox.offset * worldxform - eyepos).SquaredMag();
            tess &= distsq < cutoffsq ? 1 : 0;
        }
        CGRawInterface::SetPrimitiveType(context, tess ? ePatchList3 : eTriangles);
        const SGVertexShader &vs = GetBSpriteVS(tess, enablespec, enableflowmap);
        const SGHullShader *hs = NULL;
        const SGDomainShader *ds = NULL;
        const SGPixelShader &ps = GetBSpritePS(enablespec, enableemissive, enableflowmap);
        if (tess) {
            if (!lasttess)
                CGRawInterface::SetActiveShaderStages(context, 1, 0);
            hs = &GetHullShader(enableflowmap ? 1 : 0);
            ds = &GetDomainShader(enableflowmap ? 1 : 0);
            const unsigned int hightess = sysdata.billboard.maxtessf >= 7.0f ? 1 : 0;
            CGRawInterface::SetTessellationShaders(context, vs, *hs, *ds, hightess);
        } else {
            if (lasttess) {
                CGRawInterface::UnbindTessellationShaders(context);
                CGRawInterface::SetActiveShaderStages(context, 0, 0);
            }
            CGRawInterface::SetVertexShader(context, vs);
        }
        CGRawInterface::SetPixelShader(context, ps);

        SBSpriteDrawConstants drawconsts;
        worldxform.SetS(C3Vector::one);
        worldxform.ToMatrix(drawconsts.k_world);
        drawconsts.k_systemidx = sysidx;
        drawconsts.k_probeidx = (unsigned int)probeidx;
        drawconsts.k_reversespawnorder = sysdata.billboard.sortorder == SGGPUPSystemData::eReverseSpawnOrder ? 1 : 0;

        const unsigned __int64 idxineffect = sys->IndexInEffect();
        const SGBufferInput shapebuffer = sys->Parent().ShapeOffsetBuffers()[idxineffect].BufferInput();
        CGRawInterface::SetVSInputBuffers(context, shapebuffer, 6, tess, 0);
        CGRawInterface::SetVSInputBuffers(context, ptype.constants.ConstantInputBuffer(), bspritebuff.BufferInput(), ptype.pcountbuff.BufferInput(), ptype.blocklistbuff.BufferInput(), lights, 7, tess, 0);
        CGRawInterface::SetVSInputBuffers(context, primarydirlights, 12, tess, 0);
        CGRawInterface::SetVSInputTextures(context, shadowmap, shadowmapcascade, *depth, scattermap, fogramp, 13, tess, 0);
        CGRawInterface::SetVSSamplers(context, shadowsampler, clampsampler, wrapsampler, 0, tess, 0);
        const SGTexture &dummy3d = engres->GetDefault3DTexture();
        for (unsigned int i = 0; i < 32; ++i) {
            const SGTexture &tex = i < irradiancetextures.Used() ? *irradiancetextures[i].diffusetexture : dummy3d;
            const SGTexture &dirlightshadow = i < irradiancetextures.Used() ? *irradiancetextures[i].dirlightshadow : dummy3d;
            const SGTexture &lightshadow = i < irradiancetextures.Used() ? *irradiancetextures[i].lightshadow : dummy3d;
            CGRawInterface::SetVSInputTextures(context, tex, i + 20, tess, 0);
            CGRawInterface::SetVSInputTextures(context, dirlightshadow, i + 52, tess, 0);
            CGRawInterface::SetVSInputTextures(context, lightshadow, i + 84, tess, 0);
        }
        if (tess) {
            CGRawInterface::SetHSInputBuffers(context, ptype.constants.ConstantInputBuffer(), 7);
            CGRawInterface::SetDSInputBuffers(context, ptype.constants.ConstantInputBuffer(), bspritebuff.BufferInput(), ptype.pcountbuff.BufferInput(), ptype.blocklistbuff.BufferInput(), lights, 7, 0);
            CGRawInterface::SetDSInputBuffers(context, primarydirlights, 12, 0);
            CGRawInterface::SetDSInputTextures(context, shadowmap, shadowmapcascade, *depth, scattermap, fogramp, 13, 0);
            CGRawInterface::SetDSSamplers(context, shadowsampler, clampsampler, wrapsampler, 0, 0);
            for (unsigned int i = 0; i < 32; ++i) {
                const SGTexture &tex = i < irradiancetextures.Used() ? *irradiancetextures[i].diffusetexture : dummy3d;
                const SGTexture &dirlightshadow = i < irradiancetextures.Used() ? *irradiancetextures[i].dirlightshadow : dummy3d;
                const SGTexture &lightshadow = i < irradiancetextures.Used() ? *irradiancetextures[i].lightshadow : dummy3d;
                CGRawInterface::SetDSInputTextures(context, tex, i + 20, tess);
                CGRawInterface::SetDSInputTextures(context, dirlightshadow, i + 52, tess);
                CGRawInterface::SetDSInputTextures(context, lightshadow, i + 84, tess);
            }
        }
        CGRawInterface::SetPSInputBuffers(context, ptype.constants.ConstantInputBuffer(), bspritebuff.BufferInput(), ptype.pcountbuff.BufferInput(), ptype.blocklistbuff.BufferInput(), lights, 7);
        CGRawInterface::SetPSInputBuffers(context, primarydirlights, 12);
        CGRawInterface::SetPSInputTextures(context, shadowmap, shadowmapcascade, *depth, scattermap, fogramp, 13);
        CGRawInterface::SetPSInputTextures(context, *diffusetex->Texture(), 0);
        if (enablespec) {
            CGRawInterface::SetPSInputTextures(context, *normaltex->Texture(), *spectex->Texture(), 1);
            CGRawInterface::SetPSInputTextures(context, proberes->cubemaps, 5);
        }
        if (enableemissive)
            CGRawInterface::SetPSInputTextures(context, *emissivetex->Texture(), 3);
        if (enableflowmap)
            CGRawInterface::SetPSInputTextures(context, *flowmaptex->Texture(), 4);
        CGRawInterface::SetPSSamplers(context, shadowsampler, clampsampler, wrapsampler, 0);

        unsigned int shadermask = 17;
        if (tess)
            shadermask |= 6;
        bspritedrawcbuffer.MapAndSetData(drawconsts);
        bspritedrawcbuffer.ConstantBufferBind(context, shadermask);
        bspriteglobalcbuffer.ConstantBufferBind(context, shadermask);
        {
            const __int64 argsidx = CGRenderConfig::VREnabled() && viewportidx > 0 ? 1 : 0;
            CGRawInterface::DrawIndexedIndirect(context, bspriteargs[argsidx].args, bspriteindexbuff.Internal(), 2, (sysdata.billboard.numshapeverts - 2) * 3, static_cast<unsigned int>(sysidx * 20ull));
        }
        CGRawInterface::UnbindVSInputs(context, 116, tess, 0);
        CGRawInterface::UnbindPSInputs(context, 20);
        if (tess) {
            CGRawInterface::UnbindHSInputs(context, 9);
            CGRawInterface::UnbindDSInputs(context, 116, 0);
        }
    }
    if (tess) {
        CGRawInterface::UnbindTessellationShaders(context);
        CGRawInterface::SetActiveShaderStages(context, 0, 0);
    }
    CGDrawDataBase::ResetCachedState();
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderRibbons(unsigned __int64 viewportidx, SGThreadContext &context, unsigned int lowres)
{
    if (IsRenderDisabled())
        return;
    SParticleType &ptype = ptypes[CGGPUPSystem::eRibbon];
    if (!ptype.enabled)
        return;
    if (lowres)
        RenderUpdateRibbonVerts(context, ptype, viewportidx);
    if ((lowres && !numloresribbons) || (!lowres && !numhiresribbons))
        return;

    SGMarker marker(context, lowres ? "GPU particle ribbons (low res)" : "GPU particle ribbons (high res)");
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::SetPrimitiveType(context, eTriangles);
    unsigned int forceopaque = 0;
#ifndef GoldMaster_
    forceopaque = CGlobal<CGDebugRenderOptions>::Instance_().Wireframe();
#endif
    const unsigned __int64 start = lowres ? 0 : numloresribbons;
    const unsigned __int64 count = lowres ? numloresribbons : numhiresribbons;
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned __int64 index = start + i;
        CGGPUPSystem *sys = sortedribbons[viewportidx][index];
        if (sys->HideParticles())
            continue;
        if (!(sys->Parent().ViewportMask() & (1 << viewportidx)))
            continue;
        const unsigned int sysidx = (unsigned int)sys->ConstantsID();
        const CGTexture *diffusetex = sys->DiffuseTexture();
        if (!diffusetex)
            continue;

        const SGVertexShader &vshader = GetVertexShader(7);
        const SGPixelShader &pshader = GetPixelShader(9);
        CGRawInterface::SetVertexShader(context, vshader);
        CGRawInterface::SetPixelShader(context, pshader);
        SRibbonDrawConstants drawconsts;
        drawconsts.k_systemidx = sysidx;
        drawconsts.k_forceopaque = forceopaque;
        ribbondrawcbuffer.MapAndSetData(drawconsts);
        ribbondrawcbuffer.ConstantBufferBind(context, 17);
        CGRawInterface::SetVSInputBuffers(context, ptype.constants.ConstantInputBuffer(), ribbonvertbuff.BufferInput(), ribbonidxoffsbuff.BufferInput(), 0, 0, 0);
        CGRawInterface::SetPSInputBuffers(context, ptype.constants.ConstantInputBuffer(), 0);
        CGRawInterface::SetPSInputTextures(context, *diffusetex->Texture(), 3);
        CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearWrapSampler(), 0);
        const unsigned int argsidx = CGRenderConfig::VREnabled() && viewportidx > 0;
        CGRawInterface::DrawIndirect(context, ribbondrawargs[argsidx].args, sysidx * 16);
        CGRawInterface::UnbindVSInputs(context, 3, 0, 0);
        CGRawInterface::UnbindPSInputs(context, 3);
    }
    CGDrawDataBase::ResetCachedState();
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderMeshes(const SRenderContext &context) const
{
    if (IsRenderDisabled())
        return;
    C44Matrix transform;
    transform.Identity();
    SGMeshRenderContext meshrendercontext(*context.collector, transform, 0);
    meshrender.Render(meshrendercontext);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderMeshShadows(const SRenderContext &context, const CGLightInstance &light) const
{
    if (IsRenderDisabled())
        return;
    const unsigned int mask = light.Light().ShadowDrawMask();
    SGMeshShadowRenderContext meshrendercontext(*context.collector, 0, light.ShadowMapIndex(), mask, 0.0f);
    meshrender.RenderShadow(meshrendercontext);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderMeshCascadeShadows(const SRenderContext &context) const
{
    if (IsRenderDisabled())
        return;
    SGMeshCascadeRenderContext meshrendercontext(*context.collector, 0, 0xffffffff, 0.0f, 0, 0xffffffff);
    meshrender.RenderShadowCascade(meshrendercontext);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderPrepareInstanceBuffers(SGThreadContext &context, unsigned int numvisslots, const unsigned int *const visindices,
                                                        const C44Matrix *const viewproj, const C3Vector &eyepos)
{
    if (nummeshdrawcalls == 0)
        return;
    SParticleType &ptype = ptypes[CGGPUPSystem::eMesh];
    if (!ptype.enabled || !ptype.instances.Used())
        return;

    SGMarker marker(context, "Prepare Mesh Particle Buffers");
    CGRawInterface::BeginComputeTarget(context, meshinstcountbuff.BufferOutput());
    CGRawInterface::ClearBufferOutput(context, meshinstcountbuff.BufferOutput(), 0);
    RenderUpdateMeshInstances(context, ptype, eyepos, 0);
    {
        SGBufferOutput buffers[] = { meshindexbuff[0].BufferOutput(), meshgibuff.BufferOutput() };
        CGComputeBarrierT<SGThreadContext> barrier(context, buffers, 2);
        RenderCullMeshParticles(context, ptype, numvisslots, visindices, viewproj);
        RenderCalcMeshGI(context, ptype);
    }
    CGRawInterface::EndComputeTarget(context, meshinstcountbuff.BufferOutput());

    CGRawInterface::BeginIndirectComputeTarget(context, meshdrawargs.output);
    RenderUpdateMeshDrawArgs(context, ptype);
    CGRawInterface::EndIndirectComputeTarget(context, meshdrawargs.output);

    CSimpleTable<SMergeSortSlot> sortslots;
    const unsigned int maxsortpasses = InitMeshSortTable(sortslots, ptype.instances);
    if (maxsortpasses == 0)
        return;
    SGBufferOutput buffers[] = { meshindexbuff[0].BufferOutput(), meshindexbuff[1].BufferOutput() };
    CGComputeBarrierT<SGThreadContext> barrier(context, buffers, 2);
    SGMarker sortmarker(context, "Sort index lists");
    RenderSortMeshInstances(context, ptype, sortslots, 0, maxsortpasses);
    for (unsigned int i = 1; i < maxsortpasses; ++i) {
        barrier.SyncBetweenComputeAndCompute();
        RenderSortMeshInstances(context, ptype, sortslots, i, maxsortpasses);
    }
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::RenderUpdateInstanceBuffers(SGThreadContext &context, const C3Vector &eyepos)
{
    if (!nummeshdrawcalls)
        return;
    SParticleType &ptype = ptypes[2];
    if (ptype.enabled && ptype.instances.Used())
        RenderUpdateMeshInstances(context, ptype, eyepos, 1);
}
}

namespace NRadEngine {
void CGGPUPSystemRenderer::KillParticles(CGGPUPSystem &psysinst)
{
    SParticleType &ptype = ptypes[psysinst.ParticleType()];
    ptype.constants.KillParticles(psysinst.ConstantsID(), 1);
}
}
#include "engine/libs/essentials/cglobal.h"
namespace NRadEngine { class CGLevelCache; }
namespace NRadEngine {
CGLevelCache *StandIn_cggpupsystemrenderer() { return CGlobal<CGLevelCache, 0>::Instance(); }
}
