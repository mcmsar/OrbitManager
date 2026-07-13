/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "CountryCodeClientTest.h"

#include <cppunit/Portability.h>

inline std::string ccodeClientCPPSuiteName()
{
	return "CountryCodeClient Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( CountryCodeClientCPPTest,
                                       ccodeClientCPPSuiteName() );

CountryCodeClientCPPTest::CountryCodeClientCPPTest()
{
}

CountryCodeClientCPPTest::~CountryCodeClientCPPTest()
{
}

/*******************************************************************
Test CountryCode
********************************************************************/
void 
CountryCodeClientCPPTest::test_CountryCodeClient()
{
	EMS_RESULT hr = EMS_OK;

    //CountryCodeClient countryCodeClient( "localhost", 65001 );
	CountryCodeClient countryCodeClient;

	//getAll
	list<CountryCodeConfig*> cCodeListResult = countryCodeClient.getAll();
	bool bListResNotEmpty = cCodeListResult.empty();
	CPPUNIT_ASSERT_EQUAL( false, bListResNotEmpty );
		
	//getById
	CountryCodeConfig* cCodeResult = countryCodeClient.getById("201");
	bool bResNotNull = cCodeResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string        m_szID = "201";
	string        m_szName = "ALBANIA";
	string        m_szShortName = "ALB";

	if(cCodeResult)
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, cCodeResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_szName, cCodeResult->GetName() );
		CPPUNIT_ASSERT_EQUAL( m_szShortName, cCodeResult->GetShortName() );

		delete cCodeResult;
		cCodeResult = NULL;
	}
}