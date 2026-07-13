/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "MEOSysClientLutTest.h"

#include <cppunit/Portability.h>

inline std::string meoSysClientLutCPPSuiteName()
{
	return "MEO LUT Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( MEOSysClientLutCPPTest,
                                       meoSysClientLutCPPSuiteName() );

MEOSysClientLutCPPTest::MEOSysClientLutCPPTest()
{
}

MEOSysClientLutCPPTest::~MEOSysClientLutCPPTest()
{
}

/*******************************************************************
LUT Config
********************************************************************/
void 
MEOSysClientLutCPPTest::test_LUTConfig()
{
	EMS_RESULT hr = EMS_OK;

	/*MEOSystemClient meoSystemClient( "localhost", 65001 );*/
	MEOSystemClient meoSystemClient;

	//getAllLUTs
	list<LUTConfig*> lutListResult = meoSystemClient.getAllLUTs();
	bool bListResNotEmpty = lutListResult.empty();
	CPPUNIT_ASSERT_EQUAL( false, bListResNotEmpty );

	//getLUTById
	LUTConfig* lutResult = meoSystemClient.getLUTById("2241");
	bool bResNotNull = lutResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "2241";
	// lut_info
	string        m_szName = "SPAIN1";
	string        m_szType = "LEOLUT600";
	string        m_szVersion = "1.0";
	string        m_szDescription = "MaspalomasSpain";
	// locaiton
	double        m_dLatitude = 27.7640;
	double        m_dLongitude = -15.6340;
	double        m_dAltitude = 0.120;

	if( lutResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, lutResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szName, lutResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szType, lutResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szVersion, lutResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szDescription, lutResult->GetDescription() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, lutResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, lutResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, lutResult->GetAltitude() );

		delete lutResult;
		lutResult= NULL;
	}
}

/*******************************************************************
LUT 2241
********************************************************************/
void 
MEOSysClientLutCPPTest::test_LUT_2241()
{
	EMS_RESULT hr = EMS_OK;

	/*MEOSystemClient meoSystemClient( "localhost", 65001 );*/
	MEOSystemClient meoSystemClient;

	//getLUTById
	LUTConfig* lutResult = meoSystemClient.getLUTById("2241");
	bool bResNotNull = lutResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "2241";
	// lut_info
	string        m_szName = "SPAIN1";
	string        m_szType = "LEOLUT600";
	string        m_szVersion = "1.0";
	string        m_szDescription = "MaspalomasSpain";
	// locaiton
	double        m_dLatitude = 27.7640;
	double        m_dLongitude = -15.6340;
	double        m_dAltitude = 0.120;

	if( lutResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, lutResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szName, lutResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szType, lutResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szVersion, lutResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szDescription, lutResult->GetDescription() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, lutResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, lutResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, lutResult->GetAltitude() );

		delete lutResult;
		lutResult= NULL;
	}
}

/*******************************************************************
LUT 2242
********************************************************************/
void 
MEOSysClientLutCPPTest::test_LUT_2242()
{
	EMS_RESULT hr = EMS_OK;

	/*MEOSystemClient meoSystemClient( "localhost", 65001 );*/
	MEOSystemClient meoSystemClient;

	//getLUTById
	LUTConfig* lutResult = meoSystemClient.getLUTById("2242");
	bool bResNotNull = lutResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "2242";
	// lut_info
	string        m_szName = "SPAIN2";
	string        m_szType = "GEOLUT600";
	string        m_szVersion = "1.0";
	string        m_szDescription = "MaspalomasSpain";
	// locaiton
	double        m_dLatitude = 27.7640;
	double        m_dLongitude = -15.6340;
	double        m_dAltitude = 0.223;

	if( lutResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, lutResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szName, lutResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szType, lutResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szVersion, lutResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szDescription, lutResult->GetDescription() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, lutResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, lutResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, lutResult->GetAltitude() );

		delete lutResult;
		lutResult= NULL;
	}
}