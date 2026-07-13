/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __COUNTRYCODE_CLIENT_CPPTEST_H__
#define __COUNTRYCODE_CLIENT_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "CountryCodeClient.h"
#include "CountryCodeMapper.h"

#include <string>
using namespace std;

class CountryCodeClientCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( CountryCodeClientCPPTest );
	CPPUNIT_TEST( test_CountryCodeClient );
	CPPUNIT_TEST_SUITE_END();

public:
	CountryCodeClientCPPTest();
	virtual ~CountryCodeClientCPPTest();

	void test_CountryCodeClient();

private: //methods
	void operator =( const CountryCodeClientCPPTest &copy );

private: //data
};

#endif // __COUNTRYCODE_CLIENT_CPPTEST_H__