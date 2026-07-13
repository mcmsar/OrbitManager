/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __WIN_SERVICE_CLIENT_CPPTEST_H__
#define __WIN_SERVICE_CLIENT_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "WinServiceConfig.h"
#include "WinServicesMapper.h"

#include <string>
using namespace std;

class WinServiceClientCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( WinServiceClientCPPTest );
	CPPUNIT_TEST( test_WinService_LP );
	CPPUNIT_TEST( test_WinService_SP );
	CPPUNIT_TEST( test_WinService_FP );
	CPPUNIT_TEST_SUITE_END();

public:
	WinServiceClientCPPTest();
	virtual ~WinServiceClientCPPTest();

	void test_WinService_LP();
	void test_WinService_SP();
	void test_WinService_FP();

private: //methods
	void operator =( const WinServiceClientCPPTest &copy );

private: //data
};

#endif // __WIN_SERVICE_CLIENT_CPPTEST_H__