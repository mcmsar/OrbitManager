/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __MEO_SYS_CLIENT_FP_CPPTEST_H__
#define __MEO_SYS_CLIENT_FP_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "meosysclient.h"
#include "FPInfoMapper.h"

#include <string>
using namespace std;

class MEOSysClientFPCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( MEOSysClientFPCPPTest );
	CPPUNIT_TEST( test_fp_config );
	CPPUNIT_TEST_SUITE_END();

public:
	MEOSysClientFPCPPTest();
	virtual ~MEOSysClientFPCPPTest();

	void test_fp_config();

private: //methods
	void operator =( const MEOSysClientFPCPPTest &copy );

private: //data
};

#endif // __MEO_SYS_CLIENT_FP_CPPTEST_H__