/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "SatClientTest.h"

#include <cppunit/Portability.h>

inline std::string satClientCPPSuiteName()
{
	return "SatClient Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( SatClientCPPTest,
                                       satClientCPPSuiteName() );

SatClientCPPTest::SatClientCPPTest()
{
}

SatClientCPPTest::~SatClientCPPTest()
{
}

/*******************************************************************
Test Satellite
********************************************************************/
void 
SatClientCPPTest::test_SatClient()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getAll
	list<SatConfig*> satListResult = satClient.getAll();
	bool bListResNotEmpty = satListResult.empty();
	CPPUNIT_ASSERT_EQUAL( false, bListResNotEmpty );

	//getById
	SatConfig* satResult = satClient.getById("302");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 302;
	// info_sat
	long          m_lNoradID = 28474;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biir-13 (prn 02)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 2009;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5000000000000; //2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 211
********************************************************************/
void 
SatClientCPPTest::test_Sat_211_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("211");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 211;
	// info_sat
	long          m_lNoradID = 26352;
	string        m_szConstellation = "goes";
	long          m_lVersion = 1;
	string        m_szName = "goes 11";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 2000;
	// signal_sat
	bool          m_bPhaseMod = true;
	bool          m_bInversion = false;
	string        m_szPolarization = "rhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.5;
	double        m_dDLFrequencyVar = 10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 9000;
	long          m_lStopFrequency = 80000;
	double		  m_dCentreFreq406 = 0.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 212
********************************************************************/
void 
SatClientCPPTest::test_Sat_212_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("212");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 212;
	// info_sat
	long          m_lNoradID = 26871;
	string        m_szConstellation = "goes";
	long          m_lVersion = 1;
	string        m_szName = "goes 12";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 2001;
	// signal_sat
	bool          m_bPhaseMod = true;
	bool          m_bInversion = false;
	string        m_szPolarization = "rhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 9000;
	long          m_lStopFrequency = 80000;
	double		  m_dCentreFreq406 = 0.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 213
********************************************************************/
void 
SatClientCPPTest::test_Sat_213_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("213");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 213;
	// info_sat
	long          m_lNoradID = 29155;
	string        m_szConstellation = "goes";
	long          m_lVersion = 1;
	string        m_szName = "goes 13";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 2006;
	// signal_sat
	bool          m_bPhaseMod = true;
	bool          m_bInversion = false;
	string        m_szPolarization = "rhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 9000;
	long          m_lStopFrequency = 80000;
	double		  m_dCentreFreq406 = 0.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 214
********************************************************************/
void 
SatClientCPPTest::test_Sat_214_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("214");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 214;
	// info_sat
	long          m_lNoradID = 35491;
	string        m_szConstellation = "goes";
	long          m_lVersion = 1;
	string        m_szName = "goes 14";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 2009;
	// signal_sat
	bool          m_bPhaseMod = true;
	bool          m_bInversion = false;
	string        m_szPolarization = "rhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 9000;
	long          m_lStopFrequency = 80000;
	double		  m_dCentreFreq406 = 0.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 215
********************************************************************/
void 
SatClientCPPTest::test_Sat_215_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("215");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 215;
	// info_sat
	long          m_lNoradID = 36411;
	string        m_szConstellation = "goes";
	long          m_lVersion = 1;
	string        m_szName = "goes 15";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 2012;
	// signal_sat
	bool          m_bPhaseMod = true;
	bool          m_bInversion = false;
	string        m_szPolarization = "rhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 9000;
	long          m_lStopFrequency = 80000;
	double		  m_dCentreFreq406 = 0.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 221
********************************************************************/
void 
SatClientCPPTest::test_Sat_221_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("221");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 221;
	// info_sat
	long          m_lNoradID = 37344;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "ELEKTRO-L1";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 2010;
	// signal_sat
	bool          m_bPhaseMod = true;
	bool          m_bInversion = false;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 9000;
	long          m_lStopFrequency = 80000;
	double		  m_dCentreFreq406 = 0.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 261
********************************************************************/
void 
SatClientCPPTest::test_Sat_261_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("261");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 261;
	// info_sat
	long          m_lNoradID = 27509;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "METEOSAT-8 (MSG 1)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = false;
	string        m_szPolarization = "linear";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 262
********************************************************************/
void 
SatClientCPPTest::test_Sat_262_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("262");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 262;
	// info_sat
	long          m_lNoradID = 28912;
	string        m_szConstellation = "msg";
	long          m_lVersion = 1;
	string        m_szName = "METEOSAT-9 (MSG 2)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = false;
	string        m_szPolarization = "linear";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 301
********************************************************************/
void 
SatClientCPPTest::test_Sat_301_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("301");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 301;
	// info_sat
	long          m_lNoradID = 37753;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biif-2 (prn 01)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 302
********************************************************************/
void 
SatClientCPPTest::test_Sat_302_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("302");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 302;
	// info_sat
	long          m_lNoradID = 28474;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biir-13 (prn 02)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 2009;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5000000000000; //2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 312
********************************************************************/
void 
SatClientCPPTest::test_Sat_312_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("312");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 312;
	// info_sat
	long          m_lNoradID = 29601;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biim-3 (prn 12)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 315
********************************************************************/
void 
SatClientCPPTest::test_Sat_315_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("315");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 315;
	// info_sat
	long          m_lNoradID = 32260;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biirm-4 (prn 15)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 316
********************************************************************/
void 
SatClientCPPTest::test_Sat_316_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("316");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 316;
	// info_sat
	long          m_lNoradID = 27663;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biir-8 (prn 16)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 317
********************************************************************/
void 
SatClientCPPTest::test_Sat_317_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("317");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 317;
	// info_sat
	long          m_lNoradID = 28874;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biirm-01 (prn 16)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 318
********************************************************************/
void 
SatClientCPPTest::test_Sat_318_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("318");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 318;
	// info_sat
	long          m_lNoradID = 26690;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biir-07 (prn 18)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 319
********************************************************************/
void 
SatClientCPPTest::test_Sat_319_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("319");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 319;
	// info_sat
	long          m_lNoradID = 28190;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biir-11 (prn 19)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 323
********************************************************************/
void 
SatClientCPPTest::test_Sat_323_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("323");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 323;
	// info_sat
	long          m_lNoradID = 28361;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biir-12 (prn 23)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 324
********************************************************************/
void 
SatClientCPPTest::test_Sat_324_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("324");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 324;
	// info_sat
	long          m_lNoradID = 38833;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biif-3 (prn 24)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 2012;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 325
********************************************************************/
void 
SatClientCPPTest::test_Sat_325_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("325");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 325;
	// info_sat
	long          m_lNoradID = 36585;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biif-1 (prn 25)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 329
********************************************************************/
void 
SatClientCPPTest::test_Sat_329_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("329");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 329;
	// info_sat
	long          m_lNoradID = 32384;
	string        m_szConstellation = "gps";
	long          m_lVersion = 1;
	string        m_szName = "gps biirm-5 (prn 29)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = true;
	string        m_szPolarization = "lhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 2226.5;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 401
********************************************************************/
void 
SatClientCPPTest::test_Sat_401_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("401");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 401;
	// info_sat
	long          m_lNoradID = 37846;
	string        m_szConstellation = "galileo";
	long          m_lVersion = 1;
	string        m_szName = "GALILEO-PFM (GSAT0101)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = false;
	string        m_szPolarization = "rhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.1;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 90000;
	long          m_lStopFrequency = 180000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 402
********************************************************************/
void 
SatClientCPPTest::test_Sat_402_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("402");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 402;
	// info_sat
	long          m_lNoradID = 37847;
	string        m_szConstellation = "galileo";
	long          m_lVersion = 1;
	string        m_szName = "GALILEO-FM2 (GSAT0102)";
	long          m_lSlot = 0;
	long          m_lChannel = 0;
	long          m_lLaunch = 0;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = false;
	string        m_szPolarization = "rhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.1;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 90000;
	long          m_lStopFrequency = 180000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 501
********************************************************************/
void 
SatClientCPPTest::test_Sat_501_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("501");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 501;
	// info_sat
	long          m_lNoradID = 37372;
	string        m_szConstellation = "glonass";
	long          m_lVersion = 1;
	string        m_szName = "glonass k-1";
	long          m_lSlot = 26;
	long          m_lChannel = -5;
	long          m_lLaunch = 2011;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = false;
	string        m_szPolarization = "rhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.9;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}

/*******************************************************************
Test Satellite 537
********************************************************************/
void 
SatClientCPPTest::test_Sat_537_Config()
{
	EMS_RESULT hr = EMS_OK;

	/*SatClient satClient( "localhost", 65001 );*/
	SatClient satClient;

	//getById
	SatConfig* satResult = satClient.getById("537");
	bool bResNotNull = satResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	long          m_lSatID = 537;
	// info_sat
	long          m_lNoradID = 37139;
	string        m_szConstellation = "glonass";
	long          m_lVersion = 1;
	string        m_szName = "glonass xyz";
	long          m_lSlot = 12;
	long          m_lChannel = -1;
	long          m_lLaunch = 2010;
	// signal_sat
	bool          m_bPhaseMod = false;
	bool          m_bInversion = false;
	string        m_szPolarization = "rhcp";
	long          m_lBandwidth = 250000;
	double        m_dDLFrequency = 1544.9;
	double        m_dDLFrequencyVar = 10.0; //10.0;
	double        m_dGroupDelay = 0.0; //0.0;
	double        m_dGroupDelayVar = 1.0; //1.0;
	// process
	long          m_lBBFrequency = 125000;
	long          m_lStartFrequency = 60000;
	long          m_lStopFrequency = 150000;
	double		  m_dCentreFreq406 = 80000.0;
	// orbit
	long          m_lPriority = 10;
	double        m_dPositionThreshold = 10000.0;
	double        m_dVelocityThreshold = 10000.0;

	if( satResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_lNoradID, satResult->GetNoradID() );
		CPPUNIT_ASSERT_EQUAL( m_szConstellation, satResult->GetConstellation() );
		CPPUNIT_ASSERT_EQUAL( m_lVersion, satResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szName, satResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_lSlot, satResult->GetSlot() );
		CPPUNIT_ASSERT_EQUAL( m_lChannel, satResult->GetChannel() );
		CPPUNIT_ASSERT_EQUAL( m_lLaunch, satResult->GetLaunch() );
		CPPUNIT_ASSERT_EQUAL( m_bPhaseMod, satResult->GetPhaseMod() );
		CPPUNIT_ASSERT_EQUAL( m_bInversion, satResult->GetInversion() );
		CPPUNIT_ASSERT_EQUAL( m_szPolarization, satResult->GetPolarization() );
		CPPUNIT_ASSERT_EQUAL( m_lBandwidth, satResult->GetBandwidth() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequency, satResult->GetDLFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dDLFrequencyVar, satResult->GetDLFrequencyVar() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelay, satResult->GetGroupDelay() );
		CPPUNIT_ASSERT_EQUAL( m_dGroupDelayVar, satResult->GetGroupDelayVar() );
		CPPUNIT_ASSERT_EQUAL( m_lBBFrequency, satResult->GetBBFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStartFrequency, satResult->GetStartFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_lStopFrequency, satResult->GetStopFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dCentreFreq406, satResult->GetCentreFreq406() );
		CPPUNIT_ASSERT_EQUAL( m_lPriority, satResult->GetPriority() );
		CPPUNIT_ASSERT_EQUAL( m_dPositionThreshold, satResult->GetPositionThreshold() );
		CPPUNIT_ASSERT_EQUAL( m_dVelocityThreshold, satResult->GetVelocityThreshold() );

		delete satResult;
		satResult = NULL;
	}
}