#pragma once
#include "xdata_global.h"
#include "xobject.h"

class CX3DSurvey;
class CX2DSeismicLine;

class CXOneSection
{
public:
	QUuid	m_refID;
	QPolygon		m_vecInd;
	QPolygonF		m_coords;
	qint64			m_iOffset;
};

class XDATA_EXPORT CXCombinedLine : public CXObject
{
public:
	CXCombinedLine(QString strName = "");
	~CXCombinedLine();

	virtual bool SerializeData(CXArchive& ar) override;

	virtual QString GetTypeString() override;

	virtual QStringList GetDescription() override;

	virtual bool GetDimension(double& dXMin, double& dXMax, double& dYMin, double& dYMax, double& dZMin, double& dZMax) override;

	int GetTraceNumber();

	int GetTurnPointIDX(int);

	QPolygonF GetTurnPoints();

	static bool IsTwoObjectIntersect(CXObject*, CXObject*);

	static CXCombinedLine* CreateOneInstance(QVector<CXObject *>, QPolygonF);

	// The line intersects the survey only if the polyline crosses the rectangle's
	// boundary; a polyline fully contained in the survey is not intersecting.
	static bool IsLineIntersectSurvey(CX2DSeismicLine* pLine, CX3DSurvey* pSurvey, QVector<QPointF>* pVecIntersects = nullptr);

	int GetSampleNumber() { return m_nSample; }

	void GetSampleRange(double& dStartZ, double& dStopZ, double& dStep)
	{
		dStartZ = m_dZStart;
		dStopZ = m_dZStart + (m_nSample - 1) * m_dZStep;
		dStep = m_dZStep;
	}

	float* GetData()
	{
		if (!m_pDataInMem)
			LoadData();

		return m_pDataInMem;
	}

protected:
	virtual void _SetSelfDimension() override;

private:
	static bool isTwoSurveyIntersect(CX3DSurvey*, CX3DSurvey*);

	static QPolygon createOneSegment(CX3DSurvey *, QPointF, QPointF);

	static float* populateOneSection(CXOneSection&, int iIDX1 = -1, int iIDX2 = -1);

	virtual void _WriteData() override;
	virtual void _ReadData() override;
	virtual void _freeMemory();

	int		m_nSample;
	double	m_dZStart;
	double	m_dZStep;

	QVector<CXOneSection>	m_vecSection;

	float*					m_pDataInMem = nullptr;
};