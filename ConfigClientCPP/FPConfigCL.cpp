/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "FPConfigCL.h"

FPConfig::FPConfig(): m_dSW(0.0), m_iAlarmMinPPSLostCount(0)
{
}

FPConfig::FPConfig( const FPConfig& x )
{
	m_szID = x.m_szID;
	m_szDescription = x.m_szDescription;
	m_szHW = x.m_szHW;
	m_szOS = x.m_szOS;
	m_dSW = x.m_dSW;
	m_szURL = x.m_szURL;
	m_szURLUserName = x.m_szURLUserName;
	m_szURLPassword = x.m_szURLPassword;
	m_szAntennaComp = x.m_szAntennaComp;
	m_lstUsers = x.m_lstUsers;
	m_szUsers = x.m_szUsers;
	//m_szBoardID = x.m_szBoardID;
	//m_iChannelNum = x.m_iChannelNum;
	//m_szExternalClocking = x.m_szExternalClocking;
	m_szDataStreams = x.m_szDataStreams;
	m_szSchedFolder = x.m_szSchedFolder;
	m_szPairsConfig = x.m_szPairsConfig;
//	m_lstPairs = x.m_lstPairs;
	m_szDCWebServices = x.m_szDCWebServices;
	m_szFPWebServices = x.m_szFPWebServices;
	m_szDCPlugins = x.m_szDCPlugins;
	m_szCollectorOutput = x.m_szCollectorOutput;
	m_szDataManager = x.m_szDataManager;
	m_szServicesID = x.m_szServicesID;
}

FPConfig::~FPConfig()
{
}