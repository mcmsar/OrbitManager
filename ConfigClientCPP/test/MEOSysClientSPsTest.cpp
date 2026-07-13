/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "MEOSysClientSPsTest.h"

#include <cppunit/Portability.h>

inline std::string meoSysClientSPCPPSuiteName()
{
	return "MEO SP System Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( MEOSysClientSPCPPTest,
                                       meoSysClientSPCPPSuiteName() );

MEOSysClientSPCPPTest::MEOSysClientSPCPPTest()
{
}

MEOSysClientSPCPPTest::~MEOSysClientSPCPPTest()
{
}

/*******************************************************************
* SP Config
********************************************************************/
void 
MEOSysClientSPCPPTest::test_sp_config()
{
	EMS_RESULT hr = EMS_OK;

	//MEOSystemClient meoSystemClient( "localhost", 65001 );
	MEOSystemClient meoSystemClient;

	//getSPById
	SPConfig* spConfigResult = meoSystemClient.getSPById("2");
	bool bResNotNull = spConfigResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );
	
	string        m_szID = "2";
    // sp_info
	string        m_szDescription = "signal processor 1";
	string        m_szHW = "hp120";
	string        m_szOS = "win 2003 r2";
	double        m_dSW = 1.7;
	// signal_processor_config
	//string        m_szXMLSignalProcessorConfig;

	// signal_conditioner_config
	//string        m_szXMLSignalConditionerConfig;

	// miserver_config
    //string        m_szXMLMIServerConfig;

	// socket_server_config
	//string        m_szXMLSocketServerConfig;

	// sp_parameter
	string        m_szSPParams = "SP1";
	// data_manager
	string        m_szDataManager = "sp1";
	// services_id
	string        m_szServicesID = "sp1";

	if( spConfigResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, spConfigResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szDescription, spConfigResult->GetDescription() );
		CPPUNIT_ASSERT_EQUAL( m_szHW, spConfigResult->GetHW() );
		CPPUNIT_ASSERT_EQUAL( m_szOS, spConfigResult->GetOS() );
		CPPUNIT_ASSERT_EQUAL( m_dSW, spConfigResult->GetSW() );
		CPPUNIT_ASSERT_EQUAL( true, spConfigResult->GetSignalProcessorConfig().length()!=0 );
		CPPUNIT_ASSERT_EQUAL( true, spConfigResult->GetSignalConditionerConfig().length()!=0 );
		CPPUNIT_ASSERT_EQUAL( true, spConfigResult->GetMIServerConfig().length()!=0 );
		CPPUNIT_ASSERT_EQUAL( true, spConfigResult->GetSocketServerConfig().length()!=0 );
		CPPUNIT_ASSERT_EQUAL( m_szSPParams, spConfigResult->GetSPParams() );
		CPPUNIT_ASSERT_EQUAL( m_szDataManager, spConfigResult->GetDataManager() );
		CPPUNIT_ASSERT_EQUAL( m_szServicesID, spConfigResult->GetServicesID() );

		delete spConfigResult;
		spConfigResult = NULL;
	}
}

/*******************************************************************
* SP Params
********************************************************************/
void 
MEOSysClientSPCPPTest::test_sp_params()
{
	EMS_RESULT hr = EMS_OK;

	//MEOSystemClient meoSystemClient( "localhost", 65001 );
	MEOSystemClient meoSystemClient;

	//getSPParamsById
    SPParamsConfig* spParamConfigResult = meoSystemClient.getSPParamsById("SP1");
	bool bResNotNull = spParamConfigResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string         m_szID = "SP1";
	unsigned long  m_ulPeakWidth = 32;
	double         m_dPSThresholdMult = 10.0;
	double         m_dCorrCoefThreshold = 0.8;
	unsigned long  m_ulShiftIndexThreshold = 64;
	unsigned long  m_ulMaxDetections = 25;
	unsigned long  m_ulMaxGroupCount = 256;
	unsigned long  m_ulMaxSubGroupCount = 15;
	double         m_dMinPowerLevel = 0.0;
	double         m_dFreqRangeHz = 1000.0;
	double         m_dTimeRangeSeconds = 0.1;
	double         m_dAgeoutSeconds = 10.0;
	int            m_iMaxOutOfSpecWindowBitErrors = -1;
	int            m_iMaxWindowBitErrors = 28;
	int            m_iMaxFSErrors = 0;
	int            m_iMaxPDF1Errors = 2;
	int            m_iMaxPDF2Errors = 3;
	double         m_dFreqOffset = 0.00;
	double         m_dTimeOffset = 0.00;
	int            m_iSyncBitsCount = 48;

	if( spParamConfigResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, spParamConfigResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_ulPeakWidth, spParamConfigResult->GetPeakWidth() );
		CPPUNIT_ASSERT_EQUAL( m_dPSThresholdMult, spParamConfigResult->GetPSThresholdMult() );
		CPPUNIT_ASSERT_EQUAL( m_dCorrCoefThreshold, spParamConfigResult->GetCorrCoefThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_ulShiftIndexThreshold, spParamConfigResult->GetShiftIndexThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_ulMaxDetections, spParamConfigResult->GetMaxDetections() );
		CPPUNIT_ASSERT_EQUAL( m_ulMaxGroupCount, spParamConfigResult->GetMaxGroupCount() );
		CPPUNIT_ASSERT_EQUAL( m_ulMaxSubGroupCount, spParamConfigResult->GetMaxSubGroupCount() );
		CPPUNIT_ASSERT_EQUAL( m_dMinPowerLevel, spParamConfigResult->GetMinPowerLevel() );
		CPPUNIT_ASSERT_EQUAL( m_dFreqRangeHz, spParamConfigResult->GetFreqRangeHz() );
		CPPUNIT_ASSERT_EQUAL( m_dTimeRangeSeconds, spParamConfigResult->GetTimeRangeSeconds() );
		CPPUNIT_ASSERT_EQUAL( m_dAgeoutSeconds, spParamConfigResult->GetAgeoutSeconds() );
		CPPUNIT_ASSERT_EQUAL( m_iMaxOutOfSpecWindowBitErrors, spParamConfigResult->GetMaxOutOfSpecWindowBitErrors() );
		CPPUNIT_ASSERT_EQUAL( m_iMaxWindowBitErrors, spParamConfigResult->GetMaxWindowBitErrors() );
		CPPUNIT_ASSERT_EQUAL( m_iMaxFSErrors, spParamConfigResult->GetMaxFSErrors() );
		CPPUNIT_ASSERT_EQUAL( m_iMaxPDF1Errors, spParamConfigResult->GetMaxPDF1Errors() );
		CPPUNIT_ASSERT_EQUAL( m_iMaxPDF2Errors, spParamConfigResult->GetMaxPDF2Errors() );
		CPPUNIT_ASSERT_EQUAL( m_dFreqOffset, spParamConfigResult->GetFreqOffset() );
		CPPUNIT_ASSERT_EQUAL( m_dTimeOffset, spParamConfigResult->GetTimeOffset() );
		CPPUNIT_ASSERT_EQUAL( m_iSyncBitsCount, spParamConfigResult->GetSyncBitsCount() ); //no real data

		delete spParamConfigResult;
		spParamConfigResult = NULL;
	}

}