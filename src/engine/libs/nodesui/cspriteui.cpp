#include "engine/libs/nodesui/cspriteui.h"
#include "nodesui/cspriteui.h"
#include "nodesui/cnodeui.h"
#include "numerics/c2vector.h"
#include "scene/c3dscenegraph.h"
#include "gs/cgsprite.h"
#include "nodes/cnode3d.h"
#include "numerics/cquad.h"
#include "numerics/ctransf.h"
#include "engine/libs/scene/c3dscenegraph.h"
#include "numerics/c34matrix.h"
#include "numerics/c44matrix.h"
#include "gs/cgspriterenderer.h"
#include "gui/gui.h"
#include "essentials/cglobal.h"

namespace NRadEngine {
void CSpriteUI::Render(const SRenderContext &context)
{
    CNodeUI::Render(context);

    CGRenderer &grenderer = *context.renderer;
    CGlobal<CGSpriteRenderer> renderer(0);
    C34Matrix worldmat;
    ComputeLocalToWorld(worldmat);
    renderer->Render(grenderer, *context.collector, sprite, priority, C44Matrix(worldmat), scol, 0);
}
}

namespace NRadEngine {
inline CQuad CGSprite::Extents() const { return CQuad(emin, emax); }
inline unsigned int CQuad::Invalid() const { return l.x > h.x || l.y > h.y; }

void CSpriteUI::UpdateCurrentSize() {
    const CQuad &extents = sprite.Extents();
    if (extents.Invalid()) {
        cursize = C2Vector(0.0f);
    } else {
        const C2Vector &diag = extents.Diagonal();
        const CTransfQS &transf = ToLocal();
        cursize = diag * C2Vector(transf.S().x, transf.S().y);
    }
}
}

namespace NRadEngine {
CSpriteUI::~CSpriteUI()
{
    sprite.Reset();
}
}

#include "engine/libs/essentials/csymbol64.h"
unsigned __int64 NRadEngine::CSpriteUI::AddQuadPrimitive(::NRadEngine::CSymbol64 a0, unsigned __int64 a1) { return sprite.AddQuadPrimitive(a0, a1, 0); }

#include "engine/libs/font/cfont.h"
namespace NRadEngine {
#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
unsigned __int64 CSpriteUI::AddTextPrimitive(const char *text, const STextSpec &spec, CQuad *quads) {
    CGlobal<CFont> font(0);
    RAD_ASSERT(font.Instance() != 0);
    return font->Print(sprite, text, spec, quads);
}
#endif
}
