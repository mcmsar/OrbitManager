/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "SatConfig.h"

SatConfig::SatConfig(): m_lSatID(0), m_lNoradID(0), m_lVersion(0),
	m_lSlot(0), m_lChannel(0), m_lLaunch(0), m_bPhaseMod(false), m_bInversion(false),
	m_lBandwidth(0), m_dDLFrequency(0.0), m_dDLFrequencyVar(0.0), m_dGroupDelay(0.0), 
	m_dGroupDelayVar(0.0),	m_lBBFrequency(0), m_lStartFrequency(0), m_lStopFrequency(0),
	m_dCentreFreq406(0.0), m_lPriority(0), m_dPositionThreshold(0.0), m_dVelocityThreshold(0.0)
{
}

SatConfig::SatConfig( const SatConfig& x )
{
	m_lSatID = x.m_lSatID;
	m_lNoradID = x.m_lNoradID;
	m_szConstellation = x.m_szConstellation;
	m_lVersion = x.m_lVersion;
	m_szName = x.m_szName;
	m_lSlot = x.m_lSlot;
	m_lChannel = x.m_lChannel;
	m_lLaunch = x.m_lLaunch;
	m_bPhaseMod = x.m_bPhaseMod;
	m_bInversion = x.m_bInversion;
	m_szPolarization = x.m_szPolarization;
	m_lBandwidth = x.m_lBandwidth;
	m_dDLFrequency = x.m_dDLFrequency;
	m_dDLFrequencyVar = x.m_dDLFrequencyVar;
	m_dGroupDelay = x.m_dGroupDelay;
	m_dGroupDelayVar = x.m_dGroupDelayVar;
	m_lBBFrequency = x.m_lBBFrequency;
	m_lStartFrequency = x.m_lStartFrequency;
	m_lStopFrequency = x.m_lStopFrequency;
	m_dCentreFreq406 = x.m_dCentreFreq406;
	m_lPriority = x.m_lPriority;
	m_dPositionThreshold = x.m_dPositionThreshold;
	m_dVelocityThreshold = x.m_dVelocityThreshold;
}

SatConfig::~SatConfig()
{
}