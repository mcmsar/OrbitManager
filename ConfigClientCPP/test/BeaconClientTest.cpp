/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "BeaconClientTest.h"

#include <cppunit/Portability.h>

inline std::string beaconClientCPPSuiteName()
{
	return "BeaconClient Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( BeaconClientCPPTest,
                                       beaconClientCPPSuiteName() );

BeaconClientCPPTest::BeaconClientCPPTest()
{
}

BeaconClientCPPTest::~BeaconClientCPPTest()
{
}

/*******************************************************************
Test Beacon
********************************************************************/
void 
BeaconClientCPPTest::test_beaconclient()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getAll
    list<BeaconConfig*> beaListResult = beaconClient.getAll();
	bool bListResNotEmpty = beaListResult.empty();
	CPPUNIT_ASSERT_EQUAL( false, bListResNotEmpty );

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("9B62197CA703500");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "9B62197CA703500"; 
	// bea_info
	string        m_szType = "Orbitography";
	string        m_szName = "Thule2";
	string        m_szMsg = "";
	// location
	double        m_dLatitude = 77.464749999999995;   //77.46475;
	double        m_dLongitude = -69.217219999999998; //-69.21722;
	double        m_dAltitude = 0.036589999999999998; //0.03659;
	// signal_bea
	double        m_dModeIndex = 1.1000000000000001; //1.1;
	double        m_dPower = 37.000000000000000; //37.0;
	double        m_dFrequency = 406021880.00000000; //406021880.0;
	double        m_dRepRate = 50.000000000000000; //50.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.00000000000000000; //0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon 9B62197CA703500
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_9B62197CA703500()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("9B62197CA703500");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "9B62197CA703500"; 
	// bea_info
	string        m_szType = "Orbitography";
	string        m_szName = "Thule2";
	string        m_szMsg = "";
	// location
	double        m_dLatitude = 77.46475;   //77.46475;
	double        m_dLongitude = -69.21722; //-69.21722;
	double        m_dAltitude = 0.03659; //0.03659;
	// signal_bea
	double        m_dModeIndex = 1.1; //1.1;
	double        m_dPower = 37.0; //37.0;
	double        m_dFrequency = 406021880.0; //406021880.0;
	double        m_dRepRate = 50.0; //50.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0; //0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon 9B62197CA703590
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_9B62197CA703590()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("9B62197CA703590");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "9B62197CA703590"; 
	// bea_info
	string        m_szType = "Orbitography";
	string        m_szName = "Thule";
	string        m_szMsg = "FFFE2F4DB10CBE5381AC870D9B4000000000";
	// location
	double        m_dLatitude = 77.46475;
	double        m_dLongitude = -69.21722; 
	double        m_dAltitude = 0.03659;
	// signal_bea
	double        m_dModeIndex = 1.1; //1.1;
	double        m_dPower = 37.0; //37.0;
	double        m_dFrequency = 406021879.5; //406021880.0;
	double        m_dRepRate = 50.0; //50.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0; //0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon 9C6000000000001
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_9C6000000000001()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("9C6000000000001");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "9C6000000000001"; 
	// bea_info
	string        m_szType = "Orbitography";
	string        m_szName = "Toulouse";
	string        m_szMsg = "FFFE2FCE3000000000000DBD0E4015501153";
	// location
	double        m_dLatitude = 43.56050;
	double        m_dLongitude = 1.48083;
	double        m_dAltitude = 0.21427;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406022000.0;
	double        m_dRepRate = 30.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.220000;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = true;
	bool          m_bFOA_Flag = true;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon 9C634E2AB509240
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_9C634E2AB509240()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("9C634E2AB509240");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "9C634E2AB509240"; 
	// bea_info
	string        m_szType = "Reference";
	string        m_szName = "Toulouse2";
	string        m_szMsg = "FFFE2FCE31A7155A849207E5B34027802411";
	// location
	double        m_dLatitude = 43.56050;
	double        m_dLongitude = 1.48083;
	double        m_dAltitude = 0.21427;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406034000.0;
	double        m_dRepRate = 50.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.220000;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = true;
	bool          m_bFOA_Flag = true;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon 9C7FEC2AACD3590
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_9C7FEC2AACD3590()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("9C7FEC2AACD3590");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "9C7FEC2AACD3590"; 
	// bea_info
	string        m_szType = "Reference";
	string        m_szName = "Kerguelen";
	string        m_szMsg = "FFFE2F4E3FF6155669AC86E7958000000000";
	// location
	double        m_dLatitude = -49.3515;
	double        m_dLongitude = 70.2560;
	double        m_dAltitude = 0.080;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406021968.0;
	double        m_dRepRate = 50.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon 9D1FCFA7AB0D990
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_9D1FCFA7AB0D990()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("9D1FCFA7AB0D990");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "9D1FCFA7AB0D990"; 
	// bea_info
	string        m_szType = "Reference";
	string        m_szName = "Combe Martin";
	string        m_szMsg = "FFFE2F4E8FE7D3D586CC8153614000000000";
	// location
	double        m_dLatitude = 51.16748;
	double        m_dLongitude = -4.04721;
	double        m_dAltitude = 0.267;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406022005.0;
	double        m_dRepRate = 50.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon A0234BF8A7335D0
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_A0234BF8A7335D0()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("A0234BF8A7335D0");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "A0234BF8A7335D0"; 
	// bea_info
	string        m_szType = "Orbitography";
	string        m_szName = "Longyearbyen";
	string        m_szMsg = "FFFE2F5011A5FC5399AE857D5D8000000000";
	// location
	double        m_dLatitude = 78.22898;
	double        m_dLongitude = 15.39550;
	double        m_dAltitude = 0.5024;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406022028.0;
	double        m_dRepRate = 30.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon A22249249249240
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_A22249249249240()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("A22249249249240");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "A22249249249240"; 
	// bea_info
	string        m_szType = "Orbitography";
	string        m_szName = "Moscow";
	string        m_szMsg = "FFFE2FD11124924924920339380000000000";
	// location
	double        m_dLatitude = 55.75;
	double        m_dLongitude = 37.71;
	double        m_dAltitude = 0;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406021633.5;
	double        m_dRepRate = 30.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon A79EEE26E32E190
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_A79EEE26E32E190()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("A79EEE26E32E190");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "A79EEE26E32E190"; 
	// bea_info
	string        m_szType = "Test";
	string        m_szName = "Ottawa";
	string        m_szMsg = "FFFE2F53CF771371970C83600E4000000000";
	// location
	double        m_dLatitude = 45.32903;
	double        m_dLongitude = -75.67445;
	double        m_dAltitude = 0.114;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406021995.0;
	double        m_dRepRate = 50.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon A79EEE26E32E1D0
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_A79EEE26E32E1D0()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("A79EEE26E32E1D0");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "A79EEE26E32E1D0"; 
	// bea_info
	string        m_szType = "Reference";
	string        m_szName = "Edmonton";
	string        m_szMsg = "FFFE2F53CF771371970E85941B4000000000";
	// location
	double        m_dLatitude = 53.67800;
	double        m_dLongitude = -113.31500;
	double        m_dAltitude = 0.654;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406021849.5;
	double        m_dRepRate = 50.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon ADC268F8E0D3730
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_ADC268F8E0D3730()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("ADC268F8E0D3730");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "ADC268F8E0D3730"; 
	// bea_info
	string        m_szType = "Orbitography";
	string        m_szName = "McMurdo Station2, Antarctica";
	string        m_szMsg = "";
	// location
	double        m_dLatitude = -77.84604;
	double        m_dLongitude = 166.71178;
	double        m_dAltitude = 0.170962;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406021919.5;
	double        m_dRepRate = 30.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon ADC268F8E0D3780
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_ADC268F8E0D3780()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("ADC268F8E0D3780");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "ADC268F8E0D3780"; 
	// bea_info
	string        m_szType = "Orbitography";
	string        m_szName = "McMurdo Station, Antarctica";
	string        m_szMsg = "FFFE2F56E1347C7069BC0515B98000000000";
	// location
	double        m_dLatitude = -77.84604;
	double        m_dLongitude = 166.71178;
	double        m_dAltitude = 0.170962;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406021862.61;
	double        m_dRepRate = 30.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon ADDF4C32A573590
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_ADDF4C32A573590()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("ADDF4C32A573590");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "ADDF4C32A573590"; 
	// bea_info
	string        m_szType = "Test";
	string        m_szName = "Greenbelt (NASA 2)";
	string        m_szMsg = "";
	// location
	double        m_dLatitude = 38.999;
	double        m_dLongitude = -76.853;
	double        m_dAltitude = 0.0;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406027010.0;
	double        m_dRepRate = 50.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}

/*******************************************************************
Test Beacon ADDFFFFFFFFFFFC
********************************************************************/
void 
BeaconClientCPPTest::test_beacon_ADDFFFFFFFFFFFC()
{
	EMS_RESULT hr = EMS_OK;

    /*BeaconClient beaconClient( "localhost", 65001 );*/
	BeaconClient beaconClient;

	//getById
	BeaconConfig*  beaResult = beaconClient.getById("ADDFFFFFFFFFFFC");
	bool bResNotNull = beaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "ADDFFFFFFFFFFFC"; 
	// bea_info
	string        m_szType = "Test";
	string        m_szName = "Greenbelt, Washington";
	string        m_szMsg = "FFFE2F56EFFFFFFFFFFFE5CB630000000000";
	// location
	double        m_dLatitude = 38.999;
	double        m_dLongitude = -76.853;
	double        m_dAltitude = 0.0;
	// signal_bea
	double        m_dModeIndex = 1.1;
	double        m_dPower = 37.0;
	double        m_dFrequency = 406037000.0;
	double        m_dRepRate = 50.0;
	long          m_lBitRate = 400;
	double        m_dExpectedTime = 0.0;
	// flags
	bool          m_bActive_Flag = true;
	bool          m_bOrbit_Flag = false;
	bool          m_bTOA_Flag = false;
	bool          m_bFOA_Flag = false;
	bool          m_bMCC_Suppress_Flag = false;
	bool          m_bMCC_Suppress_Bcn_Advisory_Flag = false;
	bool          m_bQMS_Flag = false;

	if( beaResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, beaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szType, beaResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szName, beaResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szMsg, beaResult->GetBeaconMsg() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, beaResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, beaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, beaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dModeIndex, beaResult->GetModeIndex() );
		CPPUNIT_ASSERT_EQUAL( m_dPower, beaResult->GetPower() );
		CPPUNIT_ASSERT_EQUAL( m_dFrequency, beaResult->GetFrequency() );
		CPPUNIT_ASSERT_EQUAL( m_dRepRate, beaResult->GetRepRate() );
		CPPUNIT_ASSERT_EQUAL( m_lBitRate, beaResult->GetBitRate() );
		CPPUNIT_ASSERT_EQUAL( m_dExpectedTime, beaResult->GetExpectedTime() );
		CPPUNIT_ASSERT_EQUAL( m_bActive_Flag, beaResult->GetActiveFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bOrbit_Flag, beaResult->GetOrbitFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bTOA_Flag, beaResult->GetTOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bFOA_Flag, beaResult->GetFOAFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Flag, beaResult->GetMCCSuppressFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bMCC_Suppress_Bcn_Advisory_Flag, beaResult->GetMCCSuppressBcnAdvisoryFlag() );
		CPPUNIT_ASSERT_EQUAL( m_bQMS_Flag, beaResult->GetQMSFlag() );

		delete beaResult;
		beaResult = NULL;
	}
}
