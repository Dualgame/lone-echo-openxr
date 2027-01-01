#pragma once

#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SPosNormal; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine {
struct SPosNormTex0Tex1ColorTangent {
public:
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C3Vector norm;
    ::NRadEngine::C2Vector texcoord;
    ::NRadEngine::C2Vector flipbookinfo;
    unsigned int color;
    ::NRadEngine::C4Vector tangent;
    static ::NRadEngine::CGVertexFormat VertexFormat();
};
}
static_assert(sizeof(::NRadEngine::SPosNormTex0Tex1ColorTangent) == 60, "sizeof NRadEngine::SPosNormTex0Tex1ColorTangent");
static_assert(offsetof(::NRadEngine::SPosNormTex0Tex1ColorTangent, pos) == 0, "offsetof NRadEngine::SPosNormTex0Tex1ColorTangent::pos");
static_assert(offsetof(::NRadEngine::SPosNormTex0Tex1ColorTangent, norm) == 12, "offsetof NRadEngine::SPosNormTex0Tex1ColorTangent::norm");
static_assert(offsetof(::NRadEngine::SPosNormTex0Tex1ColorTangent, texcoord) == 24, "offsetof NRadEngine::SPosNormTex0Tex1ColorTangent::texcoord");
static_assert(offsetof(::NRadEngine::SPosNormTex0Tex1ColorTangent, flipbookinfo) == 32, "offsetof NRadEngine::SPosNormTex0Tex1ColorTangent::flipbookinfo");
static_assert(offsetof(::NRadEngine::SPosNormTex0Tex1ColorTangent, color) == 40, "offsetof NRadEngine::SPosNormTex0Tex1ColorTangent::color");
static_assert(offsetof(::NRadEngine::SPosNormTex0Tex1ColorTangent, tangent) == 44, "offsetof NRadEngine::SPosNormTex0Tex1ColorTangent::tangent");
namespace NRadEngine {
struct SPosColor {
    SPosColor(float, float, float, unsigned int);
    ::NRadEngine::C3Vector pos;
    unsigned int color;
    static ::NRadEngine::CGVertexFormat VertexFormat();
};
}
static_assert(sizeof(::NRadEngine::SPosColor) == 16, "sizeof NRadEngine::SPosColor");
static_assert(offsetof(::NRadEngine::SPosColor, pos) == 0, "offsetof NRadEngine::SPosColor::pos");
static_assert(offsetof(::NRadEngine::SPosColor, color) == 12, "offsetof NRadEngine::SPosColor::color");
namespace NRadEngine {
struct SPosTex {
    SPosTex(float = 0.0f, float = 0.0f, float = 0.0f, float = 0.0f, float = 0.0f);
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C2Vector uv;
    static ::NRadEngine::CGVertexFormat VertexFormat();
};
}
static_assert(sizeof(::NRadEngine::SPosTex) == 20, "sizeof NRadEngine::SPosTex");
static_assert(offsetof(::NRadEngine::SPosTex, pos) == 0, "offsetof NRadEngine::SPosTex::pos");
static_assert(offsetof(::NRadEngine::SPosTex, uv) == 12, "offsetof NRadEngine::SPosTex::uv");
namespace NRadEngine {
struct SPosTexColor {
    SPosTexColor(float, float, float, float, float, unsigned int);
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C2Vector uv;
    unsigned int color;
    static ::NRadEngine::CGVertexFormat VertexFormat();
};
}
static_assert(sizeof(::NRadEngine::SPosTexColor) == 24, "sizeof NRadEngine::SPosTexColor");
static_assert(offsetof(::NRadEngine::SPosTexColor, pos) == 0, "offsetof NRadEngine::SPosTexColor::pos");
static_assert(offsetof(::NRadEngine::SPosTexColor, uv) == 12, "offsetof NRadEngine::SPosTexColor::uv");
static_assert(offsetof(::NRadEngine::SPosTexColor, color) == 20, "offsetof NRadEngine::SPosTexColor::color");
namespace NRadEngine {
struct SPosTex0Tex1Color {
    SPosTex0Tex1Color(float, float, float, float, float, float, float, unsigned int);
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C2Vector uv0;
    ::NRadEngine::C2Vector uv1;
    unsigned int color;
    static ::NRadEngine::CGVertexFormat VertexFormat();
};
}
static_assert(sizeof(::NRadEngine::SPosTex0Tex1Color) == 32, "sizeof NRadEngine::SPosTex0Tex1Color");
static_assert(offsetof(::NRadEngine::SPosTex0Tex1Color, pos) == 0, "offsetof NRadEngine::SPosTex0Tex1Color::pos");
static_assert(offsetof(::NRadEngine::SPosTex0Tex1Color, uv0) == 12, "offsetof NRadEngine::SPosTex0Tex1Color::uv0");
static_assert(offsetof(::NRadEngine::SPosTex0Tex1Color, uv1) == 20, "offsetof NRadEngine::SPosTex0Tex1Color::uv1");
static_assert(offsetof(::NRadEngine::SPosTex0Tex1Color, color) == 28, "offsetof NRadEngine::SPosTex0Tex1Color::color");
namespace NRadEngine {
struct SPosNormal {
    SPosNormal(float, float, float, float, float, float);
    SPosNormal(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C3Vector nml;
    static ::NRadEngine::CGVertexFormat VertexFormat();
};
}
static_assert(sizeof(::NRadEngine::SPosNormal) == 24, "sizeof NRadEngine::SPosNormal");
static_assert(offsetof(::NRadEngine::SPosNormal, pos) == 0, "offsetof NRadEngine::SPosNormal::pos");
static_assert(offsetof(::NRadEngine::SPosNormal, nml) == 12, "offsetof NRadEngine::SPosNormal::nml");
namespace NRadEngine {
struct SPosNormalTexColor : public ::NRadEngine::SPosNormal {
    SPosNormalTexColor(float, float, float, float, float, float, float, float, unsigned int);
    SPosNormalTexColor(const ::NRadEngine::SPosNormal &, const ::NRadEngine::C4Vector &);
    ::NRadEngine::C2Vector uv;
    unsigned int clr;
    static ::NRadEngine::CGVertexFormat VertexFormat();
};
}
static_assert(sizeof(::NRadEngine::SPosNormalTexColor) == 36, "sizeof NRadEngine::SPosNormalTexColor");
static_assert(offsetof(::NRadEngine::SPosNormalTexColor, uv) == 24, "offsetof NRadEngine::SPosNormalTexColor::uv");
static_assert(offsetof(::NRadEngine::SPosNormalTexColor, clr) == 32, "offsetof NRadEngine::SPosNormalTexColor::clr");

namespace NRadEngine {
inline SPosTex::SPosTex(float x, float y, float z, float u, float v) : pos(x, y, z), uv(u, v) {}
}
