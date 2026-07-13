/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "BeaconConfig.h"

BeaconConfig::BeaconConfig(): m_dLatitude(0.0), m_dLongitude(0.0), m_dAltitude(0.0),
	m_dModeIndex(0.0), m_dPower(0.0), m_dFrequency(0.0), m_dRepRate(0.0), m_lBitRate(0),
	m_dExpectedTime(0.0), m_bActive_Flag(false), m_bOrbit_Flag(false), m_bTOA_Flag(false), 
	m_bFOA_Flag(false), m_bMCC_Suppress_Flag(false), m_bMCC_Suppress_Bcn_Advisory_Flag(false), m_bQMS_Flag(false)
{
}

BeaconConfig::BeaconConfig( const BeaconConfig& x )
{
	m_szID = x.m_szID;
	m_szType = x.m_szType;
	m_szName = x.m_szName;
	m_szMsg = x.m_szMsg;
	m_dLatitude = x.m_dLatitude;
	m_dLongitude = x.m_dLongitude;
	m_dAltitude = x.m_dAltitude;
	m_dModeIndex = x.m_dModeIndex;
	m_dPower = x.m_dPower;
	m_dFrequency = x.m_dFrequency;
	m_dRepRate = x.m_dRepRate;
	m_lBitRate = x.m_lBitRate;
	m_dExpectedTime = x.m_dExpectedTime;
	m_bActive_Flag = x.m_bActive_Flag;
	m_bOrbit_Flag = x.m_bOrbit_Flag;
	m_bTOA_Flag = x.m_bTOA_Flag;
	m_bFOA_Flag = x.m_bFOA_Flag;
	m_bMCC_Suppress_Flag = x.m_bMCC_Suppress_Flag;
	m_bMCC_Suppress_Bcn_Advisory_Flag = x.m_bMCC_Suppress_Bcn_Advisory_Flag;
	m_bQMS_Flag = x.m_bQMS_Flag;
}

BeaconConfig::~BeaconConfig()
{
}