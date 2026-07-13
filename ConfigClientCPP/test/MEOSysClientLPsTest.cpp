/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "MEOSysClientLPsTest.h"

#include <cppunit/Portability.h>

inline std::string meoSysClientLPCPPSuiteName()
{
	return "MEO LP System Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( MEOSysClientLPCPPTest,
                                       meoSysClientLPCPPSuiteName() );

MEOSysClientLPCPPTest::MEOSysClientLPCPPTest()
{
}

MEOSysClientLPCPPTest::~MEOSysClientLPCPPTest()
{
}

/*******************************************************************
* LP Config
********************************************************************/
void 
MEOSysClientLPCPPTest::test_lp_config()
{
	EMS_RESULT hr = EMS_OK;

	/*MEOSystemClient meoSystemClient( "localhost", 65001 );*/
	MEOSystemClient meoSystemClient;

	//getLPById
	LPConfig* lpConfigResult = meoSystemClient.getLPById("1");
	bool bResNotNull = lpConfigResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "1";

	// lp_info
	string        m_szDescription = "Location processor 1";
	string        m_szHW = "hp120";
	string        m_szOS = "win 2008 r2";
	double        m_dSW = 1.7;

	// users
	list<UserConfig> m_lstUsers;
	list<UserConfig> m_SamplelstUsers;
    UserConfig sampleUser = UserConfig("urcvuser135", "urcvuser468");
	m_SamplelstUsers.insert(m_SamplelstUsers.end(), sampleUser);

	// log_aggregator_config
	long          m_lMax_filesize_mb = 1;
	long          m_lOutput_period_minutes = 5;
	string        m_szOutput_folder = "d:\\ems technologies\\lut server\\messages\\mcp_ftp_out";

	//gnss
	string		m_szGNSS_Type = "Javad";
	string		m_szIp_address = "1.1.1.103";
	string		m_szPort_id = "8002";
	string		m_szPassword = "sarsat";
	long		m_lAllowed_gps_time_difference = 300;
	long		m_lSeconds_before_report_gps_failure = 3600;
	long		m_lSeconds_unreasonable_gps_time_difference = 31536000;
	bool		m_bOverride_date_on_sync = false;

	// orbit_distributor
	long               m_lPeriod = 3600;
	list<FolderConfig> m_SamplelstFolders;
	FolderConfig folderConfig = FolderConfig("sarsat.txt","sats.index.txt","d:\\ems technologies\\lut server\\data\\orbit_folder");
	m_SamplelstFolders.insert(m_SamplelstFolders.end(), folderConfig);

	list<FPorbConfig>  m_SamplelstFPsorb;
	UserConfig rszFPorbUser = UserConfig("fpuser", "sarsat");
	string        m_szHttp = "http://";
	string        szFPorbURL = m_szHttp.append("1.1.1.53:8076");
	FPorbConfig fPorbConfig = FPorbConfig(szFPorbURL, rszFPorbUser);
	m_SamplelstFPsorb.insert(m_SamplelstFPsorb.end(), fPorbConfig);

	// Webservices
	list<string>	   m_lstWebServices;
	//list<string>       m_SamplelstWebServices;      
	//string             m_szUrlRecvWSXML;
	//string             m_szPassSchedWSXML;

	// clock_component
	string        m_szClockComponent = "Clock1";
	
	// lp_parameter
	string        m_szLPParams = "LP1";
	
	// data_manager
	string        m_szDataManager = "Lp1";

	// services_id
	string        m_szServicesID = "lp1";

	// dal_config
	double          m_dCacheLifeSpan = 300;
	unsigned long   m_ulCacheMaxResults = 32;
	string			m_szDefaultConnection = "Leolut600 Database";
	string			m_szDBDirectory = "d:\\EMS Technologies\\LUT Server\\Data";
	string			m_szOutputDirectory = "500";
	unsigned long   m_ulMaxReturnRecords = 4096;
	unsigned long   m_ulMaxPipelineRetry = 3;
	unsigned long   m_ulDeleteTimeout = 300;
	unsigned long   m_ulQueryTimeout = 40;

	if( lpConfigResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, lpConfigResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szDescription, lpConfigResult->GetDescription() );
		CPPUNIT_ASSERT_EQUAL( m_szHW, lpConfigResult->GetHW() );
		CPPUNIT_ASSERT_EQUAL( m_szOS, lpConfigResult->GetOS() );
		CPPUNIT_ASSERT_EQUAL( m_dSW, lpConfigResult->GetSW() );
		CPPUNIT_ASSERT_EQUAL( m_dSW, lpConfigResult->GetSW() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstUsers.size(), lpConfigResult->GetUsers().size() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstUsers.front().GetName(), lpConfigResult->GetUsers().front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstUsers.front().GetPassword(), lpConfigResult->GetUsers().front().GetPassword() );
		CPPUNIT_ASSERT_EQUAL( m_lMax_filesize_mb, lpConfigResult->GetMaxFileSizeMB() );
		CPPUNIT_ASSERT_EQUAL( m_lOutput_period_minutes, lpConfigResult->GetOutputPeriodMinutes() );
		CPPUNIT_ASSERT_EQUAL( m_szOutput_folder, lpConfigResult->GetOutputFolder() );
		CPPUNIT_ASSERT_EQUAL( m_szGNSS_Type, lpConfigResult->GetGNSSType() );
		CPPUNIT_ASSERT_EQUAL( m_szIp_address, lpConfigResult->GetIpAddress() );
        CPPUNIT_ASSERT_EQUAL( m_szPort_id, lpConfigResult->GetPortId() );
        CPPUNIT_ASSERT_EQUAL( m_szPassword, lpConfigResult->GetPassword() );
		CPPUNIT_ASSERT_EQUAL( m_lAllowed_gps_time_difference, lpConfigResult->GetAllowedGpsTimeDifference() );
		CPPUNIT_ASSERT_EQUAL( m_lSeconds_before_report_gps_failure, lpConfigResult->GetSecondsBeforeReportGpsFailure() );
		CPPUNIT_ASSERT_EQUAL( m_lSeconds_unreasonable_gps_time_difference, lpConfigResult->GetSecondsUnreasonableGpsTimeDifference() );
		CPPUNIT_ASSERT_EQUAL( m_bOverride_date_on_sync, lpConfigResult->GetOverrideDateOnSync() );
		CPPUNIT_ASSERT_EQUAL( m_lPeriod, lpConfigResult->GetPeriod() );
        CPPUNIT_ASSERT_EQUAL( m_SamplelstFolders.size(), lpConfigResult->GetFolders().size() );
	    CPPUNIT_ASSERT_EQUAL( m_SamplelstFolders.front().GetFolderPath(), lpConfigResult->GetFolders().front().GetFolderPath() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstFolders.front().GetFolderData(), lpConfigResult->GetFolders().front().GetFolderData() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstFolders.front().GetFolderIndex(), lpConfigResult->GetFolders().front().GetFolderIndex() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstFPsorb.size(), lpConfigResult->GetFPsorb().size() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstFPsorb.front().GetFPorbURL(), lpConfigResult->GetFPsorb().front().GetFPorbURL() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstFPsorb.front().GetFPorbUser().GetName(), lpConfigResult->GetFPsorb().front().GetFPorbUser().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstFPsorb.front().GetFPorbUser().GetPassword(), lpConfigResult->GetFPsorb().front().GetFPorbUser().GetPassword() );
		CPPUNIT_ASSERT_EQUAL( m_lstWebServices.size(), lpConfigResult->GetWebServiceConfig().size() );
		CPPUNIT_ASSERT_EQUAL( m_szClockComponent, lpConfigResult->GetClockComponent() );
		CPPUNIT_ASSERT_EQUAL( m_szLPParams, lpConfigResult->GetLPParams() );
		CPPUNIT_ASSERT_EQUAL( m_szDataManager, lpConfigResult->GetDataManager() );
		CPPUNIT_ASSERT_EQUAL( m_szServicesID, lpConfigResult->GetServicesID() );
		CPPUNIT_ASSERT_EQUAL( m_dCacheLifeSpan, lpConfigResult->GetCacheLifeSpan() );
		CPPUNIT_ASSERT_EQUAL( m_ulCacheMaxResults, lpConfigResult->GetCacheMaxResults() );
		CPPUNIT_ASSERT_EQUAL( m_szDefaultConnection, lpConfigResult->GetDefaultConnection() );
		CPPUNIT_ASSERT_EQUAL( m_szDBDirectory, lpConfigResult->GetDBDirectory() );
        CPPUNIT_ASSERT_EQUAL( m_szOutputDirectory, lpConfigResult->GetOutputDirectory() );
		CPPUNIT_ASSERT_EQUAL( m_ulMaxReturnRecords, lpConfigResult->GetMaxReturnRecords() );
		CPPUNIT_ASSERT_EQUAL( m_ulMaxPipelineRetry, lpConfigResult->GetMaxPipelineRetry() );
		CPPUNIT_ASSERT_EQUAL( m_ulDeleteTimeout, lpConfigResult->GetDeleteTimeout() );
		CPPUNIT_ASSERT_EQUAL( m_ulQueryTimeout, lpConfigResult->GetQueryTimeout() );

		delete lpConfigResult;
		lpConfigResult = NULL;
	}
}

/*******************************************************************
* LP Params
********************************************************************/
void 
MEOSysClientLPCPPTest::test_lp_params()
{
	EMS_RESULT hr = EMS_OK;

	//MEOSystemClient meoSystemClient( "localhost", 65001 );
	MEOSystemClient meoSystemClient;

	//getLPParamsById
	LPParamsConfig* lpParamConfigResult = meoSystemClient.getLPParamsById("1");
	bool bResNotNull = lpParamConfigResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

  	string         m_szID = "1";
	// ps
	string         m_szPSConfig;  
	// abs
	string         m_szABSConfig;  
	// calibration
	int            m_iAlarmCount = 2;
	int            m_iAlarmThreshold = 10;
	double         m_dFreqFilterGain = 0.5;
	double         m_dFreqFilterThreshold = 10;
	double         m_dTimeFilterGain = 0.1;
	double         m_dTimeFilterThreshold = 0.001;
	double         m_dCNRFilterThreshold = 30.0;
	int            m_iFrameBitThreshold = 0;

	if( lpParamConfigResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, lpParamConfigResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( true, lpParamConfigResult->GetPSConfig().length()!=0 );
		//CPPUNIT_ASSERT_EQUAL( true, lpParamConfigResult->GetABSConfig().length()!=0 );
		CPPUNIT_ASSERT_EQUAL( m_iAlarmCount, lpParamConfigResult->GetAlarmCount() );
		CPPUNIT_ASSERT_EQUAL( m_iAlarmThreshold, lpParamConfigResult->GetAlarmThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dFreqFilterGain, lpParamConfigResult->GetFreqFilterGain() );
        CPPUNIT_ASSERT_EQUAL( m_dFreqFilterThreshold, lpParamConfigResult->GetFreqFilterThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dTimeFilterGain, lpParamConfigResult->GetTimeFilterGain() );
		CPPUNIT_ASSERT_EQUAL( m_dTimeFilterThreshold, lpParamConfigResult->GetTimeFilterThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dCNRFilterThreshold, lpParamConfigResult->GetCNRFilterThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_iFrameBitThreshold, lpParamConfigResult->GetFrameBitThreshold() );

		delete lpParamConfigResult;
		lpParamConfigResult = NULL;
	}
}
