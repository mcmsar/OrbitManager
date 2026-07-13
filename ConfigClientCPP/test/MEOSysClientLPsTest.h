/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __MEO_SYS_CLIENT_LP_CPPTEST_H__
#define __MEO_SYS_CLIENT_LP_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "meosysclient.h"
#include "LPInfoMapper.h"

#include <string>
using namespace std;

class MEOSysClientLPCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( MEOSysClientLPCPPTest );
	CPPUNIT_TEST( test_lp_config );
	CPPUNIT_TEST( test_lp_params );
	CPPUNIT_TEST_SUITE_END();

public:
	MEOSysClientLPCPPTest();
	virtual ~MEOSysClientLPCPPTest();

	void test_lp_config();
	void test_lp_params();

private: //methods
	void operator =( const MEOSysClientLPCPPTest &copy );

private: //data
};

#endif // __MEO_SYS_CLIENT_LP_CPPTEST_H__