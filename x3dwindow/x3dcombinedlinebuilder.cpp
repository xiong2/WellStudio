#include "x3dcombinedlinebuilder.h"

#include <osg/Geometry>
#include <osg/Texture2D>
#include <osg/CullFace>

#include "x3dbuilderfactory.h"
#include "xglobal.h"
#include "xcombinedline.h"
#include "xviewinfocombinedline.h"
#include "x3dglobalcoordmap.h"
#include "x3dutility.h"
#include "xcolormap.h"
#include "xshaderutility.h"

BEGIN_REGISTER_BUILDER_TO_FACTORY(CX3DCombinedLineBuilder)
{
	EXCombinedLine, e3DWindow
}
END_REGISTER_BUILDER_TO_FACTORY(CX3DCombinedLineBuilder)

osg::ref_ptr<osg::Group> CX3DCombinedLineBuilder::Build(QUuid objID)
{
	m_pCLine = dynamic_cast<CXCombinedLine*>(::GetObjectByID(objID));
	m_pViewInfo = dynamic_cast<CXViewInfoCombinedLine*>(m_pCurWin->GetObjectViewInfo(objID));

	if (!m_pCLine || !m_pViewInfo)
		return nullptr;

	_CalcVertexAndTexCoord();

	m_pSectionGeode = new osg::Geode;
	m_pSectionGeode->setName("Combined Line");
	m_pSectionGeode->addDrawable(_BuildSectionGeom());

	return m_pSectionGeode;
}

void CX3DCombinedLineBuilder::UpdateNode(EEventType eType)
{
	if (EDataChanged == eType)
	{
		_CalcVertexAndTexCoord();
		m_pSectionGeode->removeDrawable(m_pGeom);
		m_pSectionGeode->addDrawable(_BuildSectionGeom());
	}
	else if (EInfoChanged == eType || EColormapChanged == eType)
	{
		m_pGeom->setStateSet(_BuildTextureState());
	}
}

void CX3DCombinedLineBuilder::_CalcVertexAndTexCoord()
{
	double dStartZ, dStopZ, dStep;
	m_pCLine->GetSampleRange(dStartZ, dStopZ, dStep);
	m_nSampling = m_pCLine->GetSampleNumber();

	m_nTrace = m_pCLine->GetTraceNumber();
	//const QList<int>& listInflexion = m_pSeismicLine->GetInflexionIndices();

	//double *pX, *pY;
	//m_pSeismicLine->GetCoordData(pX, pY);

	QPolygonF polyline = m_pCLine->GetTurnPoints();
	m_pVertices = new osg::Vec3Array(polyline.size() * 2);
	m_pTexCoord = new osg::Vec2Array(polyline.size() * 2);

	for (int i = 0; i != polyline.size(); ++i)
	{
		m_pCoordMap->MapWorldToLocal(osg::Vec3d(polyline[i].x(), polyline[i].y(), dStartZ), (*m_pVertices)[i * 2]);
		m_pCoordMap->MapWorldToLocal(osg::Vec3d(polyline[i].x(), polyline[i].y(), dStopZ), (*m_pVertices)[i * 2 + 1]);

		(*m_pTexCoord)[i * 2].set(osg::Vec2((static_cast<float>(m_pCLine->GetTurnPointIDX(i)) / (m_nTrace - 1)), 0));
		(*m_pTexCoord)[i * 2 + 1].set(osg::Vec2((static_cast<float>(m_pCLine->GetTurnPointIDX(i)) / (m_nTrace - 1)), 1));
	}
}

osg::Geometry* CX3DCombinedLineBuilder::_BuildSectionGeom()
{
	m_pGeom = new osg::Geometry;
	m_pGeom->setName("Combined Line Geometry");

	m_pGeom->setUseVertexBufferObjects(true);
	m_pGeom->setVertexArray(m_pVertices.get());
	m_pGeom->setTexCoordArray(0, m_pTexCoord, osg::Array::BIND_PER_VERTEX);
	m_pGeom->addPrimitiveSet(new osg::DrawArrays(osg::PrimitiveSet::QUAD_STRIP, 0, m_pVertices->size()));
	m_pGeom->setStateSet(_BuildTextureState());

	return m_pGeom;
}

osg::StateSet * CX3DCombinedLineBuilder::_BuildTextureState()
{
	//float *pSectionData = m_pCLine->GetData();
	float *pSectionData = nullptr;
	if (!pSectionData)
		return nullptr;

	double dMin, dMax;
	m_pCLine->GetDataRange(dMin, dMax);
	dMin = qMax(dMin, m_pViewInfo->GetDisplayDataMin());
	dMax = qMin(dMax, m_pViewInfo->GetDisplayDataMax());

	NXShaderUtility::DisplayInfo info{ m_pViewInfo->GetColormapName(), dMin, dMax, m_pViewInfo->GetBZeroIsInvalid() };

	return NXShaderUtility::BuildSectionTexture(pSectionData, m_nTrace, m_nSampling, info);
}