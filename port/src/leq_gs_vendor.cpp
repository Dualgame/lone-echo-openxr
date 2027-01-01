#include "leq_win.h"
#include <d3d11.h>
extern "C" {
int agsInit(void *, const void *, void *) { return 1; }
int agsDeInit(void *) { return 1; }
int agsDriverExtensionsDX11_Init(void *, void *, unsigned int, unsigned int *) { return 1; }
int agsDriverExtensionsDX11_DeInit(void *) { return 1; }
}
namespace DirectX {
HRESULT CreateWICTextureFromFileEx(ID3D11Device *, const wchar_t *, size_t, D3D11_USAGE, unsigned int, unsigned int, unsigned int, bool, ID3D11Resource **, ID3D11ShaderResourceView **) { return E_NOTIMPL; }
}
// NvAPI: only reached with an NVIDIA adapter or with the extensions enabled; -1 = NVAPI_ERROR. The renderer declares these C++-style types itself.
extern "C" {
int NvAPI_Initialize() { return -1; }
int NvAPI_Unload() { return -1; }
int NvAPI_SYS_GetDriverAndBranchVersion(unsigned int *, char *) { return -1; }
int NvAPI_EnumPhysicalGPUs(void *, unsigned int *) { return -1; }
int NvAPI_GPU_GetGpuCoreCount(void *, unsigned int *) { return -1; }
int NvAPI_GPU_GetAllClockFrequencies(void *, void *) { return -1; }
int NvAPI_D3D11_CreateRasterizerState(void *, const void *, void **) { return -1; }
int NvAPI_D3D11_BeginUAVOverlap(void *) { return -1; }
int NvAPI_D3D11_EndUAVOverlap(void *) { return -1; }
}
