/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "LutConfigCL.h"

LUTConfig::LUTConfig(): m_dLatitude(0.0), m_dLongitude(0.0), m_dAltitude(0.0)
{
}

LUTConfig::LUTConfig( const LUTConfig& x )
{
	m_szID = x.m_szID;
	m_szType = x.m_szType;
	m_szName = x.m_szName;
	m_szVersion = x.m_szVersion;
	m_szDescription = x.m_szDescription;
	m_dLatitude = x.m_dLatitude;
	m_dLongitude = x.m_dLongitude;
	m_dAltitude = x.m_dAltitude;
}

LUTConfig::~LUTConfig()
{
}