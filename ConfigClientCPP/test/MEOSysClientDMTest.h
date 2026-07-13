/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __MEO_SYS_CLIENT_DM_CPPTEST_H__
#define __MEO_SYS_CLIENT_DM_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "meosysclient.h"
#include "DMInfoMapper.h"

#include <string>
using namespace std;

class MEOSysClientDMCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( MEOSysClientDMCPPTest );
	CPPUNIT_TEST( test_data_manager );
	CPPUNIT_TEST( test_data_manager_LP );
	//CPPUNIT_TEST( test_data_manager_SP );
	//CPPUNIT_TEST( test_data_manager_FP );
	CPPUNIT_TEST_SUITE_END();

public:
	MEOSysClientDMCPPTest();
	virtual ~MEOSysClientDMCPPTest();

	void test_data_manager();
	void test_data_manager_LP();
	//void test_data_manager_SP(); // For Future
	//void test_data_manager_FP(); // For Future

private: //methods
	void operator =( const MEOSysClientDMCPPTest &copy );

private: //data
};

#endif // __MEO_SYS_CLIENT_DM_CPPTEST_H__