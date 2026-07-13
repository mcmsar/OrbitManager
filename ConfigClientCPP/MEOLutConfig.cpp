/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "MEOLutConfig.h"

MEOLUTConfig::MEOLUTConfig()
{
	m_bActiveAntsPresent = false;
}

MEOLUTConfig::MEOLUTConfig( const MEOLUTConfig& x )
{
	m_szPublic_Key_Filename = x.m_szPublic_Key_Filename;
	m_szPrivate_Key_Filename = x.m_szPrivate_Key_Filename;

	m_lstFPs = x.m_lstFPs;
	m_lstActiveAnts = x.m_lstActiveAnts;
	m_lstAntennas = x.m_lstAntennas;
	m_lstClocks = x.m_lstClocks;
	m_lstSPs = x.m_lstSPs;
	m_lstLPs = x.m_lstLPs;
	m_lstMCCs = x.m_lstMCCs;
	m_szMQUrl = x.m_szMQUrl;
	m_szTrackingMode = x.m_szTrackingMode;
	m_bActiveAntsPresent = x.m_bActiveAntsPresent;
}

MEOLUTConfig::~MEOLUTConfig()
{
}