#pragma once
#include "x3dbuilder.h"

class CXCombinedLine;
class CXViewInfoCombinedLine;

class CX3DCombinedLineBuilder : public CX3DBuilderAbstract
{
public:
	CX3DCombinedLineBuilder() : CX3DBuilderAbstract() {}
	~CX3DCombinedLineBuilder() {}

	osg::ref_ptr<osg::Group> Build(QUuid objID) override;
	void UpdateNode(EEventType eType) override;

private:
	void _CalcVertexAndTexCoord();
	osg::Geometry* _BuildSectionGeom();
	osg::StateSet* _BuildTextureState();

private:
	CXCombinedLine* m_pCLine = nullptr;
	CXViewInfoCombinedLine* m_pViewInfo = nullptr;

	unsigned int m_nTrace = 0;
	int m_nSampling = 0;

	osg::ref_ptr<osg::Vec3Array> m_pVertices;
	osg::ref_ptr<osg::Vec2Array> m_pTexCoord;
	osg::ref_ptr<osg::Geode> m_pSectionGeode;
	osg::ref_ptr<osg::Geometry> m_pGeom;
};
