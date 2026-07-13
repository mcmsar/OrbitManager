/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __ANTENNA_CLIENT_CPPTEST_H__
#define __ANTENNA_CLIENT_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "antennaclient.h"
#include "AntInfoMapper.h"

#include <string>
using namespace std;

class AntennaClientCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( AntennaClientCPPTest );
	CPPUNIT_TEST( test_AntennaClient );
	CPPUNIT_TEST_SUITE_END();

public:
	AntennaClientCPPTest();
	virtual ~AntennaClientCPPTest();

	void test_AntennaClient();

private: //methods
	void operator =( const AntennaClientCPPTest &copy );

private: //data
};

#endif // __ANTENNA_CLIENT_CPPTEST_H__