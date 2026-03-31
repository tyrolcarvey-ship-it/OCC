#include "stdafx.h"
#include "Grid_add.h"

#include <Prs3d_Root.hxx>
#include <Graphic3d_ArrayOfSegments.hxx>
#include <Prs3d_LineAspect.hxx>
#include <Graphic3d_Group.hxx>

#include <Prs3d_Text.hxx>
#include <Prs3d_TextAspect.hxx>
#include <TCollection_ExtendedString.hxx>

#include <Precision.hxx>
#include <gp_Vec.hxx>

#include <algorithm>
#include <cmath>
#include <string>

IMPLEMENT_STANDARD_RTTIEXT(AIS_PlaneGrid, AIS_InteractiveObject)

AIS_PlaneGrid::AIS_PlaneGrid()
    : m_step(10.0)
    , m_uLen(1000.0)
    , m_vLen(1000.0)
    , m_wLen(1000.0)
    , m_color(Quantity_NOC_WHITE)
    , m_showRuler(Standard_True)
    , m_labelEvery(1)
    , m_tickLen(-1.0)
    , m_textHeight(-1.0)
{
}

void AIS_PlaneGrid::SetAxis(const gp_Ax3& ax) { m_ax = ax; SetToUpdate(); }
void AIS_PlaneGrid::SetStep(Standard_Real s) { if (s > 0) { m_step = s; SetToUpdate(); } }

void AIS_PlaneGrid::SetExtent(Standard_Real uLen, Standard_Real vLen)
{
    if (uLen > 0) m_uLen = uLen;
    if (vLen > 0) m_vLen = vLen;
    SetToUpdate();
}

void AIS_PlaneGrid::SetExtent3D(Standard_Real uLen, Standard_Real vLen, Standard_Real wLen)
{
    if (uLen > 0) m_uLen = uLen;
    if (vLen > 0) m_vLen = vLen;
    if (wLen > 0) m_wLen = wLen;
    SetToUpdate();
}

void AIS_PlaneGrid::SetGridColor(const Quantity_Color& c) { m_color = c; SetToUpdate(); }

void AIS_PlaneGrid::SetRuler(Standard_Boolean on,
    Standard_Integer labelEvery,
    Standard_Real tickLen,
    Standard_Real textHeight)
{
    m_showRuler = on;
    m_labelEvery = (labelEvery <= 0) ? 1 : labelEvery;
    m_tickLen = tickLen;
    m_textHeight = textHeight;
    SetToUpdate();
}

void AIS_PlaneGrid::Compute(const Handle(PrsMgr_PresentationManager3d)&,
    const Handle(Prs3d_Presentation)& thePrs,
    const Standard_Integer)
{
    thePrs->Clear();
    if (m_step <= 0) return;

    const gp_Pnt O = m_ax.Location();
    const gp_Dir U = m_ax.XDirection();
    const gp_Dir V = m_ax.YDirection();
    const gp_Dir W = m_ax.Direction();

    const Standard_Real halfU = 0.5 * m_uLen;
    const Standard_Real halfV = 0.5 * m_vLen;
    const Standard_Real halfW = 0.5 * m_wLen;

    auto clamp = [](Standard_Real x, Standard_Real lo, Standard_Real hi)->Standard_Real
    {
        if (x < lo) return lo;
        if (x > hi) return hi;
        return x;
    };

    const Standard_Real gridStep = std::max(m_step, 1e-6);

    auto countPtsGrid = [&](Standard_Real len)->Standard_Integer
    {
        if (len <= 0) return 2;
        Standard_Integer n = (Standard_Integer)std::floor(len / gridStep) + 1;
        if (n < 2) n = 2;
        return n;
    };

    const Standard_Integer nU_g = countPtsGrid(m_uLen);
    const Standard_Integer nV_g = countPtsGrid(m_vLen);
    const Standard_Integer nW_g = countPtsGrid(m_wLen);

    auto coordCenteredGrid = [&](Standard_Integer i, Standard_Integer n, Standard_Real half)->Standard_Real
    {
        Standard_Real val = -half + (Standard_Real)i * gridStep;
        return clamp(val, -half, +half);
    };

    const Standard_Integer totalSegs = 2 * (nU_g + nV_g + nW_g);
    Handle(Graphic3d_ArrayOfSegments) segs = new Graphic3d_ArrayOfSegments(2 * totalSegs);

    Handle(Prs3d_LineAspect) aspGrid = new Prs3d_LineAspect(m_color, Aspect_TOL_DASH, 0.1);
    Handle(Graphic3d_Group) grpGrid = Prs3d_Root::CurrentGroup(thePrs);
    grpGrid->SetPrimitivesAspect(aspGrid->Aspect());

    for (Standard_Integer iv = 0; iv < nV_g; ++iv)
    {
        const Standard_Real y = (iv == nV_g - 1) ? +halfV : coordCenteredGrid(iv, nV_g, halfV);
        gp_Pnt p1 = O.Translated(gp_Vec(U) * (-halfU) + gp_Vec(V) * y + gp_Vec(W) * (-halfW));
        gp_Pnt p2 = O.Translated(gp_Vec(U) * (+halfU) + gp_Vec(V) * y + gp_Vec(W) * (-halfW));
        segs->AddVertex(p1); segs->AddVertex(p2);
    }
    for (Standard_Integer iu = 0; iu < nU_g; ++iu)
    {
        const Standard_Real x = (iu == nU_g - 1) ? +halfU : coordCenteredGrid(iu, nU_g, halfU);
        gp_Pnt p1 = O.Translated(gp_Vec(U) * x + gp_Vec(V) * (-halfV) + gp_Vec(W) * (-halfW));
        gp_Pnt p2 = O.Translated(gp_Vec(U) * x + gp_Vec(V) * (+halfV) + gp_Vec(W) * (-halfW));
        segs->AddVertex(p1); segs->AddVertex(p2);
    }

    for (Standard_Integer iw = 0; iw < nW_g; ++iw)
    {
        const Standard_Real z = (iw == nW_g - 1) ? +halfW : coordCenteredGrid(iw, nW_g, halfW);
        gp_Pnt p1 = O.Translated(gp_Vec(U) * (-halfU) + gp_Vec(V) * (-halfV) + gp_Vec(W) * z);
        gp_Pnt p2 = O.Translated(gp_Vec(U) * (+halfU) + gp_Vec(V) * (-halfV) + gp_Vec(W) * z);
        segs->AddVertex(p1); segs->AddVertex(p2);
    }
    for (Standard_Integer iu = 0; iu < nU_g; ++iu)
    {
        const Standard_Real x = (iu == nU_g - 1) ? +halfU : coordCenteredGrid(iu, nU_g, halfU);
        gp_Pnt p1 = O.Translated(gp_Vec(U) * x + gp_Vec(V) * (-halfV) + gp_Vec(W) * (-halfW));
        gp_Pnt p2 = O.Translated(gp_Vec(U) * x + gp_Vec(V) * (-halfV) + gp_Vec(W) * (+halfW));
        segs->AddVertex(p1); segs->AddVertex(p2);
    }

    for (Standard_Integer iw = 0; iw < nW_g; ++iw)
    {
        const Standard_Real z = (iw == nW_g - 1) ? +halfW : coordCenteredGrid(iw, nW_g, halfW);
        gp_Pnt p1 = O.Translated(gp_Vec(U) * (-halfU) + gp_Vec(V) * (-halfV) + gp_Vec(W) * z);
        gp_Pnt p2 = O.Translated(gp_Vec(U) * (-halfU) + gp_Vec(V) * (+halfV) + gp_Vec(W) * z);
        segs->AddVertex(p1); segs->AddVertex(p2);
    }
    for (Standard_Integer iv = 0; iv < nV_g; ++iv)
    {
        const Standard_Real y = (iv == nV_g - 1) ? +halfV : coordCenteredGrid(iv, nV_g, halfV);
        gp_Pnt p1 = O.Translated(gp_Vec(U) * (-halfU) + gp_Vec(V) * y + gp_Vec(W) * (-halfW));
        gp_Pnt p2 = O.Translated(gp_Vec(U) * (-halfU) + gp_Vec(V) * y + gp_Vec(W) * (+halfW));
        segs->AddVertex(p1); segs->AddVertex(p2);
    }

    grpGrid->AddPrimitiveArray(segs);

    if (!m_showRuler) return;

    Standard_Real tickLen = m_tickLen;
    if (tickLen <= 0)
    {
        Standard_Real minLen = std::min(m_uLen, std::min(m_vLen, m_wLen));
        tickLen = 0.25 * m_step;
        Standard_Real cap = 0.02 * (minLen > 0 ? minLen : (m_step * 10.0));
        if (tickLen > cap) tickLen = cap;
        if (tickLen <= Precision::Confusion()) tickLen = m_step * 0.2;
    }

    Standard_Real h = m_textHeight;
    if (h <= 0)
    {
        h = 0.6 * m_step;
        if (h < 10.0) h = 10.0;
        if (h > 15.0) h = 15.0;
    }

    const Standard_Integer every = (m_labelEvery <= 0) ? 1 : m_labelEvery;
    const Standard_Real gap = std::max(0.35 * tickLen, 0.9 * h);

    Handle(Graphic3d_Group) grpR = thePrs->NewGroup();
    Handle(Prs3d_LineAspect) aspR = new Prs3d_LineAspect(m_color, Aspect_TOL_SOLID, 2.0);
    grpR->SetPrimitivesAspect(aspR->Aspect());

    Handle(Prs3d_TextAspect) txtAsp = new Prs3d_TextAspect();
    txtAsp->SetColor(m_color);
    txtAsp->SetHorizontalJustification(Graphic3d_HTA_LEFT);
    txtAsp->SetVerticalJustification(Graphic3d_VTA_BOTTOM);
    txtAsp->SetHeight(h);

    auto drawLabelAtTickEnd = [&](const gp_Pnt& tickBase,
        const gp_Dir& tickDir,
        const gp_Dir& axisDir,
        Standard_Real value)
    {
        const Standard_Integer ival = (Standard_Integer)std::llround(value);
        std::wstring ws = std::to_wstring(ival);
        TCollection_ExtendedString s(ws.c_str());

        gp_Pnt pos = tickBase.Translated(gp_Vec(tickDir) * (tickLen + gap));
        pos.Translate(gp_Vec(axisDir) * (0.10 * m_step));
        Prs3d_Text::Draw(grpR, txtAsp, s, pos);
    };

    auto addSeg = [&](Handle(Graphic3d_ArrayOfSegments)& arr, const gp_Pnt& a, const gp_Pnt& b)
    {
        arr->AddVertex(a); arr->AddVertex(b);
    };

    auto addTick = [&](Handle(Graphic3d_ArrayOfSegments)& arr, const gp_Pnt& p, const gp_Dir& tickDir)
    {
        addSeg(arr, p, p.Translated(gp_Vec(tickDir) * tickLen));
    };

    auto kMin = [&](Standard_Real half)->Standard_Integer
    {
        return (Standard_Integer)std::ceil((-half) / m_step);
    };
    auto kMax = [&](Standard_Real half)->Standard_Integer
    {
        return (Standard_Integer)std::floor((+half) / m_step);
    };
    const Standard_Integer kMinX = kMin(halfU), kMaxX = kMax(halfU);
    const Standard_Integer kMinY = kMin(halfV), kMaxY = kMax(halfV);
    const Standard_Integer kMinZ = kMin(halfW), kMaxZ = kMax(halfW);

    const Standard_Integer ticksX = (kMaxX >= kMinX) ? (kMaxX - kMinX + 1) : 0;
    const Standard_Integer ticksY = (kMaxY >= kMinY) ? (kMaxY - kMinY + 1) : 0;
    const Standard_Integer ticksZ = (kMaxZ >= kMinZ) ? (kMaxZ - kMinZ + 1) : 0;

    const Standard_Integer segCount = (1 + ticksX) + (1 + ticksY) + (2 + 2 * ticksZ);

    Handle(Graphic3d_ArrayOfSegments) ruler = new Graphic3d_ArrayOfSegments(2 * segCount);

    const gp_Pnt X0 = O.Translated(gp_Vec(U) * (-halfU) + gp_Vec(V) * (+halfV) + gp_Vec(W) * (-halfW));
    const gp_Pnt X1 = O.Translated(gp_Vec(U) * (+halfU) + gp_Vec(V) * (+halfV) + gp_Vec(W) * (-halfW));
    addSeg(ruler, X0, X1);

    const gp_Dir tickXDir = -W;

    Standard_Integer idxX = 0;
    for (Standard_Integer k = kMinX; k <= kMaxX; ++k, ++idxX)
    {
        const Standard_Real x = (Standard_Real)k * m_step;
        const gp_Pnt p = O.Translated(gp_Vec(U) * x + gp_Vec(V) * (+halfV) + gp_Vec(W) * (-halfW));

        addTick(ruler, p, tickXDir);

        if (idxX % every == 0)
            drawLabelAtTickEnd(p, tickXDir, U, x);
    }

    const gp_Pnt Y0 = O.Translated(gp_Vec(U) * (+halfU) + gp_Vec(V) * (-halfV) + gp_Vec(W) * (-halfW));
    const gp_Pnt Y1 = O.Translated(gp_Vec(U) * (+halfU) + gp_Vec(V) * (+halfV) + gp_Vec(W) * (-halfW));
    addSeg(ruler, Y0, Y1);

    const gp_Dir tickYDir = -W;

    Standard_Integer idxY = 0;
    for (Standard_Integer k = kMinY; k <= kMaxY; ++k, ++idxY)
    {
        const Standard_Real y = (Standard_Real)k * m_step;
        const gp_Pnt p = O.Translated(gp_Vec(U) * (+halfU) + gp_Vec(V) * y + gp_Vec(W) * (-halfW));

        addTick(ruler, p, tickYDir);

        if (idxY % every == 0)
            drawLabelAtTickEnd(p, tickYDir, V, y);
    }

    const gp_Pnt Z1_0 = O.Translated(gp_Vec(U) * (+halfU) + gp_Vec(V) * (-halfV) + gp_Vec(W) * (-halfW));
    const gp_Pnt Z1_1 = O.Translated(gp_Vec(U) * (+halfU) + gp_Vec(V) * (-halfV) + gp_Vec(W) * (+halfW));
    addSeg(ruler, Z1_0, Z1_1);

    const gp_Dir tickZ1Dir = -V;

    Standard_Integer idxZ1 = 0;
    for (Standard_Integer k = kMinZ; k <= kMaxZ; ++k, ++idxZ1)
    {
        const Standard_Real z = (Standard_Real)k * m_step;
        const gp_Pnt p = O.Translated(gp_Vec(U) * (+halfU) + gp_Vec(V) * (-halfV) + gp_Vec(W) * z);

        addTick(ruler, p, tickZ1Dir);

        if (idxZ1 % every == 0)
            drawLabelAtTickEnd(p, tickZ1Dir, W, z);
    }

    const gp_Pnt Z2_0 = O.Translated(gp_Vec(U) * (-halfU) + gp_Vec(V) * (+halfV) + gp_Vec(W) * (-halfW));
    const gp_Pnt Z2_1 = O.Translated(gp_Vec(U) * (-halfU) + gp_Vec(V) * (+halfV) + gp_Vec(W) * (+halfW));
    addSeg(ruler, Z2_0, Z2_1);

    const gp_Dir tickZ2Dir = -U;

    Standard_Integer idxZ2 = 0;
    for (Standard_Integer k = kMinZ; k <= kMaxZ; ++k, ++idxZ2)
    {
        const Standard_Real z = (Standard_Real)k * m_step;
        const gp_Pnt p = O.Translated(gp_Vec(U) * (-halfU) + gp_Vec(V) * (+halfV) + gp_Vec(W) * z);

        addTick(ruler, p, tickZ2Dir);

        if (idxZ2 % every == 0)
            drawLabelAtTickEnd(p, tickZ2Dir, W, z);
    }

    grpR->AddPrimitiveArray(ruler);
}

void AIS_PlaneGrid::ComputeSelection(const Handle(SelectMgr_Selection)&,
    const Standard_Integer)
{
}
