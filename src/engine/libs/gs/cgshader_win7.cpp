#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/numerics/srbftypes.h"
#include "gs/cgshader.h"
#include "gs/cgs_win_xb1.h"
#include "gs/cgstatecache_win7.h"
#include "gs/data/cgvertexformat.h"
#include "essentials/csymbol64.h"
#include "gs/gstypes.h"
#include "gs/leq_backend.h"

namespace NRadEngine { extern CGSContext gContext; }

int NRadEngine::CGShaderProgram::Initialize(::NRadEngine::CGStateCache * statecache, ::NRadEngine::EShaderType type, void * header, unsigned int headersize, void * bytecode, unsigned int bytecodesize, unsigned int apitype, unsigned int permutation_, ::NRadEngine::CSymbol64 assetid, unsigned int hash, const ::NRadEngine::CGVertexFormat & inputfmt, unsigned int rootsignaturehash, const ::NRadEngine::CTable<unsigned int> & psusagetable)
{
    if (!LeqVulkan() && gContext.device == NULL)
        return 0;

    shaderhash = hash;
    permutation = permutation_;
    shadertype = type;

    unsigned int created = 0;
    int erval;

    switch (type)
    {
    case eVertexShader:
        erval = statecache->GetVertexShader(header, headersize, hash, shaderdata.vs, created);
        if (erval)
            return erval;
        break;
    case eHullShader:
        erval = statecache->GetHullShader(header, headersize, hash, shaderdata.hs, created);
        if (erval)
            return erval;
        break;
    case eDomainShader:
        erval = statecache->GetDomainShader(header, headersize, hash, shaderdata.ds, created);
        if (erval)
            return erval;
        break;
    case eGeometryShader:
        erval = statecache->GetGeometryShader(header, headersize, hash, shaderdata.gs, created);
        if (erval)
            return erval;
        break;
    case ePixelShader:
        erval = statecache->GetPixelShader(header, headersize, hash, shaderdata.ps, created);
        if (erval)
            return erval;
        break;
    }

    if (created)
        memsize = bytecodesize;
    else
        memsize = 0;

    initialized = 1;
    return 0;
}

namespace NRadEngine {
void CGShaderProgram::Shutdown(CGStateCache *statecache, CSymbol64 assetid) {
    if (shadertype == (EShaderType)6) return;
    switch ((int)shadertype) {
    case 0: statecache->ReleaseVertexShader(shaderhash, shaderdata.vs); break;
    case 1: statecache->ReleaseHullShader(shaderhash, shaderdata.hs); break;
    case 2: statecache->ReleaseDomainShader(shaderhash, shaderdata.ds); break;
    case 3: statecache->ReleaseGeometryShader(shaderhash, shaderdata.gs); break;
    case 4: statecache->ReleasePixelShader(shaderhash, shaderdata.ps); break;
    }
    shadertype = (EShaderType)6;
    memsize = 0;
}
}
