/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __MEO_SYS_CLIENT_SYSTEM_CPPTEST_H__
#define __MEO_SYS_CLIENT_SYSTEM_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "meosysclient.h"
#include "MEOLutConfig.h"
#include "DMInfoMapper.h"
#include "LUTInfoMapper.h"
#include "FPInfoMapper.h"
#include "SPInfoMapper.h"
#include "LPInfoMapper.h"

#include <memory>
#include <list>
#include <string>
using namespace std;

class MEOSysClientSystemCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( MEOSysClientSystemCPPTest );
	CPPUNIT_TEST( test_meolut_config );
	CPPUNIT_TEST( test_clock_config );
	CPPUNIT_TEST_SUITE_END();

public:
	MEOSysClientSystemCPPTest();
	virtual ~MEOSysClientSystemCPPTest();

	void test_meolut_config();
	void test_clock_config();

private: //methods
	void operator =( const MEOSysClientSystemCPPTest &copy );

private: //data
};

#endif // __MEO_SYS_CLIENT_SYSTEM_CPPTEST_H__