/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "LPConfigCL.h"

LPParamsConfig::LPParamsConfig()
{
}

LPParamsConfig::LPParamsConfig( const LPParamsConfig& x )
{
	m_szID = x.m_szID;
	m_szPSConfig = x.m_szPSConfig;
	m_szABSConfig = x.m_szABSConfig;
	m_iAlarmCount = x.m_iAlarmCount;
	m_iAlarmThreshold = x.m_iAlarmThreshold;
	m_dFreqFilterGain = x.m_dFreqFilterGain;
	m_dFreqFilterThreshold = x.m_dFreqFilterThreshold;
	m_dTimeFilterGain = x.m_dTimeFilterGain;
	m_dTimeFilterThreshold = x.m_dTimeFilterThreshold;
	m_dCNRFilterThreshold = x.m_dCNRFilterThreshold;
	m_iFrameBitThreshold = x.m_iFrameBitThreshold;
}

LPParamsConfig::~LPParamsConfig()
{
}

///////////////
LPConfig::LPConfig(): m_dSW(0.0), m_dCacheLifeSpan(0.0), m_ulCacheMaxResults(0), m_ulMaxReturnRecords(0),
	                  m_ulMaxPipelineRetry(0), m_ulDeleteTimeout(0), m_ulQueryTimeout(0)
{
}

LPConfig::LPConfig( const LPConfig& x )
{
	m_szID = x.m_szID;
	m_szDescription = x.m_szDescription;
	m_szHW = x.m_szHW;
	m_szOS = x.m_szOS;
	m_dSW = x.m_dSW;
	m_lstUsers = x.m_lstUsers;
	m_szUsers = x.m_szUsers;
	m_lMax_filesize_mb = x.m_lMax_filesize_mb;
	m_lOutput_period_minutes = x.m_lOutput_period_minutes;
	m_szOutput_folder = x.m_szOutput_folder;
	m_lPeriod = x.m_lPeriod;
	m_szGNSS_Type = x.m_szGNSS_Type;
	m_szIp_address = x.m_szIp_address;
	m_szPort_id = x.m_szPort_id;
	m_szPassword = x.m_szPassword;
	m_lAllowed_gps_time_difference = x.m_lAllowed_gps_time_difference;
	m_lSeconds_before_report_gps_failure = x.m_lSeconds_before_report_gps_failure;
	m_lSeconds_unreasonable_gps_time_difference = x.m_lSeconds_unreasonable_gps_time_difference;
	m_bOverride_date_on_sync = x.m_bOverride_date_on_sync;
	m_lstFolders = x.m_lstFolders;
	m_lstFPsorb = x.m_lstFPsorb;
	m_lstWebServices = x.m_lstWebServices;
	m_szUrlRecvWSXML = x.m_szUrlRecvWSXML;
	m_szPassSchedWSXML = x.m_szPassSchedWSXML;
	m_szClockComponent = x.m_szClockComponent;
	m_szLPParams = x.m_szLPParams;
	m_szDataManager = x.m_szDataManager;
	m_szServicesID = x.m_szServicesID;
	m_szLPCControlFileDir = x.m_szLPCControlFileDir;
	m_dCacheLifeSpan = x.m_dCacheLifeSpan;
	m_ulCacheMaxResults = x.m_ulCacheMaxResults;
	m_szDefaultConnection = x.m_szDefaultConnection;
	m_szOutputDirectory = x.m_szOutputDirectory;
	m_ulMaxReturnRecords = x.m_ulMaxReturnRecords;
	m_ulMaxPipelineRetry = x.m_ulMaxPipelineRetry;
	m_ulDeleteTimeout = x.m_ulDeleteTimeout;
	m_ulQueryTimeout = x.m_ulQueryTimeout;
}

LPConfig::~LPConfig()
{
}