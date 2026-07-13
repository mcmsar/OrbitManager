/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __BEACON_CLIENT_CPPTEST_H__
#define __BEACON_CLIENT_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "beaconclient.h"
#include "BcnInfoMapper.h"

#include <string>
using namespace std;

class BeaconClientCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( BeaconClientCPPTest );
	CPPUNIT_TEST( test_beaconclient );
    CPPUNIT_TEST( test_beacon_9B62197CA703500 );
	CPPUNIT_TEST( test_beacon_9B62197CA703590 );
	CPPUNIT_TEST( test_beacon_9C6000000000001 );
	CPPUNIT_TEST( test_beacon_9C634E2AB509240 );
	CPPUNIT_TEST( test_beacon_9C7FEC2AACD3590 );
	CPPUNIT_TEST( test_beacon_9D1FCFA7AB0D990 );
	CPPUNIT_TEST( test_beacon_A0234BF8A7335D0 );
	CPPUNIT_TEST( test_beacon_A22249249249240 );
	CPPUNIT_TEST( test_beacon_A79EEE26E32E190 );
    CPPUNIT_TEST( test_beacon_A79EEE26E32E1D0 );
	CPPUNIT_TEST( test_beacon_ADC268F8E0D3730 );
	CPPUNIT_TEST( test_beacon_ADC268F8E0D3780 );
	CPPUNIT_TEST( test_beacon_ADDF4C32A573590 );
	CPPUNIT_TEST( test_beacon_ADDFFFFFFFFFFFC );
	CPPUNIT_TEST_SUITE_END();

public:
	BeaconClientCPPTest();
	virtual ~BeaconClientCPPTest();

	void test_beaconclient();
	void test_beacon_9B62197CA703500();
	void test_beacon_9B62197CA703590();
	void test_beacon_9C6000000000001();
	void test_beacon_9C634E2AB509240();
	void test_beacon_9C7FEC2AACD3590();
	void test_beacon_9D1FCFA7AB0D990();
	void test_beacon_A0234BF8A7335D0();
	void test_beacon_A22249249249240();
	void test_beacon_A79EEE26E32E190();
	void test_beacon_A79EEE26E32E1D0();
	void test_beacon_ADC268F8E0D3730();
	void test_beacon_ADC268F8E0D3780();
	void test_beacon_ADDF4C32A573590();
	void test_beacon_ADDFFFFFFFFFFFC();

private: //methods
	void operator =( const BeaconClientCPPTest &copy );

private: //data
};

#endif // __BEACON_CLIENT_CPPTEST_H__