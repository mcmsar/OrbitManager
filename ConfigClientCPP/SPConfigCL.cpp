/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*********************************************************************************/

#include "SPConfigCL.h"

SPParamsConfig::SPParamsConfig() : m_ulPeakWidth(0), m_dPSThresholdMult(0.0), m_dCorrCoefThreshold(0.0), m_ulMaxGroupCount(0),
		m_ulMaxSubGroupCount(0), m_dMinPowerLevel(0.0), m_dFreqRangeHz(0.0), m_dTimeRangeSeconds(0.0), m_dAgeoutSeconds(0.0),
		m_iMaxOutOfSpecWindowBitErrors(0), m_iMaxWindowBitErrors(0), m_iMaxFSErrors(0), m_iMaxPDF1Errors(0), m_iMaxPDF2Errors(0),
		m_dFreqOffset(0.0), m_dTimeOffset(0.0), m_iSyncBitsCount(0), m_ulShiftIndexThreshold(0), m_ulMaxDetections(0)
{
}

SPParamsConfig::SPParamsConfig( const SPParamsConfig& x )
{
	m_szID = x.m_szID;
	m_ulPeakWidth = x.m_ulPeakWidth;
	m_dPSThresholdMult = x.m_dPSThresholdMult;
	m_dCorrCoefThreshold = x.m_dCorrCoefThreshold;
	m_ulShiftIndexThreshold = x.m_ulShiftIndexThreshold;
	m_ulMaxDetections = x.m_ulMaxDetections;
	m_ulMaxGroupCount = x.m_ulMaxGroupCount;
	m_ulMaxSubGroupCount = x.m_ulMaxSubGroupCount;
	m_dMinPowerLevel = x.m_dMinPowerLevel;
	m_dFreqRangeHz = x.m_dFreqRangeHz;
	m_dTimeRangeSeconds = x.m_dTimeRangeSeconds;
	m_dAgeoutSeconds = x.m_dAgeoutSeconds;
	m_iMaxOutOfSpecWindowBitErrors = x.m_iMaxOutOfSpecWindowBitErrors;
	m_iMaxWindowBitErrors = x.m_iMaxWindowBitErrors;
	m_iMaxFSErrors = x.m_iMaxFSErrors;
	m_iMaxPDF1Errors = x.m_iMaxPDF1Errors;
	m_iMaxPDF2Errors = x.m_iMaxPDF2Errors;
	m_dFreqOffset = x.m_dFreqOffset;
	m_dTimeOffset = x.m_dTimeOffset;
	m_iSyncBitsCount = x.m_iSyncBitsCount;
}

SPParamsConfig::~SPParamsConfig()
{
}

///////////////
SPConfig::SPConfig(): m_dSW(0.0)
{
}

SPConfig::SPConfig( const SPConfig& x )
{
	m_szID = x.m_szID;
	m_szDescription = x.m_szDescription;
	m_szHW = x.m_szHW;
	m_szOS = x.m_szOS;
	m_dSW = x.m_dSW;

	//m_lstSPPlugins = x.m_lstSPPlugins;
	m_szXMLSignalProcessorConfig = x.m_szXMLSignalProcessorConfig;
	m_szXMLSignalConditionerConfig = x.m_szXMLSignalConditionerConfig;
	m_szXMLMIServerConfig = x.m_szXMLMIServerConfig;
	m_szXMLSocketServerConfig = x.m_szXMLSocketServerConfig;
	m_szSPParams = x.m_szSPParams;
	m_szDataManager = x.m_szDataManager;
	m_szServicesID = x.m_szServicesID;
}

SPConfig::~SPConfig()
{
}