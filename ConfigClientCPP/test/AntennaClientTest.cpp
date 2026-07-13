/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "AntennaClientTest.h"

#include <cppunit/Portability.h>

inline std::string antennaClientCPPSuiteName()
{
	return "AntennaClient Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( AntennaClientCPPTest,
                                       antennaClientCPPSuiteName() );

AntennaClientCPPTest::AntennaClientCPPTest()
{
}

AntennaClientCPPTest::~AntennaClientCPPTest()
{
}

/*******************************************************************
Test Antenna
********************************************************************/
void 
AntennaClientCPPTest::test_AntennaClient()
{
	EMS_RESULT hr = EMS_OK;

    //EMSAntennaClient antennaClient( "localhost", 65001 );
	EMSAntennaClient antennaClient;

	//getAll
	list<EMSAntennaConfig*> antennaListResult = antennaClient.getAll();
	bool bListResNotEmpty = antennaListResult.empty();
	CPPUNIT_ASSERT_EQUAL( false, bListResNotEmpty );
		
	//getById
	EMSAntennaConfig* antennaResult = antennaClient.getById("honeyant1");
	bool bResNotNull = antennaResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "honeyant1";

	int           m_iAntID = 1;
	int           m_iStatusCheckIntvl = 10;

	//info_ant
	string        m_szType = "mesh600";
	string        m_szDescription = "mesh with 1st version downconverter";

	// location
	double        m_dLatitude = 45.29821;
	double        m_dLongitude = -75.90741;
	double        m_dAltitude = 0.071;

	//el_min
	double        m_dMinEl = 10.0;
	//el_max
	double        m_dMaxEl = 89.0;
	//az_min
	double        m_dMinAz = -180.0;
	//az_max 
	double        m_dMaxAz = 360.0;

	// antenna_controller
	string        m_szAntControllerXML;

	if(antennaResult)
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, antennaResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_iAntID, antennaResult->GetAntID() );
		CPPUNIT_ASSERT_EQUAL( m_iStatusCheckIntvl, antennaResult->GetStatusCheckIntvl() );
		CPPUNIT_ASSERT_EQUAL( m_szType, antennaResult->GetType() );
        CPPUNIT_ASSERT_EQUAL( m_szDescription, antennaResult->GetDescription() );
        CPPUNIT_ASSERT_EQUAL( m_dLatitude, antennaResult->GetLatitude() );
        CPPUNIT_ASSERT_EQUAL( m_dLongitude, antennaResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, antennaResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_dMinEl, antennaResult->GetMinEl() );
		CPPUNIT_ASSERT_EQUAL( m_dMaxEl, antennaResult->GetMaxEl() );
		CPPUNIT_ASSERT_EQUAL( m_dMinAz, antennaResult->GetMinAz() );
		CPPUNIT_ASSERT_EQUAL( m_dMaxAz, antennaResult->GetMaxAz() );
		CPPUNIT_ASSERT_EQUAL( true, antennaResult->GetAntControllerXMLConfig().length()!=0);

		delete antennaResult;
		antennaResult = NULL;
	}
}