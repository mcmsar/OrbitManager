/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "MEOSysClientSystemTest.h"

#include <cppunit/Portability.h>

inline std::string meoSysClientSystemCPPSuiteName()
{
	return "MEO System Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( MEOSysClientSystemCPPTest,
                                       meoSysClientSystemCPPSuiteName() );

MEOSysClientSystemCPPTest::MEOSysClientSystemCPPTest()
{
}

MEOSysClientSystemCPPTest::~MEOSysClientSystemCPPTest()
{
}

/*******************************************************************
* MEOLUTConfig
********************************************************************/
void 
MEOSysClientSystemCPPTest::test_meolut_config()
{
	EMS_RESULT hr = EMS_OK;

	//MEOSystemClient meoSystemClient( "localhost", 65001 );
	MEOSystemClient meoSystemClient;

	//getMEOLUTConfig
	MEOLUTConfig* meolutConfigResult = meoSystemClient.getMEOLUTConfig();
	bool bResNotNull = meolutConfigResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "2274";
	// lut_info
	string        m_szName = "cnes";
	string        m_szType = "meolut600";
	string        m_szVersion = "1.7";
	string        m_szDescription = "toulouse france";
	// locaiton
	double        m_dLatitude = 55.750000000000000; //55.75;
	double        m_dLongitude = 37.710000000000001; //37.71;
	double        m_dAltitude = 0.00000000000000000; //0.000;
	// security
	string        m_szPublic_Key_Filename = "dsdasdsdad";
	string        m_szPrivate_Key_Filename = "asdsadasdasdasdsadsa";

	list<string>  m_lstFPs;
	list<string>  m_samplelstFPs;
	m_samplelstFPs.insert(m_samplelstFPs.end(), "honeyfp1");
	m_samplelstFPs.insert(m_samplelstFPs.end(), "honeyfp2");
	m_samplelstFPs.insert(m_samplelstFPs.end(), "honeyfp3");
	m_samplelstFPs.insert(m_samplelstFPs.end(), "honeyfp4");

	list<string>  m_lstAntennas;
	list<string>  m_samplelstAntennas;
	m_samplelstAntennas.insert(m_samplelstAntennas.end(), "honeyant1");
	m_samplelstAntennas.insert(m_samplelstAntennas.end(), "honeyant2");
	m_samplelstAntennas.insert(m_samplelstAntennas.end(), "honeyant3");
	m_samplelstAntennas.insert(m_samplelstAntennas.end(), "honeyant4");

	list<string>  m_lstClocks;
	list<string>  m_samplelstClocks;
	m_samplelstClocks.insert(m_samplelstClocks.end(), "honeytime1");

	list<string>  m_lstSPs;
	list<string>  m_samplelstSPs;
	m_samplelstSPs.insert(m_samplelstSPs.end(), "honeysp1");
	m_samplelstSPs.insert(m_samplelstSPs.end(), "honeysp2");

	list<string>  m_lstLPs;
    list<string>  m_samplelstLPs;
	m_samplelstLPs.insert(m_samplelstLPs.end(), "honeylp1");
	m_samplelstLPs.insert(m_samplelstLPs.end(), "honeylp2");

	list<string>  m_lstMCCs;
	list<string>  m_samplelstMCCs;
	m_samplelstMCCs.insert(m_samplelstMCCs.end(), "cmcc2");
	m_samplelstMCCs.insert(m_samplelstMCCs.end(), "fmcc2");

	list<string>::iterator Iter;
	list<string>::iterator Iter2;

	if( meolutConfigResult )
	{
        CPPUNIT_ASSERT_EQUAL( m_szID, meolutConfigResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szName, meolutConfigResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szType, meolutConfigResult->GetType() );
		CPPUNIT_ASSERT_EQUAL( m_szVersion, meolutConfigResult->GetVersion() );
		CPPUNIT_ASSERT_EQUAL( m_szDescription, meolutConfigResult->GetDescription() );
		CPPUNIT_ASSERT_EQUAL( m_dLatitude, meolutConfigResult->GetLatitude() );
		CPPUNIT_ASSERT_EQUAL( m_dLongitude, meolutConfigResult->GetLongitude() );
		CPPUNIT_ASSERT_EQUAL( m_dAltitude, meolutConfigResult->GetAltitude() );
		CPPUNIT_ASSERT_EQUAL( m_szPublic_Key_Filename, meolutConfigResult->GetPublicKeyFileName() );
		CPPUNIT_ASSERT_EQUAL( m_szPrivate_Key_Filename, meolutConfigResult->GetPrivateKeyFileName() );
		m_lstFPs = meolutConfigResult->GetFPs();
		for (Iter = m_lstFPs.begin(), Iter2 = m_samplelstFPs.begin(); (Iter != m_lstFPs.end()), (Iter2 != m_samplelstFPs.end()); Iter++, Iter2++ )
		{
			CPPUNIT_ASSERT_EQUAL( *Iter, *Iter2);
		}
		m_lstAntennas = meolutConfigResult->GetAntennas();
		for (Iter = m_lstAntennas.begin(), Iter2 = m_samplelstAntennas.begin(); (Iter != m_lstAntennas.end()), (Iter2 != m_samplelstAntennas.end()); Iter++, Iter2++ )
		{
			CPPUNIT_ASSERT_EQUAL( *Iter, *Iter2);
		}
		m_lstClocks = meolutConfigResult->GetClocks();
		for (Iter = m_lstClocks.begin(), Iter2 = m_samplelstClocks.begin(); (Iter != m_lstClocks.end()), (Iter2 != m_samplelstClocks.end()); Iter++, Iter2++ )
		{
			CPPUNIT_ASSERT_EQUAL( *Iter, *Iter2);
		}
		m_lstSPs = meolutConfigResult->GetSPs();
		for (Iter = m_lstSPs.begin(), Iter2 = m_samplelstSPs.begin(); (Iter != m_lstSPs.end()), (Iter2 != m_samplelstSPs.end()); Iter++, Iter2++ )
		{
			CPPUNIT_ASSERT_EQUAL( *Iter, *Iter2);
		}
		m_lstLPs = meolutConfigResult->GetLPs();
		for (Iter = m_lstLPs.begin(), Iter2 = m_samplelstLPs.begin(); (Iter != m_lstLPs.end()), (Iter2 != m_samplelstLPs.end()); Iter++, Iter2++ )
		{
			CPPUNIT_ASSERT_EQUAL( *Iter, *Iter2);
		}
		m_lstMCCs = meolutConfigResult->GetMCCs();
		for (Iter = m_lstMCCs.begin(), Iter2 = m_samplelstMCCs.begin(); (Iter != m_lstMCCs.end()), (Iter2 != m_samplelstMCCs.end()); Iter++, Iter2++ )
		{
			CPPUNIT_ASSERT_EQUAL( *Iter, *Iter2);
		}

		delete meolutConfigResult;
		meolutConfigResult = NULL;
	}
}

/*******************************************************************
* ClockConfig
********************************************************************/
void 
MEOSysClientSystemCPPTest::test_clock_config()
{
	EMS_RESULT hr = EMS_OK;

	//MEOSystemClient meoSystemClient( "localhost", 65001 );
	MEOSystemClient meoSystemClient;

	//getClocksConfig
	list<EMSClocksConfig*> clockConfigResult = meoSystemClient.getAllClocksConfig();
	bool bListResNotEmpty = clockConfigResult.empty();
	CPPUNIT_ASSERT_EQUAL( false, bListResNotEmpty );

	string       m_szClock_id_1 = "honeytime1";
	double       m_dTimeZoneBias_1 = 0.0;
	double       m_dCheckTime_1 = 1200.0;
	double       m_dCheckEphemeris_1 = 600.0;
	long         m_lLeapSeconds_1 = 16;

	string       m_szClock_id_2 = "honeytime2";
	double       m_dTimeZoneBias_2 = 0.0;
	double       m_dCheckTime_2 = 600.0;
	double       m_dCheckEphemeris_2 = 2400.0;
	long         m_lLeapSeconds_2 = 16;

	string       m_szClock_id_3 = "honeytime3";
	double       m_dTimeZoneBias_3 = 1.0;
    double       m_dCheckTime_3 = 2400.0;
	double       m_dCheckEphemeris_3 = 1200.0;
	long         m_lLeapSeconds_3 = 16;

	CPPUNIT_ASSERT_EQUAL( m_szClock_id_1, clockConfigResult.front()->GetID() );
	CPPUNIT_ASSERT_EQUAL( m_dTimeZoneBias_1, clockConfigResult.front()->GetTimeZoneBias() );
	CPPUNIT_ASSERT_EQUAL( m_dCheckTime_1, clockConfigResult.front()->GetCheckTime() );
	CPPUNIT_ASSERT_EQUAL( m_dCheckEphemeris_1, clockConfigResult.front()->GetCheckEphemeris() );
	CPPUNIT_ASSERT_EQUAL( m_lLeapSeconds_1, (long)clockConfigResult.front()->GetLeapSeconds() );
	clockConfigResult.pop_front();

	CPPUNIT_ASSERT_EQUAL( m_szClock_id_2, clockConfigResult.front()->GetID() );
	CPPUNIT_ASSERT_EQUAL( m_dTimeZoneBias_2, clockConfigResult.front()->GetTimeZoneBias() );
	CPPUNIT_ASSERT_EQUAL( m_dCheckTime_2, clockConfigResult.front()->GetCheckTime() );
	CPPUNIT_ASSERT_EQUAL( m_dCheckEphemeris_2, clockConfigResult.front()->GetCheckEphemeris() );
	CPPUNIT_ASSERT_EQUAL( m_lLeapSeconds_2, (long)clockConfigResult.front()->GetLeapSeconds() );
	clockConfigResult.pop_front();

	CPPUNIT_ASSERT_EQUAL( m_szClock_id_3, clockConfigResult.front()->GetID() );
	CPPUNIT_ASSERT_EQUAL( m_dTimeZoneBias_3, clockConfigResult.front()->GetTimeZoneBias() );
	CPPUNIT_ASSERT_EQUAL( m_dCheckTime_3, clockConfigResult.front()->GetCheckTime() );
	CPPUNIT_ASSERT_EQUAL( m_dCheckEphemeris_3, clockConfigResult.front()->GetCheckEphemeris() );
	CPPUNIT_ASSERT_EQUAL( m_lLeapSeconds_3, (long)clockConfigResult.front()->GetLeapSeconds() );
	clockConfigResult.pop_front();

}