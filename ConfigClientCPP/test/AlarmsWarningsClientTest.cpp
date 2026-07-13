/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "AlarmsWarningsClientTest.h"

#include <cppunit/Portability.h>

inline std::string alarmsWarningsClientCPPSuiteName()
{
	return "AlarmsWarningsClient Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( AlarmsWarningsClientCPPTest,
                                       alarmsWarningsClientCPPSuiteName() );

AlarmsWarningsClientCPPTest::AlarmsWarningsClientCPPTest()
{
}

AlarmsWarningsClientCPPTest::~AlarmsWarningsClientCPPTest()
{
}

/*******************************************************************
Test Alarms
********************************************************************/
void 
AlarmsWarningsClientCPPTest::test_AlarmsClient()
{
	EMS_RESULT hr = EMS_OK;

	//EMSAlarmsWarningsClient alarmsWarningsClient( "localhost", 65001 );
	EMSAlarmsWarningsClient alarmsWarningsClient;

    //getAllAlarms
	map<string,KeyValueItem> mapAlarms = alarmsWarningsClient.getAllAlarms();
	bool bMapResNotEmpty = mapAlarms.empty();
	CPPUNIT_ASSERT_EQUAL( false, bMapResNotEmpty );
	

	//getAlarmValueById
	//Alarm AntennaBeamAngle
	double alarmValue = alarmsWarningsClient.getAlarmValueById("AntennaBeamAngle");
	CPPUNIT_ASSERT_EQUAL( 5.0, alarmValue );

	//Alarm AntennaDelay
	alarmValue = alarmsWarningsClient.getAlarmValueById("AntennaDelay");
	CPPUNIT_ASSERT_EQUAL( 10.0, alarmValue );

	//Alarm AntennaMinAngle
	alarmValue = alarmsWarningsClient.getAlarmValueById("AntennaMinAngle");
	CPPUNIT_ASSERT_EQUAL( 5.0, alarmValue );

    //Alarm CollectorADCRM
	alarmValue = alarmsWarningsClient.getAlarmValueById("CollectorADCRM");
	CPPUNIT_ASSERT_EQUAL( 100.0, alarmValue );

	//Alarm CollectorModIndex
	alarmValue = alarmsWarningsClient.getAlarmValueById("CollectorModIndex");
	CPPUNIT_ASSERT_EQUAL( 1.75, alarmValue );

    //Alarm CommsContactFreq
	alarmValue = alarmsWarningsClient.getAlarmValueById("CommsContactFreq");
	CPPUNIT_ASSERT_EQUAL( 0.0, alarmValue );

	//Alarm CommsRetries
	alarmValue = alarmsWarningsClient.getAlarmValueById("CommsRetries");
	CPPUNIT_ASSERT_EQUAL( (double)3, alarmValue );

	//Alarm ElevationMin
	alarmValue = alarmsWarningsClient.getAlarmValueById("ElevationMin");
	CPPUNIT_ASSERT_EQUAL( 5.0, alarmValue );

    //Alarm EquipTempMax
	alarmValue = alarmsWarningsClient.getAlarmValueById("EquipTempMax");
	CPPUNIT_ASSERT_EQUAL( 80.0, alarmValue );

	//Alarm EquipTempMin
	alarmValue = alarmsWarningsClient.getAlarmValueById("EquipTempMin");
	CPPUNIT_ASSERT_EQUAL( -55.0, alarmValue );

    //Alarm FreqReport
	alarmValue = alarmsWarningsClient.getAlarmValueById("FreqReport");
	CPPUNIT_ASSERT_EQUAL( 30.0, alarmValue  );

	//Alarm InsideTempMax
	alarmValue = alarmsWarningsClient.getAlarmValueById("InsideTempMax");
	CPPUNIT_ASSERT_EQUAL( 45.0, alarmValue );

	//Alarm InsideTempMin
	alarmValue = alarmsWarningsClient.getAlarmValueById("InsideTempMin");
	CPPUNIT_ASSERT_EQUAL( -1.0, alarmValue );

	//Alarm OutsideTempMax
	alarmValue = alarmsWarningsClient.getAlarmValueById("OutsideTempMax");
	CPPUNIT_ASSERT_EQUAL( 45.0, alarmValue );

	//Alarm OutsideTempMax
	alarmValue = alarmsWarningsClient.getAlarmValueById("OutsideTempMax");
	CPPUNIT_ASSERT_EQUAL( 45.0, alarmValue );

	//Alarm OutsideTempMin
	alarmValue = alarmsWarningsClient.getAlarmValueById("OutsideTempMin");
	CPPUNIT_ASSERT_EQUAL( -55.0, alarmValue );

	//Alarm ReportMax
	alarmValue = alarmsWarningsClient.getAlarmValueById("ReportMax");
	CPPUNIT_ASSERT_EQUAL( (double)5, alarmValue );

	//Alarm ReportMin
	alarmValue = alarmsWarningsClient.getAlarmValueById("ReportMin");
	CPPUNIT_ASSERT_EQUAL( (double)1, alarmValue );

	//Alarm SARR406CountsMin
	alarmValue = alarmsWarningsClient.getAlarmValueById("SARR406CountsMin");
	CPPUNIT_ASSERT_EQUAL( (double)0, alarmValue );

	//Alarm SARR406SolutionsMin
	alarmValue = alarmsWarningsClient.getAlarmValueById("SARR406SolutionsMin");
	CPPUNIT_ASSERT_EQUAL( (double)0, alarmValue );

	//Alarm SARR406TimeMin
	alarmValue = alarmsWarningsClient.getAlarmValueById("SARR406TimeMin");
	CPPUNIT_ASSERT_EQUAL( (double)600.0, alarmValue );

	//Alarm WidebandSyncLosses
	alarmValue = alarmsWarningsClient.getAlarmValueById("WidebandSyncLosses");
	CPPUNIT_ASSERT_EQUAL( (double)10, alarmValue  );
}

/*******************************************************************
Test Warnings
********************************************************************/
void 
AlarmsWarningsClientCPPTest::test_WarningsClient()
{
	EMS_RESULT hr = EMS_OK;

	//EMSAlarmsWarningsClient alarmsWarningsClient( "localhost", 65001 );
	EMSAlarmsWarningsClient alarmsWarningsClient;

	//getAllWarnings
	map<string,KeyValueItem> mapWarnings = alarmsWarningsClient.getAllWarnings();
	bool bMapResNotEmpty = mapWarnings.empty();
	CPPUNIT_ASSERT_EQUAL( false, bMapResNotEmpty );

	//getWarningValueById
	//Warning AntennaBeamAngle
	double warningValue = alarmsWarningsClient.getWarningValueById("AntennaBeamAngle");
	CPPUNIT_ASSERT_EQUAL( 3.0, warningValue );

	//Warning AntennaDelay
	warningValue = alarmsWarningsClient.getWarningValueById("AntennaDelay");
	CPPUNIT_ASSERT_EQUAL( 7.0, warningValue );

	//Warning AntennaMinAngle
	warningValue = alarmsWarningsClient.getWarningValueById("AntennaMinAngle");
	CPPUNIT_ASSERT_EQUAL( 3.0, warningValue );

	//Warning CollectorADCRM
	warningValue = alarmsWarningsClient.getWarningValueById("CollectorADCRM");
	CPPUNIT_ASSERT_EQUAL( 100.0, warningValue );

	//Warning CollectorModIndex
	warningValue = alarmsWarningsClient.getWarningValueById("CollectorModIndex");
	CPPUNIT_ASSERT_EQUAL( 1.1, warningValue );

	//Warning CommsContactFreq
	warningValue = alarmsWarningsClient.getWarningValueById("CommsContactFreq");
	CPPUNIT_ASSERT_EQUAL( 0.0, warningValue );

	//Warning CommsRetries
	warningValue = alarmsWarningsClient.getWarningValueById("CommsRetries");
	CPPUNIT_ASSERT_EQUAL( (double)3, warningValue );

	//Warning ElevationMin
	warningValue = alarmsWarningsClient.getWarningValueById("ElevationMin");
	CPPUNIT_ASSERT_EQUAL( 5.0, warningValue );

	//Warning EquipTempMax
	warningValue = alarmsWarningsClient.getWarningValueById("EquipTempMax");
	CPPUNIT_ASSERT_EQUAL( 70.0, warningValue );

	//Warning EquipTempMin
	warningValue = alarmsWarningsClient.getWarningValueById("EquipTempMin");
	CPPUNIT_ASSERT_EQUAL( -45.0, warningValue );

	//Warning FreqReport
	warningValue = alarmsWarningsClient.getWarningValueById("FreqReport");
	CPPUNIT_ASSERT_EQUAL( 60.0, warningValue );

	//Warning InsideTempMax
	warningValue = alarmsWarningsClient.getWarningValueById("InsideTempMax");
	CPPUNIT_ASSERT_EQUAL( 40.0, warningValue );

	//Warning InsideTempMin
	warningValue = alarmsWarningsClient.getWarningValueById("InsideTempMin");
	CPPUNIT_ASSERT_EQUAL( 1.0, warningValue );

	//Warning OutsideTempMax
	warningValue = alarmsWarningsClient.getWarningValueById("OutsideTempMax");
	CPPUNIT_ASSERT_EQUAL( 45.0, warningValue );

	//Warning OutsideTempMin
	warningValue = alarmsWarningsClient.getWarningValueById("OutsideTempMin");
	CPPUNIT_ASSERT_EQUAL( -45.0, warningValue );

	//Warning ReportMax
	warningValue = alarmsWarningsClient.getWarningValueById("ReportMax");
	CPPUNIT_ASSERT_EQUAL( (double)5, warningValue );

	//Warning ReportMin
	warningValue = alarmsWarningsClient.getWarningValueById("ReportMin");
	CPPUNIT_ASSERT_EQUAL( (double)1, warningValue );

	//Warning SARR406CountsMin
	warningValue = alarmsWarningsClient.getWarningValueById("SARR406CountsMin");
	CPPUNIT_ASSERT_EQUAL( (double)0, warningValue );

	//Warning SARR406SolutionsMin
	warningValue = alarmsWarningsClient.getWarningValueById("SARR406SolutionsMin");
	CPPUNIT_ASSERT_EQUAL( (double)0, warningValue );

	//Warning SARR406TimeMin
	warningValue = alarmsWarningsClient.getWarningValueById("SARR406TimeMin");
	CPPUNIT_ASSERT_EQUAL( 600.0, warningValue );

	//Warning WidebandSyncLosses
	warningValue = alarmsWarningsClient.getWarningValueById("WidebandSyncLosses");
	CPPUNIT_ASSERT_EQUAL( (double)9, warningValue );
}

