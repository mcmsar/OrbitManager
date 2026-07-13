/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __MEO_SYS_CLIENT_SP_CPPTEST_H__
#define __MEO_SYS_CLIENT_SP_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "meosysclient.h"
#include "SPInfoMapper.h"

#include <string>
using namespace std;

class MEOSysClientSPCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( MEOSysClientSPCPPTest );
	CPPUNIT_TEST( test_sp_config );
	CPPUNIT_TEST( test_sp_params );
	CPPUNIT_TEST_SUITE_END();

public:
	MEOSysClientSPCPPTest();
	virtual ~MEOSysClientSPCPPTest();

	void test_sp_config();
	void test_sp_params();

private: //methods
	void operator =( const MEOSysClientSPCPPTest &copy );

private: //data
};

#endif // __MEO_SYS_CLIENT_SP_CPPTEST_H__