/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "MEOSysClientFPsTest.h"

#include <cppunit/Portability.h>

inline std::string meoSysClientFPCPPSuiteName()
{
	return "MEO FP System Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( MEOSysClientFPCPPTest,
                                       meoSysClientFPCPPSuiteName() );

MEOSysClientFPCPPTest::MEOSysClientFPCPPTest()
{
}

MEOSysClientFPCPPTest::~MEOSysClientFPCPPTest()
{
}

/*******************************************************************
* FP Config
********************************************************************/
void 
MEOSysClientFPCPPTest::test_fp_config()
{
	EMS_RESULT hr = EMS_OK;

	/*MEOSystemClient meoSystemClient( "localhost", 65001 );*/
	MEOSystemClient meoSystemClient;

	//getFPById
	FPConfig* fpConfigResult = meoSystemClient.getFPById("3");
	bool bResNotNull = fpConfigResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "3";
	
	// fp_info
	string        m_szDescription = "front end processor 1";
	string        m_szHW = "hp120";
	string        m_szOS = "win 2003 r2";
	double        m_dSW = 1.7;
	
	// fp_url
	string        m_szHttp = "http://";
	string        m_szURL = m_szHttp.append("1.1.1.53:8076");
	string        m_szUserName = "admin";
	string        m_szPassword = "sarsat";
	
	// Antenna component
	string        m_szAntennaComp = "honeyant1";
	
	// users
	list<UserConfig> m_lstUsers;
	list<UserConfig> m_SamplelstUsers;
    UserConfig sampleUser = UserConfig("fpuser", "sarsat");
	m_SamplelstUsers.insert(m_SamplelstUsers.end(), sampleUser);

	// adboard
	//string        m_szBoardID = "1";
	//int           m_iChannelNum = 1;
	//string        m_szExternalClocking = "no";
	
	// datastreams
	//string        m_szDataStreams;

	// schedule
	string        m_szSchedFolder = "c:\\";
    
	// pairs
	//string        m_szPairsConfig;

    // dc_ebservices
	//string        m_szDCWebServices;

	// fp_ebservices
	//string        m_szFPWebServices;

	// dc_plugins
	//string        m_szDCPlugins;

	// Collector output
	//string        m_szCollectorOutput;

	// data_manager
	string        m_szDataManager = "fp1";

	// services_id
	string        m_szServicesID = "fp1";

	// alarm_min_pps_lost_count
	int           m_iAlarmMinPPSLostCount = 10;

	if( fpConfigResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, fpConfigResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szDescription, fpConfigResult->GetDescription() );
		CPPUNIT_ASSERT_EQUAL( m_szHW, fpConfigResult->GetHW() );
		CPPUNIT_ASSERT_EQUAL( m_szOS, fpConfigResult->GetOS() );
		CPPUNIT_ASSERT_EQUAL( m_dSW, fpConfigResult->GetSW() );
		CPPUNIT_ASSERT_EQUAL( m_szURL, fpConfigResult->GetURL() );
		CPPUNIT_ASSERT_EQUAL( m_szUserName, fpConfigResult->GetURLUserName() );
		CPPUNIT_ASSERT_EQUAL( m_szPassword, fpConfigResult->GetURLPassword() );
		CPPUNIT_ASSERT_EQUAL( m_szAntennaComp, fpConfigResult->GetAntennaComponent() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstUsers.size(), fpConfigResult->GetUsers().size() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstUsers.front().GetName(), fpConfigResult->GetUsers().front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_SamplelstUsers.front().GetPassword(), fpConfigResult->GetUsers().front().GetPassword() );
		//CPPUNIT_ASSERT_EQUAL( m_szBoardID, fpConfigResult->GetBoardID() );
		//CPPUNIT_ASSERT_EQUAL( m_iChannelNum, fpConfigResult->GetNumOfChannels() );
        //CPPUNIT_ASSERT_EQUAL( m_szExternalClocking, fpConfigResult->GetExternalClocking() );
		CPPUNIT_ASSERT_EQUAL( true, fpConfigResult->GetDataStreams().length()!=0);
		CPPUNIT_ASSERT_EQUAL( m_szSchedFolder, fpConfigResult->GetSchedFolder() );
		CPPUNIT_ASSERT_EQUAL( true, fpConfigResult->GetPairsConfig().length()!=0 );
		CPPUNIT_ASSERT_EQUAL( true, fpConfigResult->GetDCWebServices().length()!=0 );
		CPPUNIT_ASSERT_EQUAL( true, fpConfigResult->GetFPWebServices().length()!=0 );
		CPPUNIT_ASSERT_EQUAL( true, fpConfigResult->GetDCPlugins().length()!=0 );
		CPPUNIT_ASSERT_EQUAL( true, fpConfigResult->GetCollectorOutput().length()!=0 );
		CPPUNIT_ASSERT_EQUAL( m_szDataManager, fpConfigResult->GetDataManager() );
		CPPUNIT_ASSERT_EQUAL( m_szServicesID, fpConfigResult->GetServicesID() );
		CPPUNIT_ASSERT_EQUAL( m_iAlarmMinPPSLostCount, fpConfigResult->GetAlarmMinPPSLostCount() );

		delete fpConfigResult;
		fpConfigResult = NULL;
	}
}
