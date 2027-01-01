#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/csphere.h"
#include <stddef.h>
#include "physics/cphgeo.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/cgeomath_impl.h"
#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"
#include "engine/libs/numerics/c3ivector.h"
#include "engine/libs/numerics/cbox.h"
#include <float.h>
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/numerics/crange.h"
namespace NRadEngine { struct SPhSphereTreeBuilderNode; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { struct SPhSphereTreeBuilderPair; }
namespace NRadEngine {
struct SPhSphereTreeBuilderNode {
public:
    unsigned __int64 level;
    ::NRadEngine::CSphere sphere;
    ::NRadEngine::CQuaternion orient;
    unsigned __int64 parent;
    ::NRadEngine::CTable<unsigned __int64> children;
    unsigned __int64 CountChildren(::NRadEngine::CTableXT<::NRadEngine::SPhSphereTreeBuilderNode> &) const;
    void AddSpheres(::NRadEngine::CTable<::NRadEngine::CSphere> &, ::NRadEngine::CTableXT<::NRadEngine::SPhSphereTreeBuilderNode> &) const;
    void UpdateBounds(::NRadEngine::CTableXT<::NRadEngine::SPhSphereTreeBuilderNode> &);
    void AddChild(unsigned __int64, ::NRadEngine::CTableXT<::NRadEngine::SPhSphereTreeBuilderNode> &);
};
}
static_assert(sizeof(::NRadEngine::SPhSphereTreeBuilderNode) == 104, "sizeof NRadEngine::SPhSphereTreeBuilderNode");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderNode, level) == 0, "offsetof NRadEngine::SPhSphereTreeBuilderNode::level");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderNode, sphere) == 8, "offsetof NRadEngine::SPhSphereTreeBuilderNode::sphere");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderNode, orient) == 24, "offsetof NRadEngine::SPhSphereTreeBuilderNode::orient");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderNode, parent) == 40, "offsetof NRadEngine::SPhSphereTreeBuilderNode::parent");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderNode, children) == 48, "offsetof NRadEngine::SPhSphereTreeBuilderNode::children");
namespace NRadEngine {
struct SPhSphereTreeBuilderPair {
public:
    unsigned __int64 node0;
    unsigned __int64 node1;
    unsigned __int64 node0i;
    unsigned __int64 node1i;
    unsigned __int64 node0c;
    unsigned __int64 node1c;
    ::NRadEngine::CSphere sphere;
    ::NRadEngine::CTableXT<::NRadEngine::SPhSphereTreeBuilderNode> * nodes;
    SPhSphereTreeBuilderPair();
    void CacheSphere() const;
    static unsigned int HasHigherPriority(const ::NRadEngine::SPhSphereTreeBuilderPair &, const ::NRadEngine::SPhSphereTreeBuilderPair &);
};
}
static_assert(sizeof(::NRadEngine::SPhSphereTreeBuilderPair) == 72, "sizeof NRadEngine::SPhSphereTreeBuilderPair");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderPair, node0) == 0, "offsetof NRadEngine::SPhSphereTreeBuilderPair::node0");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderPair, node1) == 8, "offsetof NRadEngine::SPhSphereTreeBuilderPair::node1");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderPair, node0i) == 16, "offsetof NRadEngine::SPhSphereTreeBuilderPair::node0i");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderPair, node1i) == 24, "offsetof NRadEngine::SPhSphereTreeBuilderPair::node1i");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderPair, node0c) == 32, "offsetof NRadEngine::SPhSphereTreeBuilderPair::node0c");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderPair, node1c) == 40, "offsetof NRadEngine::SPhSphereTreeBuilderPair::node1c");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderPair, sphere) == 48, "offsetof NRadEngine::SPhSphereTreeBuilderPair::sphere");
static_assert(offsetof(::NRadEngine::SPhSphereTreeBuilderPair, nodes) == 64, "offsetof NRadEngine::SPhSphereTreeBuilderPair::nodes");
#include <math.h>
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/physics/cphparticle.h"
#include "essentials/utils.h"

namespace NRadEngine {
#define RAD_ATTACH_TABLE(table)                                             \
    if (table.used) {                                                       \
        char *mem_ = 0;                                                     \
        if (int erval = s.Attach(mem_, table.used * sizeof(*table.mem.ptr))) \
            return erval;                                                   \
        table.mem.ptr = (decltype(table.mem.ptr))mem_;                      \
    }

int SPhGeoFull::AttachToStream(CStream &s)
{
    RAD_ATTACH_TABLE(particles)
    RAD_ATTACH_TABLE(triangles)
    RAD_ATTACH_TABLE(edges)
    RAD_ATTACH_TABLE(tetras)
    RAD_ATTACH_TABLE(subbodies)
    RAD_ATTACH_TABLE(pnormals)
    RAD_ATTACH_TABLE(poffsetp)
    RAD_ATTACH_TABLE(partown)
    RAD_ATTACH_TABLE(edgeown)
    RAD_ATTACH_TABLE(adjacency)
    RAD_ATTACH_TABLE(adjpar)
    RAD_ATTACH_TABLE(adjedg)
    RAD_ATTACH_TABLE(adjtri)
    RAD_ATTACH_TABLE(adjtet)
    RAD_ATTACH_TABLE(indepidx)
    RAD_ATTACH_TABLE(indedgepass)
    RAD_ATTACH_TABLE(tnormals)
    RAD_ATTACH_TABLE(qqinv)
    RAD_ATTACH_TABLE(partj)
    RAD_ATTACH_TABLE(anchors)
    RAD_ATTACH_TABLE(attachpoints)
    RAD_ATTACH_TABLE(clindices)
    RAD_ATTACH_TABLE(clweights)
    RAD_ATTACH_TABLE(cloffsets)
    RAD_ATTACH_TABLE(clusters)
    RAD_ATTACH_TABLE(pindices)
    RAD_ATTACH_TABLE(pweights)
    RAD_ATTACH_TABLE(poffsets)
    RAD_ATTACH_TABLE(tetraxs)
    RAD_ATTACH_TABLE(tetraxps)
    RAD_ATTACH_TABLE(trifx)
    RAD_ATTACH_TABLE(longrangect)
    return 0;
}
#undef RAD_ATTACH_TABLE
}

namespace NRadEngine {
#define RAD_ATTACH_TABLE(table)                                             \
    if (table.used) {                                                       \
        char *mem_ = 0;                                                     \
        if (int erval = s.Attach(mem_, table.used * sizeof(*table.mem.ptr))) \
            return erval;                                                   \
        table.mem.ptr = (decltype(table.mem.ptr))mem_;                      \
    }

int SPhGeoSphere::AttachToStream(CStream &s)
{
    RAD_ATTACH_TABLE(particles)
    RAD_ATTACH_TABLE(pnormals)
    RAD_ATTACH_TABLE(poffsetp)
    RAD_ATTACH_TABLE(porient)
    RAD_ATTACH_TABLE(sphnodes)
    return sphgrid.AttachToStream(s);
}
#undef RAD_ATTACH_TABLE
}

namespace NRadEngine {
int CPhGeo::AttachToStream(CStream &s)
{
    unsigned __int64 *records = 0;
    RAD_RETURN_ON_ERROR(s.Attach(1, records));
    if (*records & 1) {
        RAD_RETURN_ON_ERROR(s.Attach(1, full));
        RAD_RETURN_ON_ERROR(full->AttachToStream(s));
    }
    if (*records & 2) {
        RAD_RETURN_ON_ERROR(s.Attach(1, sphere));
        RAD_RETURN_ON_ERROR(sphere->AttachToStream(s));
    }
    if (HasFull())
        SetFullMode();
    else
        SetSphereMode();
    return 0;
}
}

namespace NRadEngine {
static unsigned int EdgeIsConvex(const CPhGeo &geo, unsigned __int64 i)
{
    RAD_ASSERT(geo.FullIsDynamic());
    const CPhEdge &edge = geo.Full().edges[i];
    if (edge.t1 == 0xffffffff)
        return 1;
    const CPhTriangle &tri = geo.Full().triangles[edge.t1];
    const C3Vector &p0 = geo.Full().particles[tri.p0].p;
    const C3Vector &p1 = geo.Full().particles[tri.p1].p;
    const C3Vector &p2 = geo.Full().particles[tri.p2].p;
    C3Vector normal = C3Vector::Cross(p1 - p0, p2 - p0).Normalized();
    return C3Vector::Dot((geo.Full().particles[edge.p2].p - geo.Full().particles[edge.p0].p).Normalized(), normal) < FLT_EPSILON ? 1 : 0;
}
}

namespace NRadEngine {
void CPhGeo::PrepareParticlesAndTriangles(CTable<SPhVertex> &verts)
{
    RAD_ASSERT(verts.Used());
    RAD_ASSERT(HasFull());
    CTable<SPhVertex> sorted(verts);
    sorted.Sort<SVertexSort>();
    verts.Reset();
    CTable<unsigned int> imap(CMemParmsT<unsigned __int64>(sorted.Used(), 0, CMemoryContext::CurrentPtr()));
    imap.GrowAll(0u);
    C3Vector compare = sorted[0].p;
    CPhParticle pdef;
    CTable<CPhParticle> particles(CMemParmsT<unsigned __int64>(2048, 2048, CMemoryContext::CurrentPtr()));
    pdef.p = compare;
    particles.Grow(pdef);
    for (unsigned __int64 i = 1; i < sorted.Used(); ++i) {
        if (sorted[i].p != compare) {
            compare = sorted[i].p;
            pdef.p = compare;
            particles.Grow(pdef);
        }
        imap[sorted[i].i] = (unsigned int)particles.Last();
    }
    for (unsigned __int64 i = 0; i < full->triangles.Used(); ++i) {
        CPhTriangle &tri = full->triangles[i];
        tri.p0 = imap[tri.p0];
        tri.p1 = imap[tri.p1];
        tri.p2 = imap[tri.p2];
    }
    full->particles.ResetFrom(particles);
    full->bpartsn = (unsigned int)full->particles.Used();
    full->btrisn = (unsigned int)full->triangles.Used();
    full->bedgesn = 0;
}
}

namespace NRadEngine {
void CPhGeo::PrepareEdgesData()
{
    full->bedgesn = 0;
    for (unsigned int i = 0; i < full->edges.Used(); ++i) {
        CPhEdge &edge = full->edges[i];
        if (edge.p0 < full->bpartsn && edge.p1 < full->bpartsn)
            ++full->bedgesn;
        edge.len = (full->particles[edge.p1].p - full->particles[edge.p0].p).Mag();
        edge.bend = INFINITY;
        const CPhTriangle &tri0 = full->triangles[edge.t0];
        switch (edge.e0) {
        case 0: edge.p2 = tri0.p2; break;
        case 1: edge.p2 = tri0.p0; break;
        case 2: edge.p2 = tri0.p1; break;
        }
        if (edge.t1 == 0xffffffff)
            continue;
        const CPhTriangle &tri1 = full->triangles[edge.t1];
        switch (edge.e1) {
        case 0: edge.p3 = tri1.p2; break;
        case 1: edge.p3 = tri1.p0; break;
        case 2: edge.p3 = tri1.p1; break;
        }
        const C3Vector &p0 = full->particles[edge.p0].p;
        const C3Vector &p1 = full->particles[edge.p1].p;
        const C3Vector &p2 = full->particles[edge.p2].p;
        const C3Vector &p3 = full->particles[edge.p3].p;
        const C3Vector d1 = p1 - p0;
        const C3Vector d2 = p2 - p0;
        const C3Vector d3 = p3 - p0;
        edge.olen = (p3 - p2).Mag();
        const C3Vector perp1 = C3Vector::Cross(d1, d2);
        const C3Vector perp2 = C3Vector::Cross(d1, d3);
        const float perp1m = perp1.Mag();
        const float perp2m = perp2.Mag();
        const C3Vector n1 = perp1 * (1.0f / perp1m);
        const C3Vector n2 = perp2 * (1.0f / perp2m);
        const float cosine = CMath::Clamp(C3Vector::Dot(n1, n2), -1.0f, 1.0f);
        edge.bend = CMath::ArcCos(cosine);
    }
}
}

namespace NRadEngine {
void CPhGeo::PrepareEdges()
{
    RAD_ASSERT(FullIsDynamic());
    RAD_ASSERT(full->bpartsn != 0);
    RAD_ASSERT(full->edges.Used() == 0);
    CTable<CPhEdge> edges(CMemParmsT<unsigned __int64>(2048, 2048, CMemoryContext::CurrentPtr()));
    full->topology.flags[0] = 5;
    {
        CTable<CPhEdge> rawedges(CMemParmsT<unsigned __int64>(full->triangles.Used() * 3, 0, CMemoryContext::CurrentPtr()));
        CPhEdge edge;
        for (unsigned int i = 0; i < full->triangles.Used(); ++i) {
            CPhTriangle &tri = full->triangles[i];
            edge.t0 = i;
            edge.p0 = CMath::Min(tri.p0, tri.p1);
            edge.p1 = CMath::Max(tri.p0, tri.p1);
            edge.e0 = 0;
            rawedges.Grow(edge);
            edge.p0 = CMath::Min(tri.p1, tri.p2);
            edge.p1 = CMath::Max(tri.p1, tri.p2);
            edge.e0 = 1;
            rawedges.Grow(edge);
            edge.p0 = CMath::Min(tri.p2, tri.p0);
            edge.p1 = CMath::Max(tri.p2, tri.p0);
            edge.e0 = 2;
            rawedges.Grow(edge);
        }
        rawedges.Sort<SEdgesSort>();
        for (unsigned __int64 i = 0; i < rawedges.Used(); ++i) {
            CPhEdge edge0 = rawedges[i];
            unsigned int sameedge = 1;
            unsigned int foundopposite = 0;
            CPhTriangle &tri0 = full->triangles[edge0.t0];
            switch (edge0.e0) {
            case 0: tri0.e0 = (unsigned int)edges.Used(); break;
            case 1: tri0.e1 = (unsigned int)edges.Used(); break;
            case 2: tri0.e2 = (unsigned int)edges.Used(); break;
            }
            while (sameedge) {
                CPhEdge edge1 = i < rawedges.Last() ? rawedges[i + 1] : CPhEdge();
                sameedge = edge1.p0 == edge0.p0 && edge1.p1 == edge0.p1;
                if (sameedge) {
                    ++edge0.tcount;
                    RAD_ASSERT(edge0.t0 < edge1.t0);
                    CPhTriangle &tri1 = full->triangles[edge1.t0];
                    switch (edge1.e0) {
                    case 0: tri1.e0 = (unsigned int)edges.Used(); break;
                    case 1: tri1.e1 = (unsigned int)edges.Used(); break;
                    case 2: tri1.e2 = (unsigned int)edges.Used(); break;
                    }
                    if (edge1.t0 < full->btrisn) {
                        if (!foundopposite) {
                            edge0.t1 = edge1.t0;
                            edge0.e1 = edge1.e0;
                            foundopposite = 1;
                        } else {
                            edge0.t1 = edge0.e1 = 0xffffffff;
                            full->topology.Clear(4);
                        }
                    }
                    ++i;
                }
            }
            if (!foundopposite && edge0.t0 < full->btrisn) {
                RAD_ASSERT(edge0.t1 == 0xffffffff);
                full->topology.Clear(1);
                full->topology.Clear(2);
            }
            edges.Grow(edge0);
        }
    }
    full->edges.ResetFrom(edges);
    PrepareEdgesData();
    for (unsigned int i = 0; i < full->edges.Used(); ++i) {
        if (!EdgeIsConvex(*this, i))
            return;
    }
    full->topology.Set(2);
}
}

namespace NRadEngine {
void CPhGeo::PrepareFeatureOwnership()
{
    full->partown.Reset((unsigned int)full->particles.Used());
    full->edgeown.Reset((unsigned int)full->edges.Used());
    unsigned __int64 i = full->triangles.Used();
    while (i > 0) {
        --i;
        const CPhTriangle &tri = full->triangles[i];
        full->edgeown[tri.e2] = (unsigned int)i;
        full->edgeown[tri.e1] = (unsigned int)i;
        full->edgeown[tri.e0] = (unsigned int)i;
        full->partown[tri.p2] = (unsigned int)i;
        full->partown[tri.p1] = (unsigned int)i;
        full->partown[tri.p0] = (unsigned int)i;
    }
}
}

namespace NRadEngine {
void CPhGeo::PrepareFeatureAdjacency()
{
    RAD_ASSERT(FullIsDynamic());
    CTable<unsigned int> adjacency(CMemParmsT<unsigned __int64>(0, 0x800, CMemoryContext::CurrentPtr()));
    CTable<SPhRange> adjpar(CMemParmsT<unsigned __int64>(0, full->particles.Used(), CMemoryContext::CurrentPtr()));
    CTable<SPhRange> adjedg(CMemParmsT<unsigned __int64>(0, full->particles.Used(), CMemoryContext::CurrentPtr()));
    CTable<SPhRange> adjtri(CMemParmsT<unsigned __int64>(0, full->particles.Used(), CMemoryContext::CurrentPtr()));
    CTable<SPhRange> adjtet(CMemParmsT<unsigned __int64>(0, full->particles.Used(), CMemoryContext::CurrentPtr()));
    SPhRange r;
    for (unsigned __int64 i = 0, count = full->particles.Used(); i < count; ++i) {
        r.first = (unsigned int)adjacency.Used();
        r.count = 0;
        for (unsigned __int64 j = 0, used = full->edges.Used(); j < used; ++j) {
            const CPhEdge &e = full->edges[j];
            if (i == e.p0 || i == e.p1) {
                adjacency.Grow((unsigned int)(e.p0 ^ e.p1 ^ i));
                ++r.count;
            }
        }
        adjpar.Grow(r);
    }
    for (unsigned __int64 i = 0, count = full->particles.Used(); i < count; ++i) {
        r.first = (unsigned int)adjacency.Used();
        r.count = 0;
        unsigned __int64 opencount = 0;
        for (unsigned __int64 j = 0, used = full->edges.Used(); j < used; ++j) {
            const CPhEdge &e = full->edges[j];
            if (i == e.p0 || i == e.p1) {
                adjacency.Grow((unsigned int)j);
                ++r.count;
                if (e.t1 == 0xffffffff)
                    ++opencount;
            }
            if (opencount > 2)
                full->topology.Clear(4);
        }
        adjedg.Grow(r);
    }
    for (unsigned __int64 i = 0, count = full->particles.Used(); i < count; ++i) {
        r.first = (unsigned int)adjacency.Used();
        r.count = 0;
        for (unsigned __int64 j = 0, used = full->triangles.Used(); j < used; ++j) {
            const CPhTriangle &t = full->triangles[j];
            if (i == t.p0 || i == t.p1 || i == t.p2) {
                adjacency.Grow((unsigned int)j);
                ++r.count;
            }
        }
        adjtri.Grow(r);
    }
    for (unsigned __int64 i = 0, count = full->particles.Used(); i < count; ++i) {
        r.first = (unsigned int)adjacency.Used();
        r.count = 0;
        for (unsigned __int64 j = 0, used = full->tetras.Used(); j < used; ++j) {
            const CPhTetra &t = full->tetras[j];
            if (i == t.p0 || i == t.p1 || i == t.p2 || i == t.p3) {
                adjacency.Grow((unsigned int)j);
                ++r.count;
            }
        }
        adjtet.Grow(r);
    }
    full->adjacency.ResetFrom(adjacency);
    full->adjpar.ResetFrom(adjpar);
    full->adjedg.ResetFrom(adjedg);
    full->adjtri.ResetFrom(adjtri);
    full->adjtet.ResetFrom(adjtet);
}
}

namespace NRadEngine {
void CPhGeo::PrepareIndependentSets()
{
    RAD_ASSERT(FullIsDynamic());
    CTable<unsigned int> edgesperpass(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()));
    CTable<unsigned __int64> ptag(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()));
    CTable<unsigned int> edgepass(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()));
    unsigned __int64 pcount = full->particles.Used();
    ptag.Reset(pcount, 0);
    CMemory::Fill(&ptag[0], 0, ptag.Size());
    unsigned __int64 ecount = full->edges.Used();
    edgepass.Reset(ecount, 0);
    for (unsigned __int64 i = 0; i < ecount; ++i) {
        CPhEdge &e = full->edges[i];
        unsigned __int64 tag = ~(ptag[e.p0] | ptag[e.p1]);
        unsigned __int64 pass = tag == 0 ? 64 : LeastSignificantBit(tag);
        tag = MaskLeastSignificantBit(tag);
        while (pass >= edgesperpass.Used())
            edgesperpass.Grow(0u);
        ++edgesperpass[pass];
        ptag[e.p0] |= tag;
        ptag[e.p1] |= tag;
        edgepass[i] = (unsigned int)pass;
    }
    unsigned int first = 0;
    unsigned __int64 front = 0;
    full->indedgepass.Reset((unsigned int)edgesperpass.Used());
    full->indepidx.Reset((unsigned int)ecount);
    for (unsigned __int64 i = 0; i < edgesperpass.Used(); ++i) {
        SPhRange &range = full->indedgepass[i];
        unsigned int count = edgesperpass[i];
        range.first = first;
        range.count = count;
        first += count;
        for (unsigned __int64 k = 0; k < ecount; ++k) {
            if (edgepass[k] == i)
                full->indepidx[front++] = (unsigned int)k;
        }
    }
}
}

namespace NRadEngine {
void CPhGeo::PrepareCenterOfMass()
{
    const CGeoMath::SVectors parts(&full->particles[0].p.x, sizeof(CPhParticle), full->particles.Used());
    full->com = CGeoMath::CenterOfMassParticle(parts);
}
}

namespace NRadEngine {
void CPhGeo::PrepareDistances()
{
    full->farpart = 0.0f;
    full->poffsetp.Reset((unsigned int)full->particles.Used());
    for (unsigned __int64 i = 0; i < full->particles.Used(); i++)
    {
        C3Vector off = full->particles[i].p - full->com;
        full->poffsetp[i] = off;
        full->farpart = CMath::Max(full->farpart, off.Mag());
    }
}
}

namespace NRadEngine {
void CPhGeo::PrepareNormals()
{
    full->pnormals.Reset(full->bpartsn);
    for (unsigned __int64 i = 0; i < full->bpartsn; ++i)
        full->pnormals[i] = C3Vector(0.0f);
    for (unsigned __int64 i = 0; i < full->btrisn; ++i) {
        const CPhTriangle &tri = full->triangles[i];
        const C3Vector p0 = full->particles[tri.p0].p;
        const C3Vector p1 = full->particles[tri.p1].p;
        const C3Vector p2 = full->particles[tri.p2].p;
        const C3Vector n = C3Vector::Cross(p1 - p0, p2 - p0);
        full->pnormals[tri.p0] += n;
        full->pnormals[tri.p1] += n;
        full->pnormals[tri.p2] += n;
    }
    for (unsigned __int64 i = 0; i < full->bpartsn; ++i) {
        const float mag = full->pnormals[i].Mag();
        if (mag > 1.1920929e-07f)
            full->pnormals[i] /= mag;
    }
}
}

namespace NRadEngine {
void CPhGeo::PrepareProperties()
{
    const CGeoMath::SVectors parts(reinterpret_cast<const float *>(&full->particles[0]), sizeof(CPhParticle), full->particles.Used());
    const CGeoMath::STriangles<unsigned int> tris(reinterpret_cast<const unsigned int *>(&full->triangles[0]), sizeof(CPhTriangle), full->triangles.Used());
    full->dop = CGeoMath::Bounds<3>(parts, 0.001f);
    full->volume = IsClosed() ? CGeoMath::Volume(parts, tris, 0) : 0.0f;
}
}

namespace NRadEngine {
void CPhGeo::PrepareSkinning()
{
    RAD_ASSERT(FullIsDynamic());
    const unsigned __int64 used = full->bpartsn;
    full->qqinv.Reset((unsigned int)used);
    CTable<C3Vector> normals(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    normals.Reset(used, 0);
    for (unsigned __int64 i = 0; i < used; ++i) {
        full->qqinv[i] = C34Matrix(0.0f);
        normals[i] = C3Vector(0.0f);
    }
    for (unsigned __int64 i = 0; i < full->bedgesn; ++i) {
        const CPhEdge &e = full->edges[i];
        const C3Vector p0 = full->particles[e.p0].p;
        const C3Vector p1 = full->particles[e.p1].p;
        const C3Vector p = (p1 - p0).Normalized();
        const C34Matrix qq(p.x * p, p.y * p, p.z * p, C3Vector(0.0f));
        full->qqinv[e.p0] += qq;
        full->qqinv[e.p1] += qq;
    }
    for (unsigned __int64 i = 0; i < full->btrisn; ++i) {
        const CPhTriangle &t = full->triangles[i];
        const C3Vector p0 = full->particles[t.p0].p;
        const C3Vector p1 = full->particles[t.p1].p;
        const C3Vector p2 = full->particles[t.p2].p;
        const C3Vector p = C3Vector::Cross(p0, p1, p2);
        normals[t.p0] += p;
        normals[t.p1] += p;
        normals[t.p2] += p;
    }
    for (unsigned __int64 i = 0; i < used; ++i) {
        const float mag = normals[i].Mag();
        if (CMath::FuzzyCmpNE(mag, 0.0f, 4.76837158e-07f)) {
            const C3Vector p = normals[i] / mag;
            full->qqinv[i] += C34Matrix(p.x * p, p.y * p, p.z * p, C3Vector(0.0f));
        }
        full->qqinv[i].Row3() = full->particles[i].p;
        const float det = full->qqinv[i].Determinant();
        if (CMath::FuzzyCmpNE(det, 0.0f, 4.76837158e-07f))
            full->qqinv[i] = full->qqinv[i].Inverse(det);
        else
            full->qqinv[i] = full->qqinv[i].Transpose();
    }
}
}

#include "engine/libs/physics/cphgeo.h"
namespace NRadEngine {
void CPhGeo::PrepareOthers() {
    PrepareFeatureOwnership();
    PrepareFeatureAdjacency();
    PrepareIndependentSets();
    PrepareCenterOfMass();
    PrepareDistances();
    PrepareNormals();
    PrepareProperties();
    PrepareSkinning();
}
}
void NRadEngine::SPhSphereTreeBuilderNode::AddSpheres(CTable<CSphere> &spheres, CTableXT<SPhSphereTreeBuilderNode> &nodes) const
{
    if (level == 0)
        spheres.Grow(sphere);
    else
        for (unsigned __int64 i = 0; i < children.Used(); ++i)
            nodes[children[i]].AddSpheres(spheres, nodes);
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/serialize.h"
#include "engine/libs/io/serializenumerics.h"
namespace NRadEngine {
int SPhSkinAnchor::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, jointidx, RAD_SYM("jointidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, triangle, RAD_SYM("triangle")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, u, RAD_SYM("u")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, v, RAD_SYM("v")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w, RAD_SYM("w")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, def, RAD_SYM("def")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, off, RAD_SYM("off")));
    return 0;
}
int SPhAttachPoint::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, triangle, RAD_SYM("triangle")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, u, RAD_SYM("u")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, v, RAD_SYM("v")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w, RAD_SYM("w")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, xform, RAD_SYM("xform")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, xforminv, RAD_SYM("xforminv")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, off, RAD_SYM("off")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad0, "pad0", __FILE__, __LINE__));
    return 0;
}
int SPhRange::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, first, RAD_SYM("first")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, count, RAD_SYM("count")));
    return 0;
}
int SPhSphereTreeNode::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, data, RAD_SYM("data")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bounds, RAD_SYM("bounds")));
    return 0;
}
int SPhCtDistanceData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p0, RAD_SYM("p0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p1, RAD_SYM("p1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, k, RAD_SYM("k")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, dist, RAD_SYM("dist")));
    return 0;
}
int SPhSubBody::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p0, RAD_SYM("p0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, pc, RAD_SYM("pc")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, e0, RAD_SYM("e0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, ec, RAD_SYM("ec")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, t0, RAD_SYM("t0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tc, RAD_SYM("tc")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, dop, RAD_SYM("dop")));
    return 0;
}
}

namespace NRadEngine {
int SPhGeoFull::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(particles.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(triangles.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(edges.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(tetras.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bpartsn, RAD_SYM("bpartsn")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, btrisn, RAD_SYM("btrisn")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bedgesn, RAD_SYM("bedgesn")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, dop, RAD_SYM("dop")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, volume, RAD_SYM("volume")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, farpart, RAD_SYM("farpart")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, com, RAD_SYM("com")));
    RAD_RETURN_ON_ERROR(subbodies.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(pnormals.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(poffsetp.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(partown.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(edgeown.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(adjacency.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(adjpar.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(adjedg.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(adjtri.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(adjtet.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(indepidx.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(indedgepass.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(SerializeItem(s, topology, RAD_SYM("topology")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tvolmin, RAD_SYM("tvolmin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tvolmax, RAD_SYM("tvolmax")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tvolave, RAD_SYM("tvolave")));
    RAD_RETURN_ON_ERROR(tnormals.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(qqinv.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(partj.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(anchors.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(attachpoints.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(clindices.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(clweights.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(cloffsets.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(clusters.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(pindices.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(pweights.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(poffsets.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(tetraxs.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(tetraxps.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(trifx.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(longrangect.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(particles.SerializeData(s));
    RAD_RETURN_ON_ERROR(triangles.SerializeData(s));
    RAD_RETURN_ON_ERROR(edges.SerializeData(s));
    RAD_RETURN_ON_ERROR(tetras.SerializeData(s));
    RAD_RETURN_ON_ERROR(subbodies.SerializeData(s));
    RAD_RETURN_ON_ERROR(pnormals.SerializeData(s));
    RAD_RETURN_ON_ERROR(poffsetp.SerializeData(s));
    RAD_RETURN_ON_ERROR(partown.SerializeData(s));
    RAD_RETURN_ON_ERROR(edgeown.SerializeData(s));
    RAD_RETURN_ON_ERROR(adjacency.SerializeData(s));
    RAD_RETURN_ON_ERROR(adjpar.SerializeData(s));
    RAD_RETURN_ON_ERROR(adjedg.SerializeData(s));
    RAD_RETURN_ON_ERROR(adjtri.SerializeData(s));
    RAD_RETURN_ON_ERROR(adjtet.SerializeData(s));
    RAD_RETURN_ON_ERROR(indepidx.SerializeData(s));
    RAD_RETURN_ON_ERROR(indedgepass.SerializeData(s));
    RAD_RETURN_ON_ERROR(tnormals.SerializeData(s));
    RAD_RETURN_ON_ERROR(qqinv.SerializeData(s));
    RAD_RETURN_ON_ERROR(partj.SerializeData(s));
    RAD_RETURN_ON_ERROR(anchors.SerializeData(s));
    RAD_RETURN_ON_ERROR(attachpoints.SerializeData(s));
    RAD_RETURN_ON_ERROR(clindices.SerializeData(s));
    RAD_RETURN_ON_ERROR(clweights.SerializeData(s));
    RAD_RETURN_ON_ERROR(cloffsets.SerializeData(s));
    RAD_RETURN_ON_ERROR(clusters.SerializeData(s));
    RAD_RETURN_ON_ERROR(pindices.SerializeData(s));
    RAD_RETURN_ON_ERROR(pweights.SerializeData(s));
    RAD_RETURN_ON_ERROR(poffsets.SerializeData(s));
    RAD_RETURN_ON_ERROR(tetraxs.SerializeData(s));
    RAD_RETURN_ON_ERROR(tetraxps.SerializeData(s));
    RAD_RETURN_ON_ERROR(trifx.SerializeData(s));
    RAD_RETURN_ON_ERROR(longrangect.SerializeData(s));
    return 0;
}
}

namespace NRadEngine {
#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
int SPhGeoSphere::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(particles.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bpartsn, RAD_SYM("bpartsn")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, dop, RAD_SYM("dop")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, volume, RAD_SYM("volume")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, farpart, RAD_SYM("farpart")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, com, RAD_SYM("com")));
    RAD_RETURN_ON_ERROR(pnormals.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(poffsetp.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(porient.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(sphnodes.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sphradius, RAD_SYM("sphradius")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sphscale, RAD_SYM("sphscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sphpadding, RAD_SYM("sphpadding")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sphdist, RAD_SYM("sphdist")));
    RAD_RETURN_ON_ERROR(sphgrid.SerializeHeader(s));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sphoffset, RAD_SYM("sphoffset")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sphflags, RAD_SYM("sphflags")));
    RAD_RETURN_ON_ERROR(particles.SerializeData(s));
    RAD_RETURN_ON_ERROR(pnormals.SerializeData(s));
    RAD_RETURN_ON_ERROR(poffsetp.SerializeData(s));
    RAD_RETURN_ON_ERROR(porient.SerializeData(s));
    RAD_RETURN_ON_ERROR(sphnodes.SerializeData(s));
    RAD_RETURN_ON_ERROR(sphgrid.SerializeData(s));
    return 0;
}
#endif
}
namespace NRadEngine {
const char *StandIn_cphgeo(int on) { return on ? "Yes" : "No"; }
}
namespace NRadEngine {
template void CTableA<CSphere, 0>::Reserve(unsigned __int64);
}
