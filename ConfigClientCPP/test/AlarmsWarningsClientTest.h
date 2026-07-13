/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __ALARMS_WARNINGS_CLIENT_CPPTEST_H__
#define __ALARMS_WARNINGS_CLIENT_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "alarmswarningsclient.h"
#include "AlarmsWarningsMapper.h"
#include <memory>

#include <string>
using namespace std;

class AlarmsWarningsClientCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( AlarmsWarningsClientCPPTest );
	CPPUNIT_TEST( test_AlarmsClient );
	CPPUNIT_TEST( test_WarningsClient );
	CPPUNIT_TEST_SUITE_END();

public:
	AlarmsWarningsClientCPPTest();
	virtual ~AlarmsWarningsClientCPPTest();

	void test_AlarmsClient();
	void test_WarningsClient();

private: //methods
	void operator =( const AlarmsWarningsClientCPPTest &copy );

private: //data
};

#endif // __ALARMS_WARNINGS_CLIENT_CPPTEST_H__