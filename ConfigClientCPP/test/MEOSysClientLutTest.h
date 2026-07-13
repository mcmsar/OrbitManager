/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __MEO_SYS_CLIENT_LUT_CPPTEST_H__
#define __MEO_SYS_CLIENT_LUT_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "meosysclient.h"
#include "LUTInfoMapper.h"

#include <string>
using namespace std;

class MEOSysClientLutCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( MEOSysClientLutCPPTest );
	CPPUNIT_TEST( test_LUTConfig );
	CPPUNIT_TEST( test_LUT_2241 );
	CPPUNIT_TEST( test_LUT_2242 );
	CPPUNIT_TEST_SUITE_END();

public:
	MEOSysClientLutCPPTest();
	virtual ~MEOSysClientLutCPPTest();

	void test_LUTConfig();
	void test_LUT_2241();
	void test_LUT_2242();

private: //methods
	void operator =( const MEOSysClientLutCPPTest &copy );

private: //data
};

#endif // __MEO_SYS_CLIENT_LUT_CPPTEST_H__