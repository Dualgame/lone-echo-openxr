#ifdef LEQ_ANDROID
#include "leq_draws.h"
#endif
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#ifdef LEQ_ANDROID
#include "leq_win.h"
#endif
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/numerics/srbftypes.h"
#include "gs/cgs.h"
#include "gs/cgrenderconfig.h"
#include "vr/cvr.h"
#include <windows.h>
#include <dxgi.h>
#include <d3d11.h>
#include <d3d11sdklayers.h>
#include "containers/cfixedstring.h"
#include "containers/ctable.h"
#include "error/cerrmsg.h"
#include "error/cerrordb.h"
#include "error/errormacros.h"
#include "essentials/callocatorselect.h"
#include "essentials/cglobal.h"
#include "essentials/cmemorycontext.h"
#include "essentials/utils.h"
#include "gs/cgs_win_xb1.h"
#include "gs/gstypes_win7.h"
#include "gs/gstypes.h"
#include "gs/cgstatecache_win7.h"
#include "os/csysinfo.h"
#include "os/csysstring.h"
#include "essentials/cmemory.h"
#include "profile/ctimer.h"
#include "gs/leq_backend.h"

#ifdef LEQ_BOTH
bool gLeqVulkan = false;  // CR14Game::ConfigureEngine
#endif
namespace NRadEngine {
CGSContext gContext;
}

struct NvPhysicalGpuHandle__ { int unused; };
typedef NvPhysicalGpuHandle__ *NvPhysicalGpuHandle;
enum _NvAPI_Status : int { NVAPI_OK = 0 };
enum NVAPI_QUAD_FILLMODE : int { NVAPI_QUAD_FILLMODE_DISABLED = 0, NVAPI_QUAD_FILLMODE_BBOX = 1, NVAPI_QUAD_FILLMODE_FULL_VIEWPORT = 2 };
struct NvAPI_D3D11_RASTERIZER_DESC_EX {
    D3D11_FILL_MODE FillMode;
    D3D11_CULL_MODE CullMode;
    int FrontCounterClockwise;
    int DepthBias;
    float DepthBiasClamp;
    float SlopeScaledDepthBias;
    int DepthClipEnable;
    int ScissorEnable;
    int MultisampleEnable;
    int AntialiasedLineEnable;
    unsigned RAD_LONG ForcedSampleCount;
    bool ProgrammableSamplePositionsEnable;
    bool InterleavedSamplingEnable;
    unsigned char SampleCount;
    unsigned char SamplePositionsX[16];
    unsigned char SamplePositionsY[16];
    bool ConservativeRasterEnable;
    NVAPI_QUAD_FILLMODE QuadFillMode;
    bool PostZCoverageEnable;
    bool CoverageToColorEnable;
    unsigned char CoverageToColorRTIndex;
    unsigned RAD_LONG reserved[16];
};
static_assert(sizeof(NvAPI_D3D11_RASTERIZER_DESC_EX) == 152, "sizeof NvAPI_D3D11_RASTERIZER_DESC_EX");
struct NV_GPU_CLOCK_FREQUENCIES_V2 {
    unsigned RAD_LONG version;
    unsigned RAD_LONG ClockType : 2;
    unsigned RAD_LONG reserved : 22;
    unsigned RAD_LONG reserved1 : 8;
    struct {
        unsigned RAD_LONG bIsPresent : 1;
        unsigned RAD_LONG reserved : 31;
        unsigned RAD_LONG frequency;
    } domain[32];
};
static_assert(sizeof(NV_GPU_CLOCK_FREQUENCIES_V2) == 264, "sizeof NV_GPU_CLOCK_FREQUENCIES_V2");
extern "C" {
_NvAPI_Status __cdecl NvAPI_Initialize();
_NvAPI_Status __cdecl NvAPI_Unload();
_NvAPI_Status __cdecl NvAPI_SYS_GetDriverAndBranchVersion(unsigned RAD_LONG *, char *);
_NvAPI_Status __cdecl NvAPI_EnumPhysicalGPUs(NvPhysicalGpuHandle *, unsigned RAD_LONG *);
_NvAPI_Status __cdecl NvAPI_GPU_GetGpuCoreCount(NvPhysicalGpuHandle, unsigned RAD_LONG *);
_NvAPI_Status __cdecl NvAPI_GPU_GetAllClockFrequencies(NvPhysicalGpuHandle, NV_GPU_CLOCK_FREQUENCIES_V2 *);
_NvAPI_Status __cdecl NvAPI_D3D11_CreateRasterizerState(ID3D11Device *, const NvAPI_D3D11_RASTERIZER_DESC_EX *, ID3D11RasterizerState **);
}
namespace NRadEngine {
#ifdef LEQ_BOTH
unsigned __int64 gFrameTime;
#else
static unsigned __int64 gFrameTime;
#endif
static unsigned int gNVAPILoaded = 0;
static NvPhysicalGpuHandle gNVGpuHandle = nullptr;

void InitNVExtensions()
{
    CSysInfo::SetGPUType(eGPUTypeNvidia);
    _NvAPI_Status status = NvAPI_Initialize();
    if (status != NVAPI_OK)
        return;
    gNVAPILoaded = 1;

    unsigned RAD_LONG driverversion = 0;
    char driverversionstr[64] = {};
    status = NvAPI_SYS_GetDriverAndBranchVersion(&driverversion, driverversionstr);
    if (status == NVAPI_OK) {
        CFixedStringT<128> driverversionstr_;
        driverversionstr_.SPrintF("%s (%u)", driverversionstr, driverversion);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Nvidia driver version: %s", driverversionstr_.Ascii()); } while (0);
        CSysInfo::SetDriverVersion(driverversionstr_);
    }

    NvPhysicalGpuHandle gpuhandles[64] = {};
    unsigned RAD_LONG gpucount = 0;
    status = NvAPI_EnumPhysicalGPUs(gpuhandles, &gpucount);
    if (status == NVAPI_OK && gpucount > 0) {
        gNVGpuHandle = gpuhandles[0];
        unsigned RAD_LONG numcores = 0;
        status = NvAPI_GPU_GetGpuCoreCount(gNVGpuHandle, &numcores);

        NV_GPU_CLOCK_FREQUENCIES_V2 table = {0};
        table.version = (unsigned RAD_LONG)(sizeof(NV_GPU_CLOCK_FREQUENCIES_V2) | (3 << 16));
        table.ClockType = 1;
        status = NvAPI_GPU_GetAllClockFrequencies(gNVGpuHandle, &table);
        if (status == NVAPI_OK && table.domain[0].bIsPresent) {
            const unsigned __int64 gpuclockinkhz = table.domain[0].frequency;
            const unsigned __int64 kflops = gpuclockinkhz * numcores * 2;
            CSysInfo::SetGPUTeraFlops(kflops / 1000000000.0);
        }
    }

    NvAPI_D3D11_RASTERIZER_DESC_EX rsdesc;
    CMemory::Fill(&rsdesc, 0, sizeof(rsdesc));
    rsdesc.FillMode = D3D11_FILL_SOLID;
    rsdesc.CullMode = D3D11_CULL_BACK;
    rsdesc.FrontCounterClockwise = TRUE;
    rsdesc.DepthBias = 0;
    rsdesc.DepthBiasClamp = 0.0f;
    rsdesc.SlopeScaledDepthBias = 0.0f;
    rsdesc.DepthClipEnable = TRUE;
    rsdesc.ScissorEnable = TRUE;
    rsdesc.MultisampleEnable = TRUE;
    rsdesc.AntialiasedLineEnable = FALSE;
    rsdesc.ForcedSampleCount = 0;
    rsdesc.ProgrammableSamplePositionsEnable = true;
    rsdesc.InterleavedSamplingEnable = false;
    rsdesc.SampleCount = 2;
    rsdesc.SamplePositionsX[0] = 0x3f;
    rsdesc.SamplePositionsX[1] = 0xbf;
    rsdesc.SamplePositionsY[0] = 0x3f;
    rsdesc.SamplePositionsY[1] = 0xbf;
    rsdesc.ConservativeRasterEnable = false;
    rsdesc.QuadFillMode = NVAPI_QUAD_FILLMODE_DISABLED;
    rsdesc.PostZCoverageEnable = false;
    rsdesc.CoverageToColorEnable = false;
    rsdesc.CoverageToColorRTIndex = 0;
    ID3D11RasterizerState *rsstate = nullptr;
    status = NvAPI_D3D11_CreateRasterizerState(gContext.device, &rsdesc, &rsstate);
    if (status != NVAPI_OK)
        return;
    do { if (rsstate) { rsstate->Release(); rsstate = nullptr; } } while (0);
    CGRenderConfig::EnableNVExtensions();
}
}

struct AGSContext;
struct AGSDisplayInfo;
enum AGSReturnCode : int { AGS_SUCCESS = 0 };
enum AGSCrossfireMode : int { AGS_CROSSFIRE_MODE_DRIVER_AFR = 0, AGS_CROSSFIRE_MODE_EXPLICIT_AFR = 1, AGS_CROSSFIRE_MODE_DISABLE = 2 };
struct AGSConfiguration {
    void *(*allocCallback)(int);
    void (*freeCallback)(void *);
    AGSCrossfireMode crossfireMode;
};
struct AGSDeviceInfo {
    enum ArchitectureVersion : int { ArchitectureVersion_Unknown = 0, ArchitectureVersion_PreGCN = 1, ArchitectureVersion_GCN = 2 };
    ArchitectureVersion architectureVersion;
    const char *adapterString;
    int vendorId;
    int deviceId;
    int revisionId;
    int numCUs;
    int coreClock;
    int memoryClock;
    float teraFlops;
    int isPrimaryDevice;
    __int64 localMemoryInBytes;
    int numDisplays;
    AGSDisplayInfo *displays;
    int eyefinityEnabled;
    int eyefinityGridWidth;
    int eyefinityGridHeight;
    int eyefinityResolutionX;
    int eyefinityResolutionY;
    int eyefinityBezelCompensated;
    int adlAdapterIndex;
};
static_assert(sizeof(AGSDeviceInfo) == 0x68, "sizeof AGSDeviceInfo");
struct AGSGPUInfo {
    int agsVersionMajor;
    int agsVersionMinor;
    int agsVersionPatch;
    int isWACKCompliant;
    const char *driverVersion;
    const char *radeonSoftwareVersion;
    int numDevices;
    AGSDeviceInfo *devices;
};
extern "C" {
AGSReturnCode agsInit(AGSContext **, const AGSConfiguration *, AGSGPUInfo *);
AGSReturnCode agsDeInit(AGSContext *);
AGSReturnCode agsDriverExtensionsDX11_DeInit(AGSContext *);
AGSReturnCode agsDriverExtensionsDX11_Init(AGSContext *, ID3D11Device *, unsigned int, unsigned int *);
}
namespace NRadEngine {
void InitAMDExtensions(const CFixedStringT<128> &adaptername)
{
    CSysInfo::SetGPUType(eGPUTypeAMD);
    AGSConfiguration config = {};
    config.crossfireMode = AGS_CROSSFIRE_MODE_DRIVER_AFR;
    AGSGPUInfo gpuinfo = {};
    AGSReturnCode result = agsInit(&gContext.agscontext, &config, &gpuinfo);
    if (result != AGS_SUCCESS)
        gContext.agscontext = nullptr;

    CFixedStringT<128> driverversionstr;
    driverversionstr.SPrintF("%s (%s)", gpuinfo.radeonSoftwareVersion, gpuinfo.driverVersion);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "AMD driver version: %s", driverversionstr.Ascii()); } while (0);
    CSysInfo::SetDriverVersion(driverversionstr);

    const AGSDeviceInfo *device = nullptr;
    for (unsigned __int64 i = 0; i < (unsigned __int64)gpuinfo.numDevices; ++i) {
        if (adaptername == gpuinfo.devices[i].adapterString) {
            device = &gpuinfo.devices[i];
            break;
        }
    }
    if (device) {
        double teraflops = device->teraFlops;
        if (teraflops == 0.0 && adaptername == "Radeon RX 570 Series")
            teraflops = 5.095;
        CSysInfo::SetGPUTeraFlops(teraflops);
    }
}
}
namespace NRadEngine {
void InitAMDD3D11Extensions();
}

namespace NRadEngine {
void InitAMDD3D11Extensions() {
    unsigned int featuremask = 0;
    AGSReturnCode retcode = agsDriverExtensionsDX11_Init(gContext.agscontext, gContext.device, 7, &featuremask);
    if (retcode == AGS_SUCCESS) {
        if (featuremask & 4) CGRenderConfig::EnableAMDExtensions();
        else agsDriverExtensionsDX11_DeInit(gContext.agscontext);
    }
}
}

namespace NRadEngine {
#ifdef LEQ_BOTH
CTimer gFrameTimer;  // cgs_vk.cpp uses it too
#else
static CTimer gFrameTimer;
#endif
const char *DxLookupError(RAD_LONG);
void InitNVExtensions();
void InitAMDExtensions(const CFixedStringT<128> &);

static unsigned int DisplayModeGreater(const SGDisplayMode &a, const SGDisplayMode &b)
{
    if (a.width < b.width)
        return 0;
    if (a.width > b.width)
        return 1;
    if (a.height < b.height)
        return 0;
    if (a.height > b.height)
        return 1;
    if ((float)a.refreshnumerator / (float)a.refreshdenominator > (float)b.refreshnumerator / (float)b.refreshdenominator)
        return 1;
    return 0;
}

int CGS::Initialize(void *device)
{
    LEQ_TO_VK(Initialize_Vk(device));
    {
        const HRESULT result_ = CreateDXGIFactory1(IID_PPV_ARGS(&gContext.dxgifactory));
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgs_win7.cpp", 231, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "CreateDXGIFactory1(__uuidof(IDXGIFactory1), recast_<vpointer*>(&gContext.dxgifactory))", DxLookupError(result_)));
    }
    RAD_ASSERT_LOG(gContext.dxgifactory != nullptr);

    IDXGIAdapter1 *adapters[10];
    adaptercount = 0;
    IDXGIAdapter1 *curradapter = nullptr;
    unsigned int curradapteridx = 0;
    IDXGIFactory1 *factory = gContext.dxgifactory;
    while (curradapteridx < 10 && factory->EnumAdapters1(curradapteridx, &curradapter) != DXGI_ERROR_NOT_FOUND) {
        ++curradapteridx;
        DXGI_ADAPTER_DESC1 desc = {};
        curradapter->GetDesc1(&desc);
        if (desc.VendorId == 0x1414 && desc.DeviceId == 0x8c)
            continue;
        adapters[adaptercount] = curradapter;
        CFixedStringT<128> &name = adapternames[adaptercount];
        const unsigned __int64 namelen = CSysString::Length(desc.Description, (unsigned __int64)-1);
        CSysString::FromWideChar(&name[0], desc.Description, namelen + 1);
        ++adaptercount;
    }
    if (adaptercount == 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgs_win7.cpp", 261, RAD_SYM("NoD3D11Device"), "No valid DXGI adapters found!");

    if (!device) {
        unsigned int adapteridx = CGRenderConfig::AdapterIndex();
        if (adapteridx >= adaptercount) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Adapter index %u is invalid! Assuming adapter 0", adapteridx); } while (0);
            CGRenderConfig::InvalidateAdapterIndex();
            adapteridx = 0;
        }
        gContext.adapter = adapters[adapteridx];
        gContext.adapter->AddRef();

        IDXGIAdapter1 *adapter = gContext.adapter;
        DXGI_ADAPTER_DESC1 adapterdesc = {};
        adapter->GetDesc1(&adapterdesc);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Creating D3D11 device on adapter '%ls'", adapterdesc.Description); } while (0);
        const unsigned __int64 namelen = CSysString::Length(adapterdesc.Description, (unsigned __int64)-1);
        CFixedStringT<128> adaptername;
        CSysString::FromWideChar(&adaptername[0], adapterdesc.Description, namelen + 1);
        CSysInfo::SetAdapterName(adaptername);
        if (adapterdesc.VendorId == 0x1002 || adapterdesc.VendorId == 0x1022)
            InitAMDExtensions(adaptername);

        unsigned int devflags = 0;
        if (CGRenderConfig::ForceDebugLayer())
            devflags |= D3D11_CREATE_DEVICE_DEBUG;
        D3D_FEATURE_LEVEL featurelevel;
        D3D_DRIVER_TYPE drivertype = D3D_DRIVER_TYPE_UNKNOWN;
        if (CGRenderConfig::UseWarpDevice()) {
            drivertype = D3D_DRIVER_TYPE_WARP;
            adapter = nullptr;
        }
        HRESULT hr = D3D11CreateDevice(adapter, drivertype, nullptr, devflags, nullptr, 0, D3D11_SDK_VERSION, &gContext.device, &featurelevel,
                                       &gContext.immcontext);
        if (FAILED(hr))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgs_win7.cpp", 310, RAD_SYM("NoD3D11Device"), "Failed to create a D3D11 device! (%s)", DxLookupError(hr));
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Successfully created device."); } while (0);
        if (featurelevel < D3D_FEATURE_LEVEL_11_0)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgs_win7.cpp", 316, RAD_SYM("RAD:CODE ERROR"), "GPU does not support FEATURE_LEVEL_11_0!");

        IDXGIDevice1 *dxgidevice = nullptr;
        gContext.device->QueryInterface(IID_PPV_ARGS(&dxgidevice));
        if (dxgidevice) {
            const HRESULT result_ = dxgidevice->SetMaximumFrameLatency(2);
            if (FAILED(result_))
                return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgs_win7.cpp", 322, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                            "dxgidevice->SetMaximumFrameLatency(2)", DxLookupError(result_)));
            if (dxgidevice) {
                dxgidevice->Release();
                dxgidevice = nullptr;
            }
        }

        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Initializing extensions ..."); } while (0);
        if (gContext.agscontext)
            InitAMDD3D11Extensions();
        else if (adapterdesc.VendorId == 0x10de)
            InitNVExtensions();
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Successfully initialized extensions."); } while (0);

        if (CGRenderConfig::ForceDebugLayer() && !IsPIXAttached()) {
            ID3D11InfoQueue *infoqueue = nullptr;
            hr = gContext.device->QueryInterface(IID_PPV_ARGS(&infoqueue));
            if (FAILED(hr) || !infoqueue)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgs_win7.cpp", 340, RAD_SYM("RAD:CODE ERROR"), "Failed to get InfoQueue interface from D3D device");
            infoqueue->SetBreakOnSeverity(D3D11_MESSAGE_SEVERITY_ERROR, TRUE);
            if (CGRenderConfig::ForceDebugLayer())
                infoqueue->SetBreakOnSeverity(D3D11_MESSAGE_SEVERITY_WARNING, TRUE);
            infoqueue->Release();
        }
    } else {
        gContext.device = static_cast<ID3D11Device *>(device);
        gContext.device->AddRef();
        gContext.device->GetImmediateContext(&gContext.immcontext);
        IDXGIDevice1 *dxgidevice = nullptr;
        gContext.device->QueryInterface(IID_PPV_ARGS(&dxgidevice));
        RAD_ASSERT_LOG(dxgidevice != nullptr);
        dxgidevice->GetAdapter((IDXGIAdapter **)&gContext.adapter);
        RAD_ASSERT_LOG(gContext.adapter != nullptr);
        if (dxgidevice) {
            dxgidevice->Release();
            dxgidevice = nullptr;
        }
    }
    RAD_ASSERT_LOG(gContext.device != nullptr);

    mainthreadcontext.data = gContext.immcontext;
    IDXGIOutput *output = nullptr;
    for (unsigned __int64 k = 0; k < 16; ++k)
        gContext.outputs[k] = nullptr;

    CTable<DXGI_MODE_DESC> modes;
    CTable<SGDisplayMode> modelist;
    CTable<SGDisplayModeRange> moderanges;
    unsigned int numdisplays = 0;
    for (unsigned int adapteridx = 0; adapteridx < adaptercount; ++adapteridx) {
        curradapter = adapters[adapteridx];
        unsigned int outputidx = 0;
        while (curradapter->EnumOutputs(outputidx, &output) != DXGI_ERROR_NOT_FOUND && numdisplays < 16) {
            gContext.outputs[numdisplays] = output;
            gContext.canfullscreen[numdisplays] = curradapter == gContext.adapter;
            DXGI_OUTPUT_DESC desc;
            output->GetDesc(&desc);
            DISPLAY_DEVICEW moninfo;
            moninfo.cb = sizeof(moninfo);
            EnumDisplayDevicesW(desc.DeviceName, 0, &moninfo, 0);
            CFixedStringT<128> &name = displaynames[numdisplays];
            const unsigned __int64 namelen = CSysString::Length(moninfo.DeviceString, (unsigned __int64)-1);
            CSysString::FromWideCharFast(&name[0], moninfo.DeviceString, namelen + 1);

            unsigned int nummodes;
            output->GetDisplayModeList(DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_ENUM_MODES_INTERLACED | DXGI_ENUM_MODES_SCALING, &nummodes, nullptr);
            modes.Reset(nummodes, 0);
            output->GetDisplayModeList(DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_ENUM_MODES_INTERLACED | DXGI_ENUM_MODES_SCALING, &nummodes, modes.Get());

            SGDisplayModeRange range;
            range.first = (unsigned int)modelist.Used();
            range.count = 0;
            for (unsigned __int64 k = 0; k < nummodes; ++k) {
                SGDisplayMode newmode;
                newmode.width = modes[k].Width;
                newmode.height = modes[k].Height;
                newmode.refreshnumerator = modes[k].RefreshRate.Numerator;
                newmode.refreshdenominator = modes[k].RefreshRate.Denominator;
                unsigned int found = 0;
                for (unsigned __int64 m = range.first; m < modelist.Used(); ++m) {
                    SGDisplayMode &mode = modelist[m];
                    if (DisplayModeGreater(mode, newmode))
                        swap(mode, newmode);
                    if (mode == newmode) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    modelist.Grow(newmode);
                    ++range.count;
                }
            }
            moderanges.Grow(range);
            ++outputidx;
            ++numdisplays;
        }
    }
    for (unsigned int i = 0; i < adaptercount; ++i) {
        if (adapters[i]) {
            adapters[i]->Release();
            adapters[i] = nullptr;
        }
    }

    if (CGRenderConfig::DisplayIndex() >= numdisplays) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Display index %u doesn't exist! Resetting to 0", CGRenderConfig::DisplayIndex()); } while (0);
        CGRenderConfig::InvalidateDisplayIndex();
    }
    InitializeDisplayModes(modelist.Get(), modelist.Used(), moderanges.Get(), moderanges.Used());

    const SGDisplayMode targetmode = CGRenderConfig::TargetFSDisplayMode();
    if ((targetmode.width == 0 || targetmode.height == 0) && numdisplays > 0) {
        const SGDisplayMode bestmode = GetInitialGuessDisplayMode(CGRenderConfig::DisplayIndex(), nullptr);
        CGRenderConfig::SetTargetFSDisplayMode(bestmode);
    }

    DXGI_ADAPTER_DESC adapterdesc;
    gContext.adapter->GetDesc(&adapterdesc);
    gContext.gpumemoryamt = adapterdesc.DedicatedVideoMemory;
    CSysInfo::SetGPUMemory(adapterdesc.DedicatedVideoMemory);

    {
        CSystemAllocatorSelect sel_;
        CGlobal<CGStateCache> statecache(RAD_NEW(CGStateCache));
        statecache->Initialize();
    }

    RAD_RETURN_ON_ERROR(InitCommon());
    gFrameTimer.RememberMicroSeconds();
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Initialized GS"); } while (0);
    return 0;
}
}

namespace NRadEngine {
int CGS::Shutdown()
{
    LEQ_TO_VK(Shutdown_Vk());
    RAD_CHECK(ShutdownCommon());

    if (CGRenderConfig::AMDExtensionsEnabled())
        agsDriverExtensionsDX11_DeInit(gContext.agscontext);

    {
        CSystemAllocatorSelect sel_;
        CGlobal<CGStateCache> statecache(nullptr);
        if (CGlobal<CGStateCache>::Instance()) {
            statecache->Shutdown();
            RAD_DELETE(CGlobal<CGStateCache>::Instance());
            CGlobal<CGStateCache>::UnselectInstance();
        }
    }

    if (gContext.immcontext) {
        gContext.immcontext->ClearState();
        gContext.immcontext->Flush();
        gContext.immcontext->Release();
        gContext.immcontext = nullptr;
    }
    if (gContext.dxgifactory) {
        gContext.dxgifactory->Release();
        gContext.dxgifactory = nullptr;
    }
    do { if (gContext.adapter) { gContext.adapter->Release(); gContext.adapter = nullptr; } } while (0);
    for (unsigned __int64 i = 0; i < 16; ++i)
        do { if (gContext.outputs[i]) { gContext.outputs[i]->Release(); gContext.outputs[i] = nullptr; } } while (0);

    if (CGRenderConfig::ForceDebugLayer() && gContext.device) {
        ID3D11InfoQueue *infoqueue = nullptr;
        gContext.device->QueryInterface(IID_PPV_ARGS(&infoqueue));
        if (infoqueue) {
            infoqueue->SetBreakOnSeverity(D3D11_MESSAGE_SEVERITY_WARNING, FALSE);
            infoqueue->SetBreakOnSeverity(D3D11_MESSAGE_SEVERITY_ERROR, FALSE);
            do { if (infoqueue) { infoqueue->Release(); infoqueue = nullptr; } } while (0);
        }
    }
    if (CGRenderConfig::ForceDebugLayer() && 0 && gContext.device) {
        ID3D11Debug *debug = nullptr;
        gContext.device->QueryInterface(IID_PPV_ARGS(&debug));
        if (debug) {
            debug->ReportLiveDeviceObjects(D3D11_RLDO_DETAIL);
            do { if (debug) { debug->Release(); debug = nullptr; } } while (0);
        }
    }
    do { if (gContext.device) { gContext.device->Release(); gContext.device = nullptr; } } while (0);

    if (gNVAPILoaded) {
        NvAPI_Unload();
        gNVAPILoaded = 0;
    }
    if (gContext.agscontext) {
        agsDeInit(gContext.agscontext);
        gContext.agscontext = nullptr;
    }
    return 0;
}
}
namespace NRadEngine {
void CGS::InitializeComputeContext(CGSComputeContext &context, unsigned __int64 buffersize, const char *name, SGThreadContext *gfxctxt, unsigned int dmaonly) {
    LEQ_TO_VK(InitializeComputeContext_Vk(context, buffersize, name, gfxctxt, dmaonly));
    if (gfxctxt) context.data = gfxctxt->data;
    else context.data = gContext.immcontext;
}
}

namespace NRadEngine {
void CGS::ShutdownComputeContext(CGSComputeContext &context) { LEQ_TO_VK(ShutdownComputeContext_Vk(context)); context.data = nullptr; }
#ifdef LEQ_ANDROID  // the profiler of the port
void CGS::PopMarker(::NRadEngine::SGThreadContext &context) { LEQ_TO_VK(PopMarker_Vk(context)); if (::NLeq::Drawing()) ::NLeq::DrawMarker(context.data, nullptr); if (::NLeq::Prof()) ::NLeq::ProfGpuEnd(context.data); }
void CGS::PopMarker(::NRadEngine::CGSComputeContext &context) { LEQ_TO_VK(PopMarker_Vk(context)); if (::NLeq::Drawing()) ::NLeq::DrawMarker(context.data, nullptr); if (::NLeq::Prof()) ::NLeq::ProfGpuEnd(context.data); }
void CGS::PushMarker(::NRadEngine::SGThreadContext &context, const char *name) { LEQ_TO_VK(PushMarker_Vk(context, name)); if (::NLeq::Drawing()) ::NLeq::DrawMarker(context.data, name); if (::NLeq::Prof()) ::NLeq::ProfGpuBegin(context.data, name); }
void CGS::PushMarker(::NRadEngine::CGSComputeContext &context, const char *name) { LEQ_TO_VK(PushMarker_Vk(context, name)); if (::NLeq::Drawing()) ::NLeq::DrawMarker(context.data, name); if (::NLeq::Prof()) ::NLeq::ProfGpuBegin(context.data, name); }
#else
void CGS::PushMarker(::NRadEngine::SGThreadContext &arg0, const char *arg1) { LEQ_TO_VK(PushMarker_Vk(arg0, arg1)); }
void CGS::PushMarker(::NRadEngine::CGSComputeContext &arg0, const char *arg1) { LEQ_TO_VK(PushMarker_Vk(arg0, arg1)); }
void CGS::PopMarker(::NRadEngine::SGThreadContext &arg0) { LEQ_TO_VK(PopMarker_Vk(arg0)); }
void CGS::PopMarker(::NRadEngine::CGSComputeContext &arg0) { LEQ_TO_VK(PopMarker_Vk(arg0)); }
#endif
}

namespace NRadEngine {
extern "C" int __stdcall D3DPERF_GetStatus();
unsigned int CGS::IsPIXAttached() {
    static unsigned int attached = D3DPERF_GetStatus() != 0;
    return attached;
}
}
namespace NRadEngine {
void CGS::BeginFrame() { LEQ_TO_VK(BeginFrame_Vk()); }
}

namespace NRadEngine {
void CGS::EndFrame(SGThreadContext **contexts, unsigned __int64 numcontexts, CGSComputeContext **computectxts, EComputePipe *pipes, unsigned __int64 numcomputectxtx, SGDisplay *display)
{
    LEQ_TO_VK(EndFrame_Vk(contexts, numcontexts, computectxts, pipes, numcomputectxtx, display));
    gFrameTime = gFrameTimer.DeltaMicroSeconds();
    gFrameTimer.RememberMicroSeconds();
    ++currframe;
}
unsigned __int64 CGS::FrameTimeBeforeSync()
{
    LEQ_TO_VK(FrameTimeBeforeSync_Vk());
    return gFrameTime;
}
}

namespace NRadEngine {
void NRadEngine::CGS::FlushGPU()
{
    LEQ_TO_VK(FlushGPU_Vk());
    if (CGRenderConfig::VREnabled())
        CVR::WaitForSubmission();
}
}
