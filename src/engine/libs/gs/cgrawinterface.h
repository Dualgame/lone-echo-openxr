#pragma once
#include "engine/libs/numerics/srbftypes.h"

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/cgs.h"
namespace NRadEngine { struct SGSamplerState; }
namespace NRadEngine { struct SGBlendState; }
namespace NRadEngine { class CGRasterizerState; }
namespace NRadEngine { struct SGVertexShader; }
namespace NRadEngine { struct SGHullShader; }
namespace NRadEngine { struct SGDomainShader; }
namespace NRadEngine { struct SGGeometryShader; }
namespace NRadEngine { struct SGPixelShader; }
namespace NRadEngine { struct SGComputeShader; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { struct SSamplerData; }
namespace NRadEngine { struct SGBlendStateDesc; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { enum EShaderType : int; }
namespace NRadEngine { enum EAppendConsumeOffset : int; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { struct SGTextureOutput; }
namespace NRadEngine { struct SGBufferOutput; }
namespace NRadEngine { struct SGBuffer; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { enum EBlendMode : int; }
namespace NRadEngine { struct SGRasterizerState; }
namespace NRadEngine { enum ERasterizerState : int; }
namespace NRadEngine { struct SGDepthStencilState; }
namespace NRadEngine { struct SGDepthStencilStateDesc; }
namespace NRadEngine { struct SGRenderTarget; }
namespace NRadEngine { struct SGDepthTarget; }
namespace NRadEngine { enum EPrimType : int; }
namespace NRadEngine { enum EPixelShaderRate : int; }
namespace NRadEngine { struct SGTextureData; }
namespace NRadEngine { struct SGReadbackTexture2D; }
namespace NRadEngine { struct SGReadbackBuffer; }
namespace NRadEngine { struct SGIndirectArgs; }
namespace NRadEngine { class C3iVector; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { struct SGTextureBuffer; }
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { enum EEQAASamples : int; }
namespace NRadEngine { struct SGIndexBuffer; }
namespace NRadEngine { struct SGTimer; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGRenderTargetLayout; }
namespace NRadEngine { struct SGGPUFence; }
namespace NRadEngine {
class CGRawInterface {
public:
protected:
    static ::NRadEngine::SGSamplerState linearclamp;
    static ::NRadEngine::SGSamplerState linearwrap;
    static ::NRadEngine::SGSamplerState linearborder;
    static ::NRadEngine::SGSamplerState pointclamp;
    static ::NRadEngine::SGSamplerState pointwrap;
    static ::NRadEngine::SGSamplerState shadowcompare;
    static ::NRadEngine::SGBlendState blendstates[18];
    static ::NRadEngine::CGRasterizerState rasterizerstates[4][2];
public:
    static int Initialize();
    static int Shutdown();
    static int InitializeResources();
    static int ShutdownResources();
    static int InitCommon();
    static int ShutdownCommon();
    static void DeferredFreeAllocations(unsigned int);
    static int CreateVertexShader(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, ::NRadEngine::SGVertexShader &);
    static int CreateHullShader(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, ::NRadEngine::SGHullShader &);
    static int CreateDomainShader(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, ::NRadEngine::SGDomainShader &);
    static int CreateGeometryShader(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, ::NRadEngine::SGGeometryShader &);
    static int CreatePixelShader(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, const ::NRadEngine::CTable<unsigned int> &, ::NRadEngine::SGPixelShader &);
    static int CreateComputeShader(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, ::NRadEngine::SGComputeShader &);
    static void DestroyInputBuffer(::NRadEngine::SGBufferInput &);
    static void BuildShaderPath(const char *, ::NRadEngine::CFixedStringT<512> &, unsigned int);
    static int LoadShaderData(const char *, ::NRadEngine::CMemBlock &, ::NRadEngine::CMemBlock &, unsigned int &, ::NRadEngine::CMemBlock &, unsigned int);
    static void DestroyComputeShader(::NRadEngine::SGComputeShader &);
    static void DestroyVertexShader(::NRadEngine::SGVertexShader &);
    static void DestroyHullShader(::NRadEngine::SGHullShader &);
    static void DestroyDomainShader(::NRadEngine::SGDomainShader &);
    static void DestroyGeometryShader(::NRadEngine::SGGeometryShader &);
    static void DestroyPixelShader(::NRadEngine::SGPixelShader &);
    static ::NRadEngine::SGSamplerState GetSampler(const ::NRadEngine::SSamplerData &);
    static void CreateBlendState(const ::NRadEngine::SGBlendStateDesc &, ::NRadEngine::SGBlendState &);
    static void DestroyBlendState(::NRadEngine::SGBlendState &);
    static void SetAppendConsumeOffset(::NRadEngine::SGThreadContext &, ::NRadEngine::EShaderType, ::NRadEngine::EAppendConsumeOffset);
    static void SetAppendConsumeOffset(::NRadEngine::CGSComputeContext &, ::NRadEngine::EAppendConsumeOffset);
    static void UnbindCSInputs(::NRadEngine::SGThreadContext &, unsigned int);
    static void UnbindCSInputs(::NRadEngine::CGSComputeContext &, unsigned int);
    static void UnbindCSOutputs(::NRadEngine::SGThreadContext &, unsigned int);
    static void UnbindCSOutputs(::NRadEngine::CGSComputeContext &, unsigned int);
    static void SetCSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetCSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetCSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetCSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetCSInputTextures(::NRadEngine::SGThreadContext &, ::NRadEngine::SGTexture *, unsigned int, unsigned int);
    static void SetCSInputTextures(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetCSInputTextures(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetCSInputTextures(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetCSInputTextures(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetCSInputTextures(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGTexture *, unsigned int, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::SGThreadContext &, ::NRadEngine::SGBufferInput *, unsigned int, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetCSInputBuffers(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGBufferInput *, unsigned int, unsigned int);
    static void SetCSOutputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureOutput &, unsigned int);
    static void SetCSOutputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, unsigned int);
    static void SetCSOutputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, unsigned int);
    static void SetCSOutputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, unsigned int);
    static void SetCSOutputTextures(::NRadEngine::SGThreadContext &, ::NRadEngine::SGTextureOutput *, unsigned int, unsigned int);
    static void SetCSOutputTextures(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTextureOutput &, unsigned int);
    static void SetCSOutputTextures(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, unsigned int);
    static void SetCSOutputTextures(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, unsigned int);
    static void SetCSOutputTextures(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGTextureOutput &, unsigned int);
    static void SetCSOutputTextures(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGTextureOutput *, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::SGThreadContext &, ::NRadEngine::SGBufferOutput *, unsigned int, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void SetCSOutputBuffers(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGBufferOutput *, unsigned int, unsigned int, unsigned int);
    static void SetCSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetCSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetCSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetCSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetCSSamplers(::NRadEngine::SGThreadContext &, ::NRadEngine::SGSamplerState *, unsigned int, unsigned int);
    static void SetCSSamplers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetCSSamplers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetCSSamplers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetCSSamplers(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetCSSamplers(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGSamplerState *, unsigned int, unsigned int);
    static void SetCSConstantBuffer(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBuffer &, unsigned int);
    static void SetCSConstantBuffer(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBuffer &, unsigned int);
    static void SetVSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, unsigned int, unsigned int, unsigned int);
    static void SetVSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int, unsigned int, unsigned int);
    static void SetVSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int, unsigned int, unsigned int);
    static void SetVSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int, unsigned int, unsigned int);
    static void SetVSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int, unsigned int, unsigned int);
    static void SetVSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, unsigned int, unsigned int, unsigned int);
    static void SetVSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int, unsigned int, unsigned int);
    static void SetVSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int, unsigned int, unsigned int);
    static void SetVSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int, unsigned int, unsigned int);
    static void SetVSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int, unsigned int, unsigned int);
    static void SetVSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, unsigned int, unsigned int, unsigned int);
    static void SetVSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int, unsigned int, unsigned int);
    static void SetVSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int, unsigned int, unsigned int);
    static void SetVSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int, unsigned int, unsigned int);
    static void UnbindVSInputs(::NRadEngine::SGThreadContext &, unsigned int, unsigned int, unsigned int);
    static void SetHSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetHSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetHSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetHSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetHSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetHSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetHSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetHSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetHSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetHSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetHSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetHSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetHSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetHSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void UnbindHSInputs(::NRadEngine::SGThreadContext &, unsigned int);
    static void SetDSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, unsigned int, unsigned int);
    static void SetDSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int, unsigned int);
    static void SetDSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int, unsigned int);
    static void SetDSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int, unsigned int);
    static void SetDSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int, unsigned int);
    static void SetDSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, unsigned int, unsigned int);
    static void SetDSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int, unsigned int);
    static void SetDSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int, unsigned int);
    static void SetDSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int, unsigned int);
    static void SetDSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int, unsigned int);
    static void SetDSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, unsigned int, unsigned int);
    static void SetDSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int, unsigned int);
    static void SetDSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int, unsigned int);
    static void SetDSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int, unsigned int);
    static void UnbindDSInputs(::NRadEngine::SGThreadContext &, unsigned int, unsigned int);
    static void SetPSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetPSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetPSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetPSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetPSInputTextures(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGTexture &, unsigned int);
    static void SetPSInputTextures(::NRadEngine::SGThreadContext &, ::NRadEngine::SGTexture *, unsigned int, unsigned int);
    static void SetPSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetPSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetPSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetPSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetPSInputBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, unsigned int);
    static void SetPSInputBuffers(::NRadEngine::SGThreadContext &, ::NRadEngine::SGBufferInput *, unsigned int, unsigned int);
    static void SetPSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetPSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetPSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetPSSamplers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, const ::NRadEngine::SGSamplerState &, unsigned int);
    static void SetPSSamplers(::NRadEngine::SGThreadContext &, ::NRadEngine::SGSamplerState *, unsigned int, unsigned int);
    static void UnbindPSInputs(::NRadEngine::SGThreadContext &, unsigned int);
    static void SetComputeShader(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGComputeShader &);
    static void SetComputeShader(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGComputeShader &);
    static void SetVertexShader(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGVertexShader &);
    static void SetTessellationShaders(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGVertexShader &, const ::NRadEngine::SGHullShader &, const ::NRadEngine::SGDomainShader &, unsigned int);
    static void SetGeometryShader(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGGeometryShader &);
    static void SetPixelShader(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGPixelShader &);
    static void UnbindComputeShader(::NRadEngine::SGThreadContext &);
    static void UnbindVertexShader(::NRadEngine::SGThreadContext &, unsigned int);
    static void UnbindTessellationShaders(::NRadEngine::SGThreadContext &);
    static void UnbindGeometryShader(::NRadEngine::SGThreadContext &);
    static void UnbindPixelShader(::NRadEngine::SGThreadContext &);
    static void SetBlendState(::NRadEngine::SGThreadContext &, ::NRadEngine::SGBlendState &);
    static void SetBlendState(::NRadEngine::SGThreadContext &, ::NRadEngine::SGBlendState &, const ::NRadEngine::C4Vector &);
    static void SetBlendMode(::NRadEngine::SGThreadContext &, ::NRadEngine::EBlendMode);
    static void SetBlendMode(::NRadEngine::SGThreadContext &, ::NRadEngine::EBlendMode, const ::NRadEngine::C4Vector &);
    static const ::NRadEngine::SGBlendState & GetBlendState(::NRadEngine::EBlendMode);
    static void LockBlendState(::NRadEngine::SGThreadContext &);
    static void UnlockBlendState(::NRadEngine::SGThreadContext &);
    static const ::NRadEngine::SGRasterizerState & GetRasterizerState(::NRadEngine::ERasterizerState, unsigned int);
    static void SetRasterizerState(::NRadEngine::SGThreadContext &, ::NRadEngine::ERasterizerState, unsigned int);
    static const ::NRadEngine::SGDepthStencilState & GetDepthStencilState(unsigned int);
    static const ::NRadEngine::SGDepthStencilStateDesc & GetDepthStencilStateDesc(unsigned int);
    static unsigned int AddDepthStencilState(const ::NRadEngine::SGDepthStencilStateDesc &);
    static void RemoveDepthStencilState(unsigned int);
    static void SetDepthStencilState(::NRadEngine::SGThreadContext &, unsigned int);
    static void UnbindRenderTargets(::NRadEngine::SGThreadContext &, unsigned int);
    static void UnbindStreamOutBuffers();
    static void UnbindIAResources(::NRadEngine::SGThreadContext &);
    static void SetRenderTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &);
    static void SetRenderTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &, const ::NRadEngine::SGRenderTarget &);
    static void SetRenderTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget *, unsigned int, const ::NRadEngine::SGDepthTarget &);
    static void SetViewport(::NRadEngine::SGThreadContext &, unsigned int, unsigned int, unsigned int, unsigned int, float, float);
    static void SetScissor(::NRadEngine::SGThreadContext &, unsigned int, unsigned int, unsigned int, unsigned int);
    static void SetPrimitiveType(::NRadEngine::SGThreadContext &, ::NRadEngine::EPrimType);
    static void SetGSRingBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGVertexShader &, const ::NRadEngine::SGDomainShader &, const ::NRadEngine::SGGeometryShader &);
    static void SetActiveShaderStages(::NRadEngine::SGThreadContext &, unsigned int, unsigned int);
    static void SetPSRate(::NRadEngine::SGThreadContext &, ::NRadEngine::EPixelShaderRate);
    static void ClearRenderTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &, const ::NRadEngine::C4Vector &);
    static void GenerateMips(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureData &);
    static void CopyToReadbackTexture(::NRadEngine::SGThreadContext &, ::NRadEngine::SGReadbackTexture2D &, const ::NRadEngine::SGRenderTarget &);
    static void CopyToReadbackBuffer(::NRadEngine::SGThreadContext &, ::NRadEngine::SGReadbackBuffer &, const ::NRadEngine::SGBuffer &);
    static void CopyToReadbackBuffer(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGReadbackBuffer &, const ::NRadEngine::SGBuffer &);
    static void CopyAppendBufferCount(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBuffer &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int, ::NRadEngine::EShaderType);
    static void CopyAppendBufferCount(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBuffer &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void CopyAppendBufferCount(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGIndirectArgs &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int, ::NRadEngine::EShaderType);
    static void CopyAppendBufferCount(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGIndirectArgs &, const ::NRadEngine::SGBufferOutput &, unsigned int, unsigned int);
    static void StoreAppendBufferCount(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &, unsigned int, ::NRadEngine::EShaderType);
    static void StoreAppendBufferCount(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &, unsigned int);
    static void CopyBuffer(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBuffer &, const ::NRadEngine::SGBuffer &, unsigned int);
    static void CopyBuffer(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBuffer &, const ::NRadEngine::SGBuffer &, unsigned int);
    static void CopyRenderTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &, const ::NRadEngine::SGRenderTarget &, unsigned int);
    static void CopyRenderTargetRegion(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &, const ::NRadEngine::SGRenderTarget &, const ::NRadEngine::C3iVector &, unsigned int, const ::NRadEngine::CBox *, unsigned int, unsigned int);
    static void CopyDepthTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGDepthTarget &, const ::NRadEngine::SGDepthTarget &, unsigned int);
    static void CopyTexture(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureData &, const ::NRadEngine::SGTextureData &, unsigned int);
    static void CopyTexture(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureData &, const ::NRadEngine::SGRenderTarget &, unsigned int);
    static void CopyTextureRegion(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureData &, const ::NRadEngine::SGTextureData &, const ::NRadEngine::C3iVector &, unsigned int, const ::NRadEngine::CBox *, unsigned int, unsigned int);
    static void CopyTextureSubresource(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureBuffer &, const ::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    static void CopyTextureSubresource(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTextureBuffer &, const ::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    static void ResolveRenderTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &, const ::NRadEngine::SGRenderTarget &, ::NRadEngine::ETextureFormat, unsigned int, unsigned int);
    static void ClearBufferOutput(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &, unsigned int);
    static void ClearBufferOutput(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &, unsigned int);
    static void GetTextureInfo(const ::NRadEngine::SGTextureData &, unsigned int &, unsigned int &, ::NRadEngine::EEQAASamples &);
    static void GetRenderTargetInfo(const ::NRadEngine::SGRenderTarget &, unsigned int &, unsigned int &);
    static void Draw(::NRadEngine::SGThreadContext &, unsigned int);
    static void DrawIndexed(::NRadEngine::SGThreadContext &, unsigned int, const ::NRadEngine::SGIndexBuffer &, unsigned __int64, unsigned __int64);
    static void DrawIndexedInstanced(::NRadEngine::SGThreadContext &, unsigned int, const ::NRadEngine::SGIndexBuffer &, unsigned __int64, unsigned int, unsigned int);
    static void DrawIndirect(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGIndirectArgs &, unsigned int);
    static void DrawIndexedIndirect(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGIndirectArgs &, const ::NRadEngine::SGIndexBuffer &, unsigned __int64, unsigned __int64, unsigned int);
    static void FlushGPUCaches(::NRadEngine::SGThreadContext &, unsigned int);
    static void FlushGPUCaches(::NRadEngine::CGSComputeContext &);
    static void InvalidateL1Cache(::NRadEngine::SGThreadContext &, unsigned int);
    static void InvalidateL1Cache(::NRadEngine::CGSComputeContext &);
    static void BeginComputeTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &);
    static void BeginComputeTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureOutput &);
    static void BeginComputeTarget(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &);
    static void BeginComputeTarget(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTextureOutput &);
    static void BeginComputeTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int);
    static void BeginComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int);
    static void SyncBetweenComputeAndCompute(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &);
    static void SyncBetweenComputeAndCompute(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureOutput &);
    static void SyncBetweenComputeAndCompute(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &);
    static void SyncBetweenComputeAndCompute(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTextureOutput &);
    static void SyncBetweenComputeAndCompute(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int);
    static void SyncBetweenComputeAndCompute(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int);
    static void EndComputeTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &);
    static void EndComputeTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureOutput &);
    static void EndComputeTarget(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &);
    static void EndComputeTarget(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTextureOutput &);
    static void EndComputeTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int);
    static void EndComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int);
    static void BeginIndirectComputeTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &);
    static void BeginIndirectComputeTarget(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &);
    static void BeginIndirectComputeTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int);
    static void BeginIndirectComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int);
    static void EndIndirectComputeTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &);
    static void EndIndirectComputeTarget(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &);
    static void EndIndirectComputeTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int);
    static void EndIndirectComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int);
    static void BeginRenderTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &);
    static void BeginRenderTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget *, unsigned int);
    static void EndRenderTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &);
    static void EndRenderTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget *, unsigned int);
    static void SyncOnReadbackTexture(const ::NRadEngine::SGReadbackTexture2D &);
    static void SyncOnReadbackBuffer(const ::NRadEngine::SGReadbackBuffer &);
    static void DisableAutoSync(::NRadEngine::SGThreadContext &);
    static void DisableAutoSync(::NRadEngine::CGSComputeContext &);
    static void EnableAutoSync(::NRadEngine::SGThreadContext &);
    static void EnableAutoSync(::NRadEngine::CGSComputeContext &);
    static void BeginComputeContext(::NRadEngine::CGSComputeContext &);
    static void SubmitComputeContext(::NRadEngine::CGSComputeContext &, ::NRadEngine::CGS::EComputePipe);
    static void Dispatch(::NRadEngine::SGThreadContext &, unsigned int, unsigned int, unsigned int);
    static void Dispatch(::NRadEngine::CGSComputeContext &, unsigned int, unsigned int, unsigned int);
    static void DispatchIndirect(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGIndirectArgs &, unsigned int);
    static void DispatchIndirect(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGIndirectArgs &, unsigned int);
    static void InitTimer(::NRadEngine::SGTimer &);
    static void ShutdownTimer(::NRadEngine::SGTimer &);
    static void BeginTimer(::NRadEngine::SGThreadContext &, ::NRadEngine::SGTimer &);
    static void BeginTimer(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGTimer &);
    static void EndTimer(::NRadEngine::SGThreadContext &, ::NRadEngine::SGTimer &);
    static void EndTimer(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGTimer &);
    static float GetElapsedTime(::NRadEngine::SGThreadContext &, ::NRadEngine::SGTimer &);
    static float GetElapsedTime(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGTimer &);
    static const ::NRadEngine::SGSamplerState & LinearClampSampler();
    static const ::NRadEngine::SGSamplerState & LinearWrapSampler();
    static const ::NRadEngine::SGSamplerState & LinearBorderSampler();
    static const ::NRadEngine::SGSamplerState & PointClampSampler();
    static const ::NRadEngine::SGSamplerState & PointWrapSampler();
    static const ::NRadEngine::SGSamplerState & ShadowCompareSampler();
    static unsigned int DispatchSize(unsigned int, unsigned int);
    static void DeferredGpuFree(::NRadEngine::CAllocator &, const void *);
    static unsigned int RegisterRTLayout();
    static const ::NRadEngine::SGRenderTargetLayout & RTLayout(unsigned int);
    static void SetRTLayout(unsigned int, const ::NRadEngine::SGRenderTargetLayout &);
    static void UnregisterRTLayout(unsigned int);
    static void SignalFence(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64);
    static void SignalFence(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64);
    static void WaitFenceGPU(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64);
    static void WaitFenceGPU(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64);
    static void WaitFenceCPU(const ::NRadEngine::SGGPUFence &, unsigned __int64);
    static void AliasBarrier(::NRadEngine::SGThreadContext &);
    static void AliasBarrier(::NRadEngine::CGSComputeContext &);
    static const ::NRadEngine::SGBufferInput & NullBufferInput();
    static const ::NRadEngine::SGTexture & NullTexture();
#ifndef LEQ_ANDROID  // the Vulkan twins (leq_backend.h)
    static int Initialize_Vk();
    static int Shutdown_Vk();
    static int InitializeResources_Vk();
    static int ShutdownResources_Vk();
    static void DeferredFreeAllocations_Vk(unsigned int);
    static int CreateVertexShader_Vk(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, ::NRadEngine::SGVertexShader &);
    static int CreateHullShader_Vk(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, ::NRadEngine::SGHullShader &);
    static int CreateDomainShader_Vk(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, ::NRadEngine::SGDomainShader &);
    static int CreateGeometryShader_Vk(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, ::NRadEngine::SGGeometryShader &);
    static int CreatePixelShader_Vk(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, const ::NRadEngine::CTable<unsigned int> &, ::NRadEngine::SGPixelShader &);
    static int CreateComputeShader_Vk(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, ::NRadEngine::SGComputeShader &);
    static void DestroyInputBuffer_Vk(::NRadEngine::SGBufferInput &);
    static void DestroyComputeShader_Vk(::NRadEngine::SGComputeShader &);
    static void DestroyVertexShader_Vk(::NRadEngine::SGVertexShader &);
    static void DestroyHullShader_Vk(::NRadEngine::SGHullShader &);
    static void DestroyDomainShader_Vk(::NRadEngine::SGDomainShader &);
    static void DestroyGeometryShader_Vk(::NRadEngine::SGGeometryShader &);
    static void DestroyPixelShader_Vk(::NRadEngine::SGPixelShader &);
    static ::NRadEngine::SGSamplerState GetSampler_Vk(const ::NRadEngine::SSamplerData &);
    static void CreateBlendState_Vk(const ::NRadEngine::SGBlendStateDesc &, ::NRadEngine::SGBlendState &);
    static void DestroyBlendState_Vk(::NRadEngine::SGBlendState &);
    static void CopyToReadbackTexture_Vk(::NRadEngine::SGThreadContext &, ::NRadEngine::SGReadbackTexture2D &, const ::NRadEngine::SGRenderTarget &);
    static void CopyToReadbackBuffer_Vk(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGReadbackBuffer &, const ::NRadEngine::SGBuffer &);
    static void CopyRenderTarget_Vk(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &, const ::NRadEngine::SGRenderTarget &, unsigned int);
    static void CopyDepthTarget_Vk(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGDepthTarget &, const ::NRadEngine::SGDepthTarget &, unsigned int);
    static void CopyTexture_Vk(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureData &, const ::NRadEngine::SGTextureData &, unsigned int);
    static void CopyTextureSubresource_Vk(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGTextureBuffer &, const ::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    static void ResolveRenderTarget_Vk(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &, const ::NRadEngine::SGRenderTarget &, ::NRadEngine::ETextureFormat, unsigned int, unsigned int);
    static void GetTextureInfo_Vk(const ::NRadEngine::SGTextureData &, unsigned int &, unsigned int &, ::NRadEngine::EEQAASamples &);
    static void GetRenderTargetInfo_Vk(const ::NRadEngine::SGRenderTarget &, unsigned int &, unsigned int &);
    static void DisableAutoSync_Vk(::NRadEngine::SGThreadContext &);
    static void DisableAutoSync_Vk(::NRadEngine::CGSComputeContext &);
    static void EnableAutoSync_Vk(::NRadEngine::SGThreadContext &);
    static void EnableAutoSync_Vk(::NRadEngine::CGSComputeContext &);
    static void InitTimer_Vk(::NRadEngine::SGTimer &);
    static void ShutdownTimer_Vk(::NRadEngine::SGTimer &);
    static void BeginTimer_Vk(::NRadEngine::SGThreadContext &, ::NRadEngine::SGTimer &);
    static void EndTimer_Vk(::NRadEngine::SGThreadContext &, ::NRadEngine::SGTimer &);
    static float GetElapsedTime_Vk(::NRadEngine::SGThreadContext &, ::NRadEngine::SGTimer &);
    static const ::NRadEngine::SGBufferInput & NullBufferInput_Vk();
    static const ::NRadEngine::SGTexture & NullTexture_Vk();
#endif
};
}
static_assert(sizeof(::NRadEngine::CGRawInterface) == 1, "sizeof NRadEngine::CGRawInterface");

namespace NRadEngine {
inline void CGRawInterface::BeginComputeTarget(SGThreadContext &context, const SGBufferOutput &buffer) { BeginComputeTargets(context, &buffer, 1, NULL, 0); }
inline void CGRawInterface::BeginComputeTarget(CGSComputeContext &context, const SGBufferOutput &buffer) { BeginComputeTargets(context, &buffer, 1, NULL, 0); }
inline void CGRawInterface::BeginComputeTarget(CGSComputeContext &context, const SGTextureOutput &texture) { BeginComputeTargets(context, NULL, 0, &texture, 1); }
inline void CGRawInterface::EndComputeTarget(SGThreadContext &context, const SGBufferOutput &buffer) { EndComputeTargets(context, &buffer, 1, NULL, 0); }
inline const SGSamplerState &CGRawInterface::LinearClampSampler() { return linearclamp; }
inline const SGSamplerState &CGRawInterface::LinearWrapSampler() { return linearwrap; }
inline const SGSamplerState &CGRawInterface::PointWrapSampler() { return pointwrap; }
}

namespace NRadEngine {
inline const SGSamplerState &CGRawInterface::PointClampSampler() { return pointclamp; }
}

namespace NRadEngine {
inline const SGSamplerState &CGRawInterface::ShadowCompareSampler() { return shadowcompare; }
}

inline const ::NRadEngine::SGSamplerState & NRadEngine::CGRawInterface::LinearBorderSampler() { return linearborder; }

inline void NRadEngine::CGRawInterface::BeginComputeTarget(SGThreadContext &context, const SGTextureOutput &texture) { BeginComputeTargets(context, NULL, 0, &texture, 1); }

inline void NRadEngine::CGRawInterface::SetGSRingBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGVertexShader &, const ::NRadEngine::SGDomainShader &, const ::NRadEngine::SGGeometryShader &) {}
inline void NRadEngine::CGRawInterface::SetPSRate(::NRadEngine::SGThreadContext &, ::NRadEngine::EPixelShaderRate) {}
inline void NRadEngine::CGRawInterface::SyncOnReadbackBuffer(const ::NRadEngine::SGReadbackBuffer &) {}
