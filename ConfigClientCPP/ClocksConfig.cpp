/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "ClocksConfig.h"

EMSClocksConfig::EMSClocksConfig(): m_dTimeZoneBias(0.0), m_dCheckTime(0.0), 
									m_dCheckEphemeris(0.0), m_iLeapSeconds(0)
{
}

EMSClocksConfig::EMSClocksConfig( const EMSClocksConfig& x )
{
	m_szID = x.m_szID;
	m_dTimeZoneBias = x.m_dTimeZoneBias;
	m_dCheckTime = x.m_dCheckTime;
	m_dCheckEphemeris = x.m_dCheckEphemeris;
	m_iLeapSeconds = x.m_iLeapSeconds;
}

EMSClocksConfig::~EMSClocksConfig()
{
}