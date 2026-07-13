/*******************************************************************************
*   Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*   and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#ifndef __PIPEMQBRIDGE_CLIENT_CPPTEST_H__
#define __PIPEMQBRIDGE_CLIENT_CPPTEST_H__

#include <cppunit/extensions/HelperMacros.h>

#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "pipemqmappingclient.h"
#include "pipemqbridgeconfigmapper.h"

#include <string>
using namespace std;

class PipeMQBridgeClientCPPTest : public CPPUNIT_NS::TestFixture
{
	CPPUNIT_TEST_SUITE( PipeMQBridgeClientCPPTest );
	CPPUNIT_TEST( test_pipemqmappingclient );
	CPPUNIT_TEST( test_pipemqmapping_lp );
	CPPUNIT_TEST( test_pipemqmapping_sp );
	CPPUNIT_TEST( test_pipemqmapping_fp );
	CPPUNIT_TEST_SUITE_END();

public:
	PipeMQBridgeClientCPPTest();
	virtual ~PipeMQBridgeClientCPPTest();

	void test_pipemqmappingclient();
	void test_pipemqmapping_lp();
	void test_pipemqmapping_sp();
	void test_pipemqmapping_fp();

private: //methods
	void operator =( const PipeMQBridgeClientCPPTest &copy );

private: //data
};

#endif // __PIPEMQBRIDGE_CLIENT_CPPTEST_H__