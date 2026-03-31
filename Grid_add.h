#pragma once

#include <AIS_InteractiveObject.hxx>
#include <PrsMgr_PresentationManager3d.hxx>
#include <Prs3d_Presentation.hxx>
#include <gp_Ax3.hxx>
#include <Quantity_Color.hxx>
#include <Standard_Type.hxx>

class AIS_PlaneGrid : public AIS_InteractiveObject
{
    DEFINE_STANDARD_RTTIEXT(AIS_PlaneGrid, AIS_InteractiveObject)
public:
    AIS_PlaneGrid();

    void SetAxis(const gp_Ax3& ax);
    void SetStep(Standard_Real s);

    void SetExtent(Standard_Real uLen, Standard_Real vLen);
    void SetExtent3D(Standard_Real uLen, Standard_Real vLen, Standard_Real wLen);

    void SetGridColor(const Quantity_Color& c);

    void SetRuler(Standard_Boolean on,
        Standard_Integer labelEvery = 1,
        Standard_Real tickLen = -1.0,
        Standard_Real textHeight = -1.0);

protected:
    void Compute(const Handle(PrsMgr_PresentationManager3d)&,
        const Handle(Prs3d_Presentation)& thePrs,
        const Standard_Integer) override;

    void ComputeSelection(const Handle(SelectMgr_Selection)&,
        const Standard_Integer) override;

private:
    gp_Ax3         m_ax;
    Standard_Real  m_step;
    Standard_Real  m_uLen;
    Standard_Real  m_vLen;
    Standard_Real  m_wLen;
    Quantity_Color m_color;

    Standard_Boolean m_showRuler;
    Standard_Integer m_labelEvery;
    Standard_Real    m_tickLen;
    Standard_Real    m_textHeight;
};
