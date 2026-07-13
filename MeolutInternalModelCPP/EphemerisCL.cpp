/*******************************************************************************
*	Copyright (c) 2013 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "EphemerisCL.h"

Ephemeris::Ephemeris(): m_ulSatId(0), m_lMeanAnomaly(0), m_lMeanMotionDiff(0), m_lEccentricity(0), 
						m_lSemiMajor(0), m_lLongitudeAscNode(0), m_lInclineAngle(0), m_lArgPerigee(0), 
						m_lRateRightAsc(0), m_lRateIncAngle(0), m_lCUC(0), m_lCUS(0), m_lCRC(0), 
						m_lCRS(0), m_lCIC(0), m_lCIS(0), m_lRefTime(0), m_lWeekNumber(0), m_lExt1(0) 
{
}

Ephemeris::Ephemeris( const Ephemeris& x )
{
	m_ulSatId			= x.m_ulSatId;
	m_lMeanAnomaly		= x.m_lMeanAnomaly;
	m_lMeanMotionDiff	= x.m_lMeanMotionDiff;
	m_lEccentricity		= x.m_lEccentricity;
	m_lSemiMajor		= x.m_lSemiMajor;
	m_lLongitudeAscNode = x.m_lLongitudeAscNode;
	m_lInclineAngle		= x.m_lInclineAngle;
	m_lArgPerigee		= x.m_lArgPerigee;
	m_lRateRightAsc		= x.m_lRateRightAsc;
	m_lRateIncAngle		= x.m_lRateIncAngle;
	m_lCUC				= x.m_lCUC;
	m_lCUS				= x.m_lCUS;
	m_lCRC				= x.m_lCRC;
	m_lCRS				= x.m_lCRS;
	m_lCIC				= x.m_lCIC;
	m_lCIS				= x.m_lCIS;
	m_lRefTime			= x.m_lRefTime;
	m_lWeekNumber		= x.m_lWeekNumber;
	m_lExt1				= x.m_lExt1;
}

Ephemeris::~Ephemeris()
{
}