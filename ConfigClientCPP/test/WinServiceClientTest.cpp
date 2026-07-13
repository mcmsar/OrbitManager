/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "WinServiceClientTest.h"

#include <cppunit/Portability.h>

inline std::string winServiceClientCPPSuiteName()
{
	return "WinServiceClient Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( WinServiceClientCPPTest,
                                       winServiceClientCPPSuiteName() );

WinServiceClientCPPTest::WinServiceClientCPPTest()
{
}

WinServiceClientCPPTest::~WinServiceClientCPPTest()
{
}

/*******************************************************************
Test Win Services - LP
********************************************************************/
void 
WinServiceClientCPPTest::test_WinService_LP()
{
	EMS_RESULT hr = EMS_OK;

    //MEOSystemClient meoSystemClient( "localhost", 65001 );
	MEOSystemClient meoSystemClient;
		
	//getWinServicesById
	WinServicesConfig* winServiceResult = meoSystemClient.getWinServicesById("lp1");
	bool bResNotNull = winServiceResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string         m_szID = "lp1";
	float          m_fCheckPeriod = 60.0;
	string         m_szVersion = "test";
    list<WinServiceConfig> m_lstWinServices;
	list<WinServiceConfig> m_lstSampleWinServices;

	list<WinServiceConfig>::iterator Iter;
	list<WinServiceConfig>::iterator Iter2;

	// services in LP
	// EMS600Pipeline
	WinServiceConfig service1 = WinServiceConfig();
	service1.SetID("1");
	service1.SetName("EMS600Pipeline");
	service1.SetRestart("yes");
	service1.SetPiriority(0);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service1);

	// EMS600ConfigurationManager
	WinServiceConfig service2 = WinServiceConfig();
	service2.SetID("2");
	service2.SetName("EMS600ConfigurationManager");
	service2.SetRestart("yes");
	service2.SetPiriority(0);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service2);

	// EMS600Authentication
	WinServiceConfig service3 = WinServiceConfig();
	service3.SetID("3");
	service3.SetName("EMS600Authentication");
	service3.SetRestart("yes");
	service3.SetPiriority(1);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service3);

	// EMSLeo600Comms
	WinServiceConfig service4 = WinServiceConfig();
	service4.SetID("4");
	service4.SetName("EMSLeo600Comms");
	service4.SetRestart("yes");
	service4.SetPiriority(5);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service4);

	// EMSDataXfer
	WinServiceConfig service5 = WinServiceConfig();
	service5.SetID("5");
	service5.SetName("EMSDataXfer");
	service5.SetRestart("no");
	service5.SetPiriority(4);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service5);

	// EMS600DAL
	WinServiceConfig service6 = WinServiceConfig();
	service6.SetID("6");
	service6.SetName("EMS600DAL");
	service6.SetRestart("yes");
	service6.SetPiriority(2);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service6);

	// EMS600Gateway
	WinServiceConfig service7 = WinServiceConfig();
	service7.SetID("7");
	service7.SetName("EMS600Gateway");
	service7.SetRestart("yes");
	service7.SetPiriority(2);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service7);

	// EMS600DM
	WinServiceConfig service8 = WinServiceConfig();
	service8.SetID("8");
	service8.SetName("EMS600DM");
	service8.SetRestart("yes");
	service8.SetPiriority(4);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service8);

	// EMS600SOAPServer
	WinServiceConfig service9 = WinServiceConfig();
	service9.SetID("9");
	service9.SetName("EMS600SOAPServer");
	service9.SetRestart("yes");
	service9.SetPiriority(4);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service9);

	// EMS600MTL
	WinServiceConfig service10 = WinServiceConfig();
	service10.SetID("10");
	service10.SetName("EMS600MTL");
	service10.SetRestart("yes");
	service10.SetPiriority(2);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service10);

	// EMSLeo600DBJournal
	WinServiceConfig service11 = WinServiceConfig();
	service11.SetID("11");
	service11.SetName("EMSLeo600DBJournal");
	service11.SetRestart("yes");
	service11.SetPiriority(0);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service11);

	// EMS600StatusMonitor
	WinServiceConfig service12 = WinServiceConfig();
	service12.SetID("12");
	service12.SetName("EMS600StatusMonitor");
	service12.SetRestart("yes");
	service12.SetPiriority(3);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service12);

	// EMS600LUTMON
	WinServiceConfig service13 = WinServiceConfig();
	service13.SetID("13");
	service13.SetName("EMS600LUTMON");
	service13.SetRestart("yes");
	service13.SetPiriority(3);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service13);

	// EMS600LPC
	WinServiceConfig service14 = WinServiceConfig();
	service14.SetID("14");
	service14.SetName("EMS600LPC");
	service14.SetRestart("yes");
	service14.SetPiriority(3);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service14);

	// EMS600CalibrationMonitor
	WinServiceConfig service15 = WinServiceConfig();
	service15.SetID("15");
	service15.SetName("EMS600CalibrationMonitor");
	service15.SetRestart("yes");
	service15.SetPiriority(3);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service15);

	// EMS600Combine406
	WinServiceConfig service16 = WinServiceConfig();
	service16.SetID("16");
	service16.SetName("EMS600Combine406");
	service16.SetRestart("yes");
	service16.SetPiriority(1);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service16);

	// EMSLeo600Locate
	WinServiceConfig service17 = WinServiceConfig();
	service17.SetID("17");
	service17.SetName("EMSLeo600Locate");
	service17.SetRestart("yes");
	service17.SetPiriority(3);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service17);

	// EMS600AlertGenerator
	WinServiceConfig service18 = WinServiceConfig();
	service18.SetID("18");
	service18.SetName("EMS600AlertGenerator");
	service18.SetRestart("no");
	service18.SetPiriority(4);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service18);

	// EMS600DAC
	WinServiceConfig service19 = WinServiceConfig();
	service19.SetID("19");
	service19.SetName("EMS600DAC");
	service19.SetRestart("yes");
	service19.SetPiriority(2);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service19);

	// EMSLS600Calib406
	WinServiceConfig service20 = WinServiceConfig();
	service20.SetID("20");
	service20.SetName("EMSLS600Calib406");
	service20.SetRestart("yes");
	service20.SetPiriority(2);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service20);

	// EMSPassScheduler
	WinServiceConfig service21 = WinServiceConfig();
	service21.SetID("21");
	service21.SetName("EMSPassScheduler");
	service21.SetRestart("yes");
	service21.SetPiriority(2);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service21);

	// EMSOrbitDistributor
	WinServiceConfig service22 = WinServiceConfig();
	service22.SetID("22");
	service22.SetName("EMSOrbitDistributor");
	service22.SetRestart("yes");
	service22.SetPiriority(4);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service22);

	// EMSDataDistributor
	WinServiceConfig service23 = WinServiceConfig();
	service23.SetID("23");
	service23.SetName("EMSDataDistributor");
	service23.SetRestart("no");
	service23.SetPiriority(20);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service23);

	// EMSMEODataFormatter
	WinServiceConfig service24 = WinServiceConfig();
	service24.SetID("24");
	service24.SetName("EMSMEODataFormatter");
	service24.SetRestart("no");
	service24.SetPiriority(20);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service24);

	// EMSDataPublisher
	WinServiceConfig service25 = WinServiceConfig();
	service25.SetID("25");
	service25.SetName("EMSDataPublisher");
	service25.SetRestart("no");
	service25.SetPiriority(20);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service25);

	// EMS600ActiveBeacon
	WinServiceConfig service26 = WinServiceConfig();
	service26.SetID("26");
	service26.SetName("EMS600ActiveBeacon");
	service26.SetRestart("yes");
	service26.SetPiriority(4);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service26);

	// EMS600HealthMonitor
	WinServiceConfig service27 = WinServiceConfig();
	service27.SetID("27");
	service27.SetName("EMS600HealthMonitor");
	service27.SetRestart("yes");
	service27.SetPiriority(21);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service27);

	// EMSURcvWSHost
	WinServiceConfig service28 = WinServiceConfig();
	service28.SetID("28");
	service28.SetName("EMSURcvWSHost");
	service28.SetRestart("no");
	service28.SetPiriority(21);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service28);

    // EMSURLRetriever
	WinServiceConfig service29 = WinServiceConfig();
	service29.SetID("29");
	service29.SetName("EMSURLRetriever");
	service29.SetRestart("no");
	service29.SetPiriority(21);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service29);

	// EMS600OrbitManager
	WinServiceConfig service30 = WinServiceConfig();
	service30.SetID("30");
	service30.SetName("EMS600OrbitManager");
	service30.SetRestart("yes");
	service30.SetPiriority(6);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service30);

	// EMSLogExporter
	WinServiceConfig service31 = WinServiceConfig();
	service31.SetID("31");
	service31.SetName("EMSLogExporter");
	service31.SetRestart("yes");
	service31.SetPiriority(6);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service31);

    // EMSPipeMQBridge
	WinServiceConfig service32 = WinServiceConfig();
	service32.SetID("32");
	service32.SetName("EMSPipeMQBridge");
	service32.SetRestart("yes");
	service32.SetPiriority(5);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service32);

	if(winServiceResult)
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, winServiceResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_fCheckPeriod, winServiceResult->GetCheckPeriod() );
		CPPUNIT_ASSERT_EQUAL( m_szVersion, winServiceResult->GetVersion() );
		m_lstWinServices = winServiceResult->GetWinServices();
		for (Iter = m_lstWinServices.begin(), Iter2 = m_lstSampleWinServices.begin(); (Iter != m_lstWinServices.end()), (Iter2 != m_lstSampleWinServices.end()); Iter++, Iter2++ )
		{
			CPPUNIT_ASSERT_EQUAL( Iter2->GetID(), Iter->GetID() );
			CPPUNIT_ASSERT_EQUAL( Iter2->GetName(), Iter->GetName() );
			CPPUNIT_ASSERT_EQUAL( Iter2->GetPiriority(), Iter->GetPiriority() );
			CPPUNIT_ASSERT_EQUAL( Iter2->GetRestart(), Iter->GetRestart() );
		}

		delete winServiceResult;
		winServiceResult = NULL;
	}
}

/*******************************************************************
Test Win Services - SP
********************************************************************/
void 
WinServiceClientCPPTest::test_WinService_SP()
{
	EMS_RESULT hr = EMS_OK;

    //MEOSystemClient meoSystemClient( "localhost", 65001 );
	MEOSystemClient meoSystemClient;
		
	//getWinServicesById
	WinServicesConfig* winServiceResult = meoSystemClient.getWinServicesById("sp1");
	bool bResNotNull = winServiceResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string         m_szID = "sp1";
	float          m_fCheckPeriod = 60.0;
	string         m_szVersion = "test";
    list<WinServiceConfig> m_lstWinServices;
	list<WinServiceConfig> m_lstSampleWinServices;

	list<WinServiceConfig>::iterator Iter;
	list<WinServiceConfig>::iterator Iter2;

	// services in SP
	// EMS600Pipeline
	WinServiceConfig service1 = WinServiceConfig();
	service1.SetID("1");
	service1.SetName("EMS600Pipeline");
	service1.SetRestart("yes");
	service1.SetPiriority(1);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service1);

	// EMS600ConfigurationManager
	WinServiceConfig service2 = WinServiceConfig();
	service2.SetID("2");
	service2.SetName("EMS600ConfigurationManager");
	service2.SetRestart("no");
	service2.SetPiriority(2);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service2);

	// EMSMIServer
	WinServiceConfig service3 = WinServiceConfig();
	service3.SetID("3");
	service3.SetName("EMSMIServer");
	service3.SetRestart("yes");
	service3.SetPiriority(3);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service3);

	// EMS600SC
	WinServiceConfig service4 = WinServiceConfig();
	service4.SetID("4");
	service4.SetName("EMS600SC");
	service4.SetRestart("yes");
	service4.SetPiriority(4);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service4);

	// EMSSocketServer
	WinServiceConfig service5 = WinServiceConfig();
	service5.SetID("5");
	service5.SetName("EMSSocketServer");
	service5.SetRestart("yes");
	service5.SetPiriority(5);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service5);

	// EMSPipeMQBridge
	WinServiceConfig service6 = WinServiceConfig();
	service6.SetID("6");
	service6.SetName("EMSPipeMQBridge");
	service6.SetRestart("yes");
	service6.SetPiriority(6);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service6);

	if(winServiceResult)
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, winServiceResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_fCheckPeriod, winServiceResult->GetCheckPeriod() );
		CPPUNIT_ASSERT_EQUAL( m_szVersion, winServiceResult->GetVersion() );
		m_lstWinServices = winServiceResult->GetWinServices();
		for (Iter = m_lstWinServices.begin(), Iter2 = m_lstSampleWinServices.begin(); (Iter != m_lstWinServices.end()), (Iter2 != m_lstSampleWinServices.end()); Iter++, Iter2++ )
		{
			CPPUNIT_ASSERT_EQUAL( Iter2->GetID(), Iter->GetID() );
			CPPUNIT_ASSERT_EQUAL( Iter2->GetName(), Iter->GetName() );
			CPPUNIT_ASSERT_EQUAL( Iter2->GetPiriority(), Iter->GetPiriority() );
			CPPUNIT_ASSERT_EQUAL( Iter2->GetRestart(), Iter->GetRestart() );
		}

		delete winServiceResult;
		winServiceResult = NULL;
	}
}

/*******************************************************************
Test Win Services - FP
********************************************************************/
void 
WinServiceClientCPPTest::test_WinService_FP()
{
	EMS_RESULT hr = EMS_OK;

    //MEOSystemClient meoSystemClient( "localhost", 65001 );
	MEOSystemClient meoSystemClient;
		
	//getWinServicesById
	WinServicesConfig* winServiceResult = meoSystemClient.getWinServicesById("fp1");
	bool bResNotNull = winServiceResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string         m_szID = "fp1";
	float          m_fCheckPeriod = 10.0;
	string         m_szVersion = "test";
    list<WinServiceConfig> m_lstWinServices;
	list<WinServiceConfig> m_lstSampleWinServices;

	list<WinServiceConfig>::iterator Iter;
	list<WinServiceConfig>::iterator Iter2;

	// services in FP
	// EMS600Pipeline
	WinServiceConfig service1 = WinServiceConfig();
	service1.SetID("1");
	service1.SetName("EMS600Pipeline");
	service1.SetRestart("yes");
	service1.SetPiriority(1);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service1);

	// EMS600ConfigurationManager
	WinServiceConfig service2 = WinServiceConfig();
	service2.SetID("2");
	service2.SetName("EMS600ConfigurationManager");
	service2.SetRestart("no");
	service2.SetPiriority(2);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service2);

	// EMS600Collector
	WinServiceConfig service3 = WinServiceConfig();
	service3.SetID("3");
	service3.SetName("EMS600Collector");
	service3.SetRestart("yes");
	service3.SetPiriority(3);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service3);

	// EMSFPWSHost
	WinServiceConfig service4 = WinServiceConfig();
	service4.SetID("4");
	service4.SetName("EMSFPWSHost");
	service4.SetRestart("yes");
	service4.SetPiriority(4);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service4);

	// EMSPipeMQBridge
	WinServiceConfig service5 = WinServiceConfig();
	service5.SetID("5");
	service5.SetName("EMSPipeMQBridge");
	service5.SetRestart("yes");
	service5.SetPiriority(5);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service5);

	// EMS600Antenna
	WinServiceConfig service6 = WinServiceConfig();
	service6.SetID("6");
	service6.SetName("EMS600Antenna");
	service6.SetRestart("yes");
	service6.SetPiriority(6);
	m_lstSampleWinServices.insert(m_lstSampleWinServices.end(), service6);

	if(winServiceResult)
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, winServiceResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_fCheckPeriod, winServiceResult->GetCheckPeriod() );
		CPPUNIT_ASSERT_EQUAL( m_szVersion, winServiceResult->GetVersion() );
		m_lstWinServices = winServiceResult->GetWinServices();
		for (Iter = m_lstWinServices.begin(), Iter2 = m_lstSampleWinServices.begin(); (Iter != m_lstWinServices.end()), (Iter2 != m_lstSampleWinServices.end()); Iter++, Iter2++ )
		{
			CPPUNIT_ASSERT_EQUAL( Iter2->GetID(), Iter->GetID() );
			CPPUNIT_ASSERT_EQUAL( Iter2->GetName(), Iter->GetName() );
			CPPUNIT_ASSERT_EQUAL( Iter2->GetPiriority(), Iter->GetPiriority() );
			CPPUNIT_ASSERT_EQUAL( Iter2->GetRestart(), Iter->GetRestart() );
		}

		delete winServiceResult;
		winServiceResult = NULL;
	}
}