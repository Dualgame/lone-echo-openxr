#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14StandardPOICS; }}
namespace NRadEngine { class CCanvasUICS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14SmoothAttacherCS; }}
namespace NRadEngine { class CScriptCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { class CR14SocketPlugCS; }}
namespace NRadEngine { namespace NRadGame { class CR14DialoguePOICS; }}
namespace NRadEngine { class CBillboardCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { template <class T0> class CLockFreeStack; }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { namespace NRadGame { struct SR14StandardPOICI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14ObjectiveTrackerCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14StandardPOICD {
public:
    struct SProperties;
    struct SR14KnownReportData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14StandardPOICD) == 1, "sizeof NRadEngine::NRadGame::SR14StandardPOICD");
struct NRadEngine::NRadGame::SR14StandardPOICD::SR14KnownReportData {
public:
    ::NRadEngine::CSymbol64 scenename;
    ::NRadEngine::CFixedStringT<64> idtext;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(scenename);
        RAD_INSPECT(idtext);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14StandardPOICD::SR14KnownReportData) == 72, "sizeof NRadEngine::NRadGame::SR14StandardPOICD::SR14KnownReportData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SR14KnownReportData, scenename) == 0, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SR14KnownReportData::scenename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SR14KnownReportData, idtext) == 8, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SR14KnownReportData::idtext");
struct NRadEngine::NRadGame::SR14StandardPOICD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 parenttf;
    ::NRadEngine::CSymbol64 parentphys;
    ::NRadEngine::CSymbol64 parenttouch;
    ::NRadEngine::CSymbol64 objectiveassociation;
    unsigned char objectiveinteractionrequirement;
    ::NRadEngine::SPad<7> pad_;
    ::NRadEngine::CSymbol64 knownstateobjective;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14StandardPOICD::SR14KnownReportData> reportdata;
    ::NRadEngine::CFixedStringT<64> knownstatelabel;
    ::NRadEngine::CncaConnection billboard;
    ::NRadEngine::CncaConnection poi;
    ::NRadEngine::CncaConnection scalemin;
    ::NRadEngine::CncaConnection scalemax;
    ::NRadEngine::CncaConnection parent;
    SProperties() : parenttf(::NRadEngine::CSymbol64((__int64)-1)), parentphys(::NRadEngine::CSymbol64((__int64)-1)), parenttouch(::NRadEngine::CSymbol64((__int64)-1)), objectiveassociation(::NRadEngine::CSymbol64((__int64)-1)), knownstateobjective(::NRadEngine::CSymbol64((__int64)-1)) {}
    unsigned int IsObjective() const;
    unsigned int IsInteract() const;
    unsigned int HideDuringCIN() const;
    unsigned int ObjectiveActsAsMarker() const;
    unsigned int ActsAsHelper() const;
    unsigned int UseObjectiveAssociation() const;
    unsigned int RequiresVisibleInArmComputer() const;
    unsigned int PlaqueOnly() const;
    unsigned int HasUnknownState() const;
    unsigned int ClearReportsOnKnown() const;
    unsigned int AttachToActor() const;
    unsigned int UseLegacyScale() const;
    unsigned int UseCustomScale() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT_FLAG(flags, 0x2u, "IsObjective");
        RAD_INSPECT_FLAG(flags, 0x4u, "IsInteract");
        RAD_INSPECT_FLAG(flags, 0x8u, "HideDuringCIN");
        RAD_INSPECT_FLAG(flags, 0x10u, "ObjectiveActsAsMarker");
        RAD_INSPECT_FLAG(flags, 0x20u, "ActsAsHelper");
        RAD_INSPECT_FLAG(flags, 0x40u, "UseObjectiveAssociation");
        RAD_INSPECT_FLAG(flags, 0x80u, "RequiresVisibleInArmComputer");
        RAD_INSPECT_FLAG(flags, 0x100u, "PlaqueOnly");
        RAD_INSPECT_FLAG(flags, 0x200u, "HasUnknownState");
        RAD_INSPECT_FLAG(flags, 0x400u, "ClearReportsOnKnown");
        RAD_INSPECT_FLAG(flags, 0x800u, "AttachToActor");
        RAD_INSPECT_FLAG(flags, 0x1000u, "UseLegacyScale");
        RAD_INSPECT_FLAG(flags, 0x2000u, "UseCustomScale");
        RAD_INSPECT(parenttf);
        RAD_INSPECT(parentphys);
        RAD_INSPECT(parenttouch);
        RAD_INSPECT(objectiveassociation);
        RAD_INSPECT(objectiveinteractionrequirement);
        RAD_INSPECT(pad_);
        RAD_INSPECT(knownstateobjective);
        RAD_INSPECT_TABLE(reportdata, "reportdata");
        RAD_INSPECT(knownstatelabel);
        RAD_INSPECT(billboard);
        RAD_INSPECT(poi);
        RAD_INSPECT(scalemin);
        RAD_INSPECT(scalemax);
        RAD_INSPECT(parent);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties) == 280, "sizeof NRadEngine::NRadGame::SR14StandardPOICD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, parenttf) == 32, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::parenttf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, parentphys) == 40, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::parentphys");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, parenttouch) == 48, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::parenttouch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, objectiveassociation) == 56, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::objectiveassociation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, objectiveinteractionrequirement) == 64, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::objectiveinteractionrequirement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, pad_) == 65, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, knownstateobjective) == 72, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::knownstateobjective");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, reportdata) == 80, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::reportdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, knownstatelabel) == 136, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::knownstatelabel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, billboard) == 200, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::billboard");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, poi) == 216, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::poi");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, scalemin) == 232, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::scalemin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, scalemax) == 248, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::scalemax");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICD::SProperties, parent) == 264, "offsetof NRadEngine::NRadGame::SR14StandardPOICD::SProperties::parent");
namespace NRadEngine { namespace NRadGame {
struct SR14StandardPOICI {
public:
    struct SExternalFunctionData;
    struct SExternalFunctionData {
    public:
        unsigned __int64 sentinel = 0;
        unsigned __int64 mem;
    };
    ::NRadEngine::NRadGame::SR14StandardPOICI::SExternalFunctionData exfunctiondata;
    unsigned __int64 dataidx;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14StandardPOICS> hself;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CCanvasUICS> hcanvas;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htf;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> hpoitf;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> hbillboardtf;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SmoothAttacherCS> hsmoothattach;
    ::NRadEngine::CComponentHandle<::NRadEngine::CScriptCS> hdocktoview;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> hparenttf;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> hparentphys;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS> hparentsocketplug;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14DialoguePOICS> hdialoguepoi;
    ::NRadEngine::CComponentHandle<::NRadEngine::CBillboardCS> hparentbillboard;
    ::NRadEngine::CComponentHandle<::NRadEngine::CBillboardCS> hlocalbillboard;
    float dotprogress;
    float dotprogresstarget;
    float nametagprogress;
    float nametagprogresstarget;
    float canvaswidth;
    float edgemargin;
    ::NRadEngine::CFixedStringT<64> labeltext;
    ::NRadEngine::CFixedStringT<64> transitiontext;
    ::NRadEngine::CFixedStringT<64> poitext;
    ::NRadEngine::C3Vector currentcolor;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::C2Vector backgroundmaxsize;
    ::NRadEngine::C2Vector backgroundminsize;
    ::NRadEngine::C2Vector plaquemaxsize;
    ::NRadEngine::C2Vector plaqueminsize;
    ::NRadEngine::C2Vector trianglemaxsize;
    ::NRadEngine::C2Vector triangleminsize;
    ::NRadEngine::C2Vector diamondmaxsize;
    ::NRadEngine::C2Vector diamondminsize;
    ::NRadEngine::C2Vector bottomedgemaxsize;
    ::NRadEngine::C2Vector bottomedgeminsize;
    ::NRadEngine::C2Vector speechbubblemaxpos;
    ::NRadEngine::C2Vector speechbubbleminpos;
    ::NRadEngine::C2Vector speechbubblemaxsize;
    ::NRadEngine::C2Vector speechbubbleminsize;
    ::NRadEngine::C2Vector objectiveiconmaxpos;
    ::NRadEngine::C2Vector objectiveiconminpos;
    ::NRadEngine::C2Vector objectiveiconmaxsize;
    ::NRadEngine::C2Vector objectiveiconminsize;
    ::NRadEngine::C2Vector labelmaxpos;
    ::NRadEngine::C2Vector labelminpos;
    float retextprogress;
    float iconfadeprogress;
    float iconfadetarget;
    float intericonfadeprogress;
    float intericonfadetarget;
    float objfadeprogress;
    float objfadetarget;
    float dockingfadeprogress;
    float dockingfadetarget;
    float triangleprogress;
    float bottomedgeprogress;
    float backgroundprogress;
    float plaqueprogress;
    float labelprogress;
    float speechbubbleprogress;
    float speechbubbleposprogress;
    unsigned __int64 transtextinitiallength;
    unsigned __int64 numreports;
    float iconwidthplusmargin;
    float textwidth;
    ::NRadEngine::CSymbol64 objectiveassociation;
    unsigned short objectivestate;
    unsigned short dockingstate;
    unsigned short poiknownstate;
    ::NRadEngine::SPad<2> pad_;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    unsigned int ActiveReports() const;
    void SetActiveReports(unsigned int);
    unsigned int ObjectiveInteractionReqMet() const;
    void SetObjectiveInteractionReqMet(unsigned int);
    unsigned int ViewDocking() const;
    void SetViewDocking(unsigned int);
    unsigned int WasViewDocking() const;
    void SetWasViewDocking(unsigned int);
    unsigned int CanvasEnabled() const;
    void SetCanvasEnabled(unsigned int);
    unsigned int NeedSizeUpdate() const;
    void SetNeedSizeUpdate(unsigned int);
    unsigned int NeedPosUpdate() const;
    void SetNeedPosUpdate(unsigned int);
    unsigned int NeedAlphaUpdate() const;
    void SetNeedAlphaUpdate(unsigned int);
    unsigned int ParentPhysicsEnabled() const;
    void SetParentPhysicsEnabled(unsigned int);
    unsigned int Socketed() const;
    void SetSocketed(unsigned int);
    unsigned int WasObjective() const;
    void SetWasObjective(unsigned int);
    unsigned int IsObjective() const;
    void SetIsObjective(unsigned int);
    unsigned int ParentBillboardDisabledOnInit() const;
    void SetParentBillboardDisabledOnInit(unsigned int);
    unsigned int LocalBillboardDisabledOnInit() const;
    void SetLocalBillboardDisabledOnInit(unsigned int);
    unsigned int UseObjectiveAssociation() const;
    void SetUseObjectiveAssociation(unsigned int);
    unsigned int EventUpdateDistance() const;
    void SetEventUpdateDistance(unsigned int);
    unsigned int EventUpdateDocking() const;
    void SetEventUpdateDocking(unsigned int);
    unsigned int EventUpdateIconFade() const;
    void SetEventUpdateIconFade(unsigned int);
    unsigned int EventUpdateObjFade() const;
    void SetEventUpdateObjFade(unsigned int);
    unsigned int EventUpdateRetext() const;
    void SetEventUpdateRetext(unsigned int);
    unsigned int EventUpdateText() const;
    void SetEventUpdateText(unsigned int);
    unsigned int EventUpdateVisibility() const;
    void SetEventUpdateVisibility(unsigned int);
    unsigned int EventPOISetColorObjective() const;
    void SetEventPOISetColorObjective(unsigned int);
    unsigned int EventPOISetColorStandard() const;
    void SetEventPOISetColorStandard(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14StandardPOICI) == 1080, "sizeof NRadEngine::NRadGame::SR14StandardPOICI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, exfunctiondata) == 0, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::exfunctiondata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, dataidx) == 16, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hself) == 24, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hcanvas) == 72, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hcanvas");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, htf) == 88, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::htf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hpoitf) == 104, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hpoitf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hbillboardtf) == 152, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hbillboardtf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hsmoothattach) == 200, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hsmoothattach");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hdocktoview) == 248, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hdocktoview");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hparenttf) == 296, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hparenttf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hparentphys) == 344, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hparentphys");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hparentsocketplug) == 392, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hparentsocketplug");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hdialoguepoi) == 440, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hdialoguepoi");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hparentbillboard) == 488, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hparentbillboard");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, hlocalbillboard) == 536, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::hlocalbillboard");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, dotprogress) == 584, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::dotprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, dotprogresstarget) == 588, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::dotprogresstarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, nametagprogress) == 592, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::nametagprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, nametagprogresstarget) == 596, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::nametagprogresstarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, canvaswidth) == 600, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::canvaswidth");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, edgemargin) == 604, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::edgemargin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, labeltext) == 608, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::labeltext");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, transitiontext) == 672, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::transitiontext");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, poitext) == 736, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::poitext");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, currentcolor) == 800, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::currentcolor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, flags) == 812, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, backgroundmaxsize) == 816, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::backgroundmaxsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, backgroundminsize) == 824, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::backgroundminsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, plaquemaxsize) == 832, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::plaquemaxsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, plaqueminsize) == 840, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::plaqueminsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, trianglemaxsize) == 848, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::trianglemaxsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, triangleminsize) == 856, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::triangleminsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, diamondmaxsize) == 864, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::diamondmaxsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, diamondminsize) == 872, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::diamondminsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, bottomedgemaxsize) == 880, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::bottomedgemaxsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, bottomedgeminsize) == 888, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::bottomedgeminsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, speechbubblemaxpos) == 896, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::speechbubblemaxpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, speechbubbleminpos) == 904, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::speechbubbleminpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, speechbubblemaxsize) == 912, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::speechbubblemaxsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, speechbubbleminsize) == 920, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::speechbubbleminsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, objectiveiconmaxpos) == 928, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::objectiveiconmaxpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, objectiveiconminpos) == 936, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::objectiveiconminpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, objectiveiconmaxsize) == 944, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::objectiveiconmaxsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, objectiveiconminsize) == 952, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::objectiveiconminsize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, labelmaxpos) == 960, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::labelmaxpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, labelminpos) == 968, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::labelminpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, retextprogress) == 976, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::retextprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, iconfadeprogress) == 980, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::iconfadeprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, iconfadetarget) == 984, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::iconfadetarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, intericonfadeprogress) == 988, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::intericonfadeprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, intericonfadetarget) == 992, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::intericonfadetarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, objfadeprogress) == 996, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::objfadeprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, objfadetarget) == 1000, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::objfadetarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, dockingfadeprogress) == 1004, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::dockingfadeprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, dockingfadetarget) == 1008, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::dockingfadetarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, triangleprogress) == 1012, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::triangleprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, bottomedgeprogress) == 1016, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::bottomedgeprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, backgroundprogress) == 1020, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::backgroundprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, plaqueprogress) == 1024, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::plaqueprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, labelprogress) == 1028, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::labelprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, speechbubbleprogress) == 1032, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::speechbubbleprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, speechbubbleposprogress) == 1036, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::speechbubbleposprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, transtextinitiallength) == 1040, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::transtextinitiallength");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, numreports) == 1048, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::numreports");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, iconwidthplusmargin) == 1056, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::iconwidthplusmargin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, textwidth) == 1060, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::textwidth");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, objectiveassociation) == 1064, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::objectiveassociation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, objectivestate) == 1072, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::objectivestate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, dockingstate) == 1074, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::dockingstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, poiknownstate) == 1076, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::poiknownstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI, pad_) == 1078, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::SR14StandardPOICI::SExternalFunctionData) == 16, "sizeof NRadEngine::NRadGame::SR14StandardPOICI::SExternalFunctionData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI::SExternalFunctionData, sentinel) == 0, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::SExternalFunctionData::sentinel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StandardPOICI::SExternalFunctionData, mem) == 8, "offsetof NRadEngine::NRadGame::SR14StandardPOICI::SExternalFunctionData::mem");
typedef ::NRadEngine::CLockFreeStack<::NRadEngine::SComponentEvent> NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent;
namespace NRadEngine {
template <> class CLockFreeStack<::NRadEngine::SComponentEvent> {
public:
    union UIndex;
    struct SNode;
    union UIndex {
    public:
        __int64 bits;
        struct {
        public:
            unsigned int index;
            unsigned int count;
        } data;
    };
    volatile ::NRadEngine::CLockFreeStack<::NRadEngine::SComponentEvent>::UIndex used;
    volatile ::NRadEngine::CLockFreeStack<::NRadEngine::SComponentEvent>::UIndex free;
    volatile RAD_LONG count;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CLockFreeStack<::NRadEngine::SComponentEvent>::SNode * data;
    unsigned __int64 datacount;
protected:
    void Setup();
public:
    CLockFreeStack();
    ~CLockFreeStack();
    void Initialize(unsigned __int64);
    void Shutdown();
    void Attach(void *, unsigned __int64);
    void Detach();
    unsigned int Push(const ::NRadEngine::SComponentEvent &);
    unsigned int Pop(::NRadEngine::SComponentEvent &);
    void Reset();
    unsigned int HasEntries() const;
};
}
static_assert(sizeof(::NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent) == 40, "sizeof NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent");
static_assert(offsetof(::NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent, used) == 0, "offsetof NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent::used");
static_assert(offsetof(::NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent, free) == 8, "offsetof NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent::free");
static_assert(offsetof(::NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent, count) == 16, "offsetof NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent::count");
static_assert(offsetof(::NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent, pad_) == 20, "offsetof NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent::pad_");
static_assert(offsetof(::NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent, data) == 24, "offsetof NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent::data");
static_assert(offsetof(::NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent, datacount) == 32, "offsetof NRadEngine_CLockFreeStack_NRadEngine_SComponentEvent::datacount");
namespace NRadEngine { namespace NRadGame {
class CR14StandardPOICS : public ::NRadEngine::CComponentSystem {
public:
    enum ECanvasElement : unsigned char { eBackground = 0, eLabel = 1, ePlaque = 2, eTriangle = 3, eTriangleTop = 4, eTriangleBottom = 5, eDiamond = 6, eDiamondTop = 7, eBottomEdgeLeft = 8, eBottomEdgeRight = 9, eSpeechBubble = 10, eObjectiveIcon = 11, eChin = 12, eMarkerDot = 13, eHelperIcon = 14, eDistance = 15, eDistanceDropShadow = 16, eElementCount = 17 };
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14StandardPOICD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14StandardPOICI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14ObjectiveTrackerCS> hobjtracker;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> hplayertf;
    unsigned __int64 eventcbhandle;
    ::NRadEngine::CLockFreeStack<::NRadEngine::SComponentEvent> deferredevents;
protected:
    int InitStandardPOICI(::NRadEngine::NRadGame::SR14StandardPOICI &, const ::NRadEngine::NRadGame::SR14StandardPOICD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void UpdateAlphaElement(::NRadEngine::NRadGame::SR14StandardPOICI &, ::NRadEngine::NRadGame::CR14StandardPOICS::ECanvasElement, float, unsigned int, float);
    void ComputeIconTarget(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void ComputeObjectiveState(::NRadEngine::NRadGame::SR14StandardPOICI &, unsigned int, unsigned int);
    void ComputeVisibilityTargets(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void RepositionElement(::NRadEngine::NRadGame::SR14StandardPOICI &, ::NRadEngine::NRadGame::CR14StandardPOICS::ECanvasElement, ::NRadEngine::C2Vector);
    void ResizeElement(::NRadEngine::NRadGame::SR14StandardPOICI &, ::NRadEngine::NRadGame::CR14StandardPOICS::ECanvasElement, ::NRadEngine::C2Vector);
    void SetTextToNew(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateActiveReportState(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateArt(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateArtAlpha(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateArtPos(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateArtSize(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateCanvas(::NRadEngine::NRadGame::SR14StandardPOICI &, unsigned int);
    void UpdateCanvasWidth(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateDockingState(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateDockingTrans(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateIconState(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateIconTrans(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateInterIconTrans(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateObjectiveState(::NRadEngine::NRadGame::SR14StandardPOICI &, unsigned int, unsigned int);
    void UpdateObjectiveTrans(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdatePOIState(::NRadEngine::NRadGame::SR14StandardPOICI &, unsigned int);
    void UpdateRetextTrans(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateSizeTrans(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateTextState(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateVisibilityStates(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void UpdateVisibilityTrans(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void EventInternalUpdateDistance(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void EventInternalUpdateDocking(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void EventInternalUpdateIconFade(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void EventInternalUpdateObjFade(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void EventInternalUpdateRetext(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void EventInternalUpdateText(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void EventInternalUpdateVisibility(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void EventPOISetColorObjective(::NRadEngine::NRadGame::SR14StandardPOICI &);
    void EventPOISetColorStandard(::NRadEngine::NRadGame::SR14StandardPOICI &);
    float StepToTarget(float, float, float, float);
    unsigned int EventCB(const ::NRadEngine::SComponentEvent &);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void EnableRelatedComponents(::NRadEngine::NRadGame::SR14StandardPOICI &, unsigned int);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14StandardPOICD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14StandardPOICS::Category_() && a1 == ::NRadEngine::NRadGame::CR14StandardPOICS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14StandardPOICS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14StandardPOICS::MT *> &);
    ::NRadEngine::NRadGame::CR14StandardPOICS * GetST();
    const ::NRadEngine::NRadGame::CR14StandardPOICS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14StandardPOICS *> &);
    ::NRadEngine::NRadGame::CR14StandardPOICS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14StandardPOICS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14StandardPOICD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14StandardPOICD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14StandardPOICD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14StandardPOICD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14StandardPOICD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14StandardPOICD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14StandardPOICD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14StandardPOICD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14StandardPOICD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14StandardPOICD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14StandardPOICD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
    virtual void Enable() { EnableT(components); }
    virtual void Disable() { DisableT(components); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(components); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor actor) const {
        SComponentID id(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, id))
            return components.HandleFromOwner(id);
        return SCompactPoolHandle();
    }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return components.HandleFromOwner(compid);
        while (NextActorComponentT(components, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return components.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14StandardPOICD>(*(CTableXT<SR14StandardPOICD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14StandardPOICD>(*(CTableXT<SR14StandardPOICD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14StandardPOICD::SProperties> * p) { datatable = p; }
    CR14StandardPOICS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14StandardPOICS();
    virtual int Initialize();
    int InitializePostScript();
    virtual int Shutdown();
    void Update();
    void UpdatePOIMT(unsigned int, unsigned int);
    void EnableObjectiveAssociation(::NRadEngine::SCompactPoolHandle, unsigned int, ::NRadEngine::CSymbol64);
    void DeferredEnableObjectiveAssociation(SCompactPoolHandle hpool, unsigned int enable, CSymbol64 objective) {
        CDeferredMethodQueue::SFunctor3<void,CR14StandardPOICS,SCompactPoolHandle,unsigned int,CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14StandardPOICS::EnableObjectiveAssociation, hpool, enable, objective);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StandardPOICS) == 432, "sizeof NRadEngine::NRadGame::CR14StandardPOICS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StandardPOICS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14StandardPOICS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StandardPOICS, components) == 176, "offsetof NRadEngine::NRadGame::CR14StandardPOICS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StandardPOICS, hobjtracker) == 288, "offsetof NRadEngine::NRadGame::CR14StandardPOICS::hobjtracker");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StandardPOICS, hplayertf) == 336, "offsetof NRadEngine::NRadGame::CR14StandardPOICS::hplayertf");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StandardPOICS, eventcbhandle) == 384, "offsetof NRadEngine::NRadGame::CR14StandardPOICS::eventcbhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StandardPOICS, deferredevents) == 392, "offsetof NRadEngine::NRadGame::CR14StandardPOICS::deferredevents");
struct NRadEngine::NRadGame::CR14StandardPOICS::MT : public ::NRadEngine::NRadGame::CR14StandardPOICS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14StandardPOICS::MT) == 432, "sizeof NRadEngine::NRadGame::CR14StandardPOICS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline float CR14StandardPOICS::StepToTarget(float input, float target, float stepchange, float stepscalar) {
    float step = stepscalar * NRadEngine::CMath::Abs(stepchange);
    return input > target ? NRadEngine::CMath::Max(target, input - step) : NRadEngine::CMath::Min(target, input + step);
}
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/script/cscriptinstance.h"
#include "os/thread/csysthread_win_xb1.h"
#include "engine/libs/essentials/callocator.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
struct CLockFreeStack<SComponentEvent>::SNode {
    volatile UIndex next;
    SComponentEvent value;
};
static_assert(sizeof(CLockFreeStack<SComponentEvent>::SNode) == 64, "sizeof CLockFreeStack<SComponentEvent>::SNode");
inline CLockFreeStack<SComponentEvent>::CLockFreeStack() : data(0), datacount(0) {}
inline CLockFreeStack<SComponentEvent>::~CLockFreeStack() {}
inline void CLockFreeStack<SComponentEvent>::Detach() { data = nullptr; datacount = 0; }
inline void CLockFreeStack<SComponentEvent>::Shutdown() { CMemoryContext::Current().FreeAligned(data); Detach(); }
inline void CLockFreeStack<SComponentEvent>::Setup() {
    count = 0;
    used.data.index = 0xffffffff;
    used.data.count = 0;
    free.data.index = 0;
    free.data.count = 0;
    for (unsigned int i = 0; i + 1 < datacount; i++) {
        data[i].next.data.index = i + 1;
        data[i].next.data.count = 0;
    }
    data[datacount - 1].next.data.index = 0xffffffff;
    data[datacount - 1].next.data.count = 1;
}
inline void CLockFreeStack<SComponentEvent>::Attach(void *mem, unsigned __int64 size) {
    RAD_ASSERT(!data);
    RAD_ASSERT(datacount > 1);
    datacount = size / sizeof(SNode);
    data = (SNode *)mem;
    Setup();
}
inline void CLockFreeStack<SComponentEvent>::Initialize(unsigned __int64 count) {
    unsigned __int64 size = sizeof(SNode) * count;
    Attach(CMemoryContext::Current().AllocAligned(8, size), size);
}
inline unsigned int CLockFreeStack<SComponentEvent>::Push(const SComponentEvent &value) {
    volatile UIndex node;
    volatile UIndex next;
    do {
        node.bits = free.bits;
        if (node.data.index == 0xffffffff)
            return 0;
        next.bits = data[node.data.index].next.bits;
    } while (!CSysThread::AtomicUpdateVariable64(&free.bits, node.bits, next.bits));
    data[node.data.index].value = value;
    data[node.data.index].next.data.index = 0xffffffff;
    node.data.count = CSysThread::AtomicIncrementVariable32(&count) + 1;
    do {
        next.bits = used.bits;
        data[node.data.index].next.bits = next.bits;
    } while (!CSysThread::AtomicUpdateVariable64(&used.bits, next.bits, node.bits));
    return 1;
}
inline unsigned int CLockFreeStack<SComponentEvent>::Pop(SComponentEvent &value) {
    volatile UIndex node;
    RAD_ASSERT(((((upint(&(node.bits)) ^ (upint(&(node.bits)) - 1)) >> 1) + 1) >= 8));
    volatile UIndex next;
    RAD_ASSERT(((((upint(&(next.bits)) ^ (upint(&(next.bits)) - 1)) >> 1) + 1) >= 8));
    do {
        node.bits = used.bits;
        if (node.data.index == 0xffffffff)
            return 0;
        next.bits = data[node.data.index].next.bits;
    } while (!CSysThread::AtomicUpdateVariable64(&used.bits, node.bits, next.bits));
    value = data[node.data.index].value;
    do {
        next.bits = free.bits;
        data[node.data.index].next.bits = next.bits;
    } while (!CSysThread::AtomicUpdateVariable64(&free.bits, next.bits, node.bits));
    return 1;
}
namespace NRadGame {
inline unsigned int SR14StandardPOICD::SProperties::ObjectiveActsAsMarker() const { return flags.True(0x10); }
inline unsigned int SR14StandardPOICD::SProperties::ActsAsHelper() const { return flags.True(0x20); }
inline unsigned int SR14StandardPOICD::SProperties::RequiresVisibleInArmComputer() const { return flags.True(0x80); }
inline unsigned int SR14StandardPOICD::SProperties::PlaqueOnly() const { return flags.True(0x100); }
inline unsigned int SR14StandardPOICD::SProperties::ClearReportsOnKnown() const { return flags.True(0x400); }
inline unsigned int SR14StandardPOICD::SProperties::AttachToActor() const { return flags.True(0x800); }
inline unsigned int SR14StandardPOICD::SProperties::IsObjective() const { return flags.True(0x2); }
inline unsigned int SR14StandardPOICD::SProperties::UseObjectiveAssociation() const { return flags.True(0x40); }
inline unsigned int SR14StandardPOICD::SProperties::HasUnknownState() const { return flags.True(0x200); }
inline unsigned int SR14StandardPOICD::SProperties::UseLegacyScale() const { return flags.True(0x1000); }
inline unsigned int SR14StandardPOICD::SProperties::UseCustomScale() const { return flags.True(0x2000); }
}
}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cbillboardcs.h"
#include "components/ccanvasuics.h"
#include "components/cphysicscs.h"
#include "components/cscriptcs.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14components/cr14smoothattachercs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14StandardPOICD::SProperties::ComponentType() { return RAD_SYM("R14StandardPOI"); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::ActiveReports() const { return flags.True(2); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::CanvasEnabled() const { return flags.True(32); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::EventPOISetColorObjective() const { return flags.True(134217728); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::EventPOISetColorStandard() const { return flags.True(268435456); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::EventUpdateDistance() const { return flags.True(1048576); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::EventUpdateDocking() const { return flags.True(2097152); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::EventUpdateIconFade() const { return flags.True(4194304); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::EventUpdateObjFade() const { return flags.True(8388608); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::EventUpdateRetext() const { return flags.True(16777216); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::EventUpdateText() const { return flags.True(33554432); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::EventUpdateVisibility() const { return flags.True(67108864); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::IsObjective() const { return flags.True(4096); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::LocalBillboardDisabledOnInit() const { return flags.True(16384); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::NeedAlphaUpdate() const { return flags.True(256); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::NeedPosUpdate() const { return flags.True(128); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::NeedSizeUpdate() const { return flags.True(64); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::ObjectiveInteractionReqMet() const { return flags.True(4); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::ParentBillboardDisabledOnInit() const { return flags.True(8192); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::ParentPhysicsEnabled() const { return flags.True(512); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetActiveReports(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetCanvasEnabled(unsigned int a0) { flags.SetTo(32, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetEventPOISetColorObjective(unsigned int a0) { flags.SetTo(134217728, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetEventPOISetColorStandard(unsigned int a0) { flags.SetTo(268435456, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetEventUpdateDistance(unsigned int a0) { flags.SetTo(1048576, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetEventUpdateDocking(unsigned int a0) { flags.SetTo(2097152, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetEventUpdateIconFade(unsigned int a0) { flags.SetTo(4194304, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetEventUpdateObjFade(unsigned int a0) { flags.SetTo(8388608, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetEventUpdateRetext(unsigned int a0) { flags.SetTo(16777216, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetEventUpdateText(unsigned int a0) { flags.SetTo(33554432, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetEventUpdateVisibility(unsigned int a0) { flags.SetTo(67108864, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetIsObjective(unsigned int a0) { flags.SetTo(4096, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetLocalBillboardDisabledOnInit(unsigned int a0) { flags.SetTo(16384, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetNeedAlphaUpdate(unsigned int a0) { flags.SetTo(256, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetNeedPosUpdate(unsigned int a0) { flags.SetTo(128, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetNeedSizeUpdate(unsigned int a0) { flags.SetTo(64, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetObjectiveInteractionReqMet(unsigned int a0) { flags.SetTo(4, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetParentBillboardDisabledOnInit(unsigned int a0) { flags.SetTo(8192, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetParentPhysicsEnabled(unsigned int a0) { flags.SetTo(512, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetSocketed(unsigned int a0) { flags.SetTo(1024, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetUseObjectiveAssociation(unsigned int a0) { flags.SetTo(32768, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetViewDocking(unsigned int a0) { flags.SetTo(8, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetWasObjective(unsigned int a0) { flags.SetTo(2048, a0); }
inline void NRadEngine::NRadGame::SR14StandardPOICI::SetWasViewDocking(unsigned int a0) { flags.SetTo(16, a0); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::Socketed() const { return flags.True(1024); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::UseObjectiveAssociation() const { return flags.True(32768); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::ViewDocking() const { return flags.True(8); }
inline unsigned int NRadEngine::NRadGame::SR14StandardPOICI::WasViewDocking() const { return flags.True(16); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
