/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "AntennaConfig.h"

EMSAntennaConfig::EMSAntennaConfig(): m_iAntID(0), m_iStatusCheckIntvl(0), m_dLatitude(0.0),
	                                  m_dLongitude(0.0), m_dAltitude(0.0), m_dMinEl(0.0),
									  m_dMaxEl(0.0), m_dMinAz(0.0), m_dMaxAz(0.0)
{
}

EMSAntennaConfig::EMSAntennaConfig( const EMSAntennaConfig& x )
{
	m_szID = x.m_szID;
	m_iAntID = x.m_iAntID;
	m_iStatusCheckIntvl = x.m_iStatusCheckIntvl;
	m_szType = x.m_szType;
	m_szDescription = x.m_szDescription;
	m_dLatitude = x.m_dLatitude;
	m_dLongitude = x.m_dLongitude;
	m_dAltitude = x.m_dAltitude;
	m_dMinEl = x.m_dMinEl;
	m_dMaxEl = x.m_dMaxEl;
	m_dMinAz = x.m_dMinAz;
	m_dMaxAz = x.m_dMaxAz;
	m_szAntControllerXML = x.m_szAntControllerXML;
}

EMSAntennaConfig::~EMSAntennaConfig()
{
}