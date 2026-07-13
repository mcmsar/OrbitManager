/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __SAT_CLIENT_CPPTEST_H__
#define __SAT_CLIENT_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "satclient.h"
#include "SatInfoMapper.h"

#include <string>
using namespace std;

class SatClientCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( SatClientCPPTest );

	CPPUNIT_TEST( test_SatClient ); 
	CPPUNIT_TEST( test_Sat_211_Config ); 
	CPPUNIT_TEST( test_Sat_212_Config ); 
	CPPUNIT_TEST( test_Sat_213_Config ); 
	CPPUNIT_TEST( test_Sat_214_Config ); 
	CPPUNIT_TEST( test_Sat_215_Config ); 
	CPPUNIT_TEST( test_Sat_221_Config ); 
	CPPUNIT_TEST( test_Sat_261_Config ); 
	CPPUNIT_TEST( test_Sat_262_Config ); 
	CPPUNIT_TEST( test_Sat_301_Config ); 
	CPPUNIT_TEST( test_Sat_302_Config ); 
	CPPUNIT_TEST( test_Sat_312_Config ); 
	CPPUNIT_TEST( test_Sat_315_Config ); 
	CPPUNIT_TEST( test_Sat_316_Config ); 
	CPPUNIT_TEST( test_Sat_317_Config ); 
	CPPUNIT_TEST( test_Sat_318_Config ); 
	CPPUNIT_TEST( test_Sat_319_Config ); 
	CPPUNIT_TEST( test_Sat_323_Config );
	CPPUNIT_TEST( test_Sat_324_Config ); 
	CPPUNIT_TEST( test_Sat_325_Config ); 
	CPPUNIT_TEST( test_Sat_329_Config ); 
	CPPUNIT_TEST( test_Sat_401_Config ); 
	CPPUNIT_TEST( test_Sat_402_Config ); 
	CPPUNIT_TEST( test_Sat_501_Config ); 
	CPPUNIT_TEST( test_Sat_537_Config ); 

	CPPUNIT_TEST_SUITE_END();

public:
	SatClientCPPTest();
	virtual ~SatClientCPPTest();

	void test_SatClient();
	void test_Sat_211_Config();
	void test_Sat_212_Config();
	void test_Sat_213_Config();
	void test_Sat_214_Config();
    void test_Sat_215_Config();
	void test_Sat_221_Config();
	void test_Sat_261_Config();
	void test_Sat_262_Config();
	void test_Sat_301_Config();
	void test_Sat_302_Config();
	void test_Sat_312_Config();
	void test_Sat_315_Config();
    void test_Sat_316_Config();
    void test_Sat_317_Config();
    void test_Sat_318_Config();
    void test_Sat_319_Config();
	void test_Sat_323_Config();
	void test_Sat_324_Config();
	void test_Sat_325_Config();
	void test_Sat_329_Config();
	void test_Sat_401_Config();
	void test_Sat_402_Config();
    void test_Sat_501_Config();
	void test_Sat_537_Config();

private: //methods
	void operator =( const SatClientCPPTest &copy );

private: //data
};

#endif // __SAT_CLIENT_CPPTEST_H__