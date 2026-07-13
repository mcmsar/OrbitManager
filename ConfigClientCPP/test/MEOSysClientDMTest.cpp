/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "MEOSysClientDMTest.h"

#include <cppunit/Portability.h>

inline std::string meoSysClientDMCPPSuiteName()
{
	return "Data Manager Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( MEOSysClientDMCPPTest,
                                       meoSysClientDMCPPSuiteName() );

MEOSysClientDMCPPTest::MEOSysClientDMCPPTest()
{
}

MEOSysClientDMCPPTest::~MEOSysClientDMCPPTest()
{
}

/*******************************************************************
Data Manager
********************************************************************/
void 
MEOSysClientDMCPPTest::test_data_manager()
{
	EMS_RESULT hr = EMS_OK;

	/*MEOSystemClient meoSystemClient( "localhost", 65001 );*/
	MEOSystemClient meoSystemClient;

	//getDataManagerById
	DataManagerConfig* dataManagerResult = meoSystemClient.getDataManagerById("sp1");
	bool bResNotNull = dataManagerResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string         m_szID = "sp1";
	unsigned long  m_ulCheckPeriod = 60;
	string         m_szDBDrive = "d:";
	string         m_szDBName = "db_sample_name";
	string         m_szDirPath = "D:D:\\EMS Technologies\\LUT Server";
	unsigned long    m_ulMinFreeDeskSpace = 0;
	//list<DataSourceConfig> m_lstDataSource; 
	//list<DataSourceConfig> m_samplelstDataSource; 
	//DataSourceConfig sample1;
	//sample1.SetID("1");
	//sample1.SetName("emsrt_antenna");
	//sample1.SetType("db");
	//sample1.SetTimeLimit(90);
	//sample1.SetMaxFileSize(0);
	//sample1.SetMaxNumOfFiles(0);
	//m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample1);
	//DataSourceConfig sample2;
	//sample2.SetID("2");
	//sample2.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\send");
	//sample2.SetType("dir");
	//sample2.SetTimeLimit(90);
	//sample2.SetMaxFileSize(0);
	//sample2.SetMaxNumOfFiles(0);
	//m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample2);
	//list<DataSourceConfig>::iterator Iter;
	//list<DataSourceConfig>::iterator Iter2;

	if( dataManagerResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, dataManagerResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_ulCheckPeriod, dataManagerResult->GetCheckPeriod() );
		CPPUNIT_ASSERT_EQUAL( m_szDBDrive, dataManagerResult->GetDBDrive() );
		CPPUNIT_ASSERT_EQUAL( m_szDBName, dataManagerResult->GetDBName() );
		CPPUNIT_ASSERT_EQUAL( m_szDirPath, dataManagerResult->GetDirPath() );
		CPPUNIT_ASSERT_EQUAL( m_ulMinFreeDeskSpace, dataManagerResult->GetMinFreeDeskSpace() );
		//m_lstDataSource = dataManagerResult->GetDataSource();
		//CPPUNIT_ASSERT_EQUAL( m_samplelstDataSource.size(), m_lstDataSource.size() );
		//for (Iter = m_lstDataSource.begin(), Iter2 = m_samplelstDataSource.begin(); (Iter != m_lstDataSource.end()), (Iter2 != m_samplelstDataSource.end()); Iter++, Iter2++ )
		//{
		//	CPPUNIT_ASSERT_EQUAL( Iter->GetID(), Iter2->GetID());
		//	CPPUNIT_ASSERT_EQUAL( Iter->GetName(), Iter2->GetName());
		//	CPPUNIT_ASSERT_EQUAL( Iter->GetType(), Iter2->GetType());
		//	CPPUNIT_ASSERT_EQUAL( Iter->GetTimeLimit(), Iter2->GetTimeLimit());
		//	CPPUNIT_ASSERT_EQUAL( Iter->GetMaxFileSize(), Iter2->GetMaxFileSize());
		//	CPPUNIT_ASSERT_EQUAL( Iter->GetMaxNumOfFiles(), Iter2->GetMaxNumOfFiles());
		//}

		delete dataManagerResult;
		dataManagerResult = NULL;
	}
}

/*******************************************************************
Data Manager - LP
********************************************************************/
void 
MEOSysClientDMCPPTest::test_data_manager_LP()
{
	EMS_RESULT hr = EMS_OK;

	/*MEOSystemClient meoSystemClient( "localhost", 65001 );*/
	MEOSystemClient meoSystemClient;

	//getDataManagerById
	DataManagerConfig* dataManagerResult = meoSystemClient.getDataManagerById("Lp1");
	bool bResNotNull = dataManagerResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	string         m_szID = "Lp1";
	unsigned long  m_ulCheckPeriod = 60;
	string         m_szDBDrive = "d:";
	string         m_szDBName = "meolut600.db";
	string         m_szDirPath = "D:\\EMS Technologies\\database";
	unsigned long    m_ulMinFreeDeskSpace = 0;
	list<DataSourceConfig> m_lstDataSource; 
	list<DataSourceConfig> m_samplelstDataSource; 

	DataSourceConfig sample1;
	sample1.SetID("1");
	sample1.SetName("EMSRT_ANTENNA");
	sample1.SetType("DB");
	sample1.SetTimeLimit(90);
	sample1.SetMaxFileSize(0);
	sample1.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample1);

	DataSourceConfig sample2;
	sample2.SetID("2");
	sample2.SetName("EMSRT_CALIB406");
	sample2.SetType("DB");
	sample2.SetTimeLimit(90);
	sample2.SetMaxFileSize(0);
	sample2.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample2);

	DataSourceConfig sample3;
	sample3.SetID("3");
	sample3.SetName("EMSRT_CALIBCBC");
	sample3.SetType("DB");
	sample3.SetTimeLimit(90);
	sample3.SetMaxFileSize(0);
	sample3.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample3);

	DataSourceConfig sample4;
	sample4.SetID("4");
	sample4.SetName("EMSRT_CALIBCBC_STATS");
	sample4.SetType("DB");
	sample4.SetTimeLimit(90);
	sample4.SetMaxFileSize(0);
	sample4.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample4);

	DataSourceConfig sample5;
	sample5.SetID("5");
	sample5.SetName("EMSRT_CBC");
	sample5.SetType("DB");
	sample5.SetTimeLimit(90);
	sample5.SetMaxFileSize(0);
	sample5.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample5);

	DataSourceConfig sample6;
	sample6.SetID("6");
	sample6.SetName("EMSRT_COLLECTOR");
	sample6.SetType("DB");
	sample6.SetTimeLimit(90);
	sample6.SetMaxFileSize(0);
	sample6.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample6);

	DataSourceConfig sample7;
	sample7.SetID("7");
	sample7.SetName("EMSRT_COMB406");
	sample7.SetType("DB");
	sample7.SetTimeLimit(90);
	sample7.SetMaxFileSize(0);
	sample7.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample7);

	DataSourceConfig sample8;
	sample8.SetID("8");
	sample8.SetName("EMSRT_COMB406_STATS");
	sample8.SetType("DB");
	sample8.SetTimeLimit(90);
	sample8.SetMaxFileSize(0);
	sample8.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample8);

	DataSourceConfig sample9;
	sample9.SetID("9");
	sample9.SetName("EMSRT_COMMS_STATS");
	sample9.SetType("DB");
	sample9.SetTimeLimit(90);
	sample9.SetMaxFileSize(0);
	sample9.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample9);

	DataSourceConfig sample10;
	sample10.SetID("10");
	sample10.SetName("EMSRT_CONFIG");
	sample10.SetType("DB");
	sample10.SetTimeLimit(90);
	sample10.SetMaxFileSize(0);
	sample10.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample10);

	DataSourceConfig sample11;
	sample11.SetID("11");
	sample11.SetName("EMSRT_GEO_CALIB406_STATS");
	sample11.SetType("DB");
	sample11.SetTimeLimit(90);
	sample11.SetMaxFileSize(0);
	sample11.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample11);

	DataSourceConfig sample12;
	sample12.SetID("12");
	sample12.SetName("EMSRT_GEO_STATS");
	sample12.SetType("DB");
	sample12.SetTimeLimit(90);
	sample12.SetMaxFileSize(0);
	sample12.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample12);

	DataSourceConfig sample13;
	sample13.SetID("13");
	sample13.SetName("EMSRT_LEO_CALIB406_STATS");
	sample13.SetType("DB");
	sample13.SetTimeLimit(90);
	sample13.SetMaxFileSize(0);
	sample13.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample13);

	DataSourceConfig sample14;
	sample14.SetID("14");
	sample14.SetName("EMSRT_LOCATE");
	sample14.SetType("DB");
	sample14.SetTimeLimit(90);
	sample14.SetMaxFileSize(0);
	sample14.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample14);

	DataSourceConfig sample15;
	sample15.SetID("15");
	sample15.SetName("EMSRT_LOCATE_STATS");
	sample15.SetType("DB");
	sample15.SetTimeLimit(90);
	sample15.SetMaxFileSize(0);
	sample15.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample15);

	DataSourceConfig sample16;
	sample16.SetID("16");
	sample16.SetName("EMSRT_LOG");
	sample16.SetType("DB");
	sample16.SetTimeLimit(90);
	sample16.SetMaxFileSize(0);
	sample16.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample16);

	DataSourceConfig sample17;
	sample17.SetID("17");
	sample17.SetName("EMSRT_ORBIT");
	sample17.SetType("DB");
	sample17.SetTimeLimit(90);
	sample17.SetMaxFileSize(0);
	sample17.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample17);

	DataSourceConfig sample18;
	sample18.SetID("18");
	sample18.SetName("EMSRT_ORBIT_STATS");
	sample18.SetType("DB");
	sample18.SetTimeLimit(90);
	sample18.SetMaxFileSize(0);
	sample18.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample18);

	DataSourceConfig sample19;
	sample19.SetID("19");
	sample19.SetName("EMSRT_PASS_STATS");
	sample19.SetType("DB");
	sample19.SetTimeLimit(90);
	sample19.SetMaxFileSize(0);
	sample19.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample19);

	DataSourceConfig sample20;
	sample20.SetID("20");
	sample20.SetName("EMSRT_RESIDUAL");
	sample20.SetType("DB");
	sample20.SetTimeLimit(90);
	sample20.SetMaxFileSize(0);
	sample20.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample20);

	DataSourceConfig sample21;
	sample21.SetID("21");
	sample21.SetName("EMSRT_SARP_CALIB");
	sample21.SetType("DB");
	sample21.SetTimeLimit(90);
	sample21.SetMaxFileSize(0);
	sample21.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample21);

	DataSourceConfig sample22;
	sample22.SetID("22");
	sample22.SetName("EMSRT_SARP_CALIB_STATS");
	sample22.SetType("DB");
	sample22.SetTimeLimit(90);
	sample22.SetMaxFileSize(0);
	sample22.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample22);

	DataSourceConfig sample23;
	sample23.SetID("23");
	sample23.SetName("EMSRT_SARP");
	sample23.SetType("DB");
	sample23.SetTimeLimit(90);
	sample23.SetMaxFileSize(0);
	sample23.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample23);

	DataSourceConfig sample24;
	sample24.SetID("24");
	sample24.SetName("EMSRT_SARR_CALIB");
	sample24.SetType("DB");
	sample24.SetTimeLimit(90);
	sample24.SetMaxFileSize(0);
	sample24.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample24);

	DataSourceConfig sample25;
	sample25.SetID("25");
	sample25.SetName("EMSRT_SARR_CALIB_STATS");
	sample25.SetType("DB");
	sample25.SetTimeLimit(90);
	sample25.SetMaxFileSize(0);
	sample25.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample25);

	DataSourceConfig sample26;
	sample26.SetID("26");
	sample26.SetName("EMSRT_SARR");
	sample26.SetType("DB");
	sample26.SetTimeLimit(7);
	sample26.SetMaxFileSize(0);
	sample26.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample26);

	DataSourceConfig sample27;
	sample27.SetID("27");
	sample27.SetName("EMSRT_SAT_TRACK");
	sample27.SetType("DB");
	sample27.SetTimeLimit(5);
	sample27.SetMaxFileSize(0);
	sample27.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample27);

	DataSourceConfig sample28;
	sample28.SetID("28");
	sample28.SetName("EMSRT_SENSOR");
	sample28.SetType("DB");
	sample28.SetTimeLimit(90);
	sample28.SetMaxFileSize(0);
	sample28.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample28);

	DataSourceConfig sample29;
	sample29.SetID("29");
	sample29.SetName("EMSRT_SPECTRUM");
	sample29.SetType("DB");
	sample29.SetTimeLimit(7);
	sample29.SetMaxFileSize(0);
	sample29.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample29);

	DataSourceConfig sample30;
	sample30.SetID("30");
	sample30.SetName("EMSRT_STAT_SUMMARY");
	sample30.SetType("DB");
	sample30.SetTimeLimit(90);
	sample30.SetMaxFileSize(0);
	sample30.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample30);

	DataSourceConfig sample31;
	sample31.SetID("31");
	sample31.SetName("EMSRT_WIDEBAND_STATS");
	sample31.SetType("DB");
	sample31.SetTimeLimit(90);
	sample31.SetMaxFileSize(0);
	sample31.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample31);

	DataSourceConfig sample32;
	sample32.SetID("32");
	sample32.SetName("EMSRT_AUDIO");
	sample32.SetType("DB");
	sample32.SetTimeLimit(2);
	sample32.SetMaxFileSize(0);
	sample32.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample32);

	DataSourceConfig sample33;
	sample33.SetID("33");
	sample33.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\send");
	sample33.SetType("PATH");
	sample33.SetTimeLimit(1);
	sample33.SetMaxFileSize(500);
	sample33.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample33);

	DataSourceConfig sample34;
	sample34.SetID("34");
	sample34.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\sent");
	sample34.SetType("PATH");
	sample34.SetTimeLimit(0.1);
	sample34.SetMaxFileSize(500);
	sample34.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample34);

	DataSourceConfig sample35;
	sample35.SetID("35");
	sample35.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\processed");
	sample35.SetType("PATH");
	sample35.SetTimeLimit(1);
	sample35.SetMaxFileSize(500);
	sample35.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample35);

	DataSourceConfig sample36;
	sample36.SetID("36");
	sample36.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\processing");
	sample36.SetType("PATH");
	sample36.SetTimeLimit(5);
	sample36.SetMaxFileSize(500);
	sample36.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample36);

	DataSourceConfig sample37;
	sample37.SetID("37");
	sample37.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\undelivered");
	sample37.SetType("PATH");
	sample37.SetTimeLimit(5);
	sample37.SetMaxFileSize(500);
	sample37.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample37);

	DataSourceConfig sample38;
	sample38.SetID("38");
	sample38.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\recv");
	sample38.SetType("PATH");
	sample38.SetTimeLimit(1);
	sample38.SetMaxFileSize(500);
	sample38.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample38);

	DataSourceConfig sample39;
	sample39.SetID("39");
	sample39.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\binary\\sent");
	sample39.SetType("PATH");
	sample39.SetTimeLimit(0.08);
	sample39.SetMaxFileSize(500);
	sample39.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample39);

	DataSourceConfig sample40;
	sample40.SetID("40");
	sample40.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\binary\\processed");
	sample40.SetType("PATH");
	sample40.SetTimeLimit(0.08);
	sample40.SetMaxFileSize(500);
	sample40.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample40);

	DataSourceConfig sample41;
	sample41.SetID("41");
	sample41.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\out");
	sample41.SetType("PATH");
	sample41.SetTimeLimit(5);
	sample41.SetMaxFileSize(500);
	sample41.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample41);

	DataSourceConfig sample42;
	sample42.SetID("42");
	sample42.SetName("D:\\EMS Technologies\\LUT Server\\Data\\LPC\\BeaconData\\Process");
	sample42.SetType("PATH");
	sample42.SetTimeLimit(7);
	sample42.SetMaxFileSize(500);
	sample42.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample42);

	DataSourceConfig sample43;
	sample43.SetID("43");
	sample43.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\binary\\send");
	sample43.SetType("PATH");
	sample43.SetTimeLimit(0.1);
	sample43.SetMaxFileSize(500);
	sample43.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample43);

	DataSourceConfig sample44;
	sample44.SetID("44");
	sample44.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\Transfer");
	sample44.SetType("PATH");
	sample44.SetTimeLimit(1);
	sample44.SetMaxFileSize(500);
	sample44.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample44);

	DataSourceConfig sample45;
	sample45.SetID("45");
	sample45.SetName("D:\\EMS Technologies\\LUT Server\\Data\\LPC\\BeaconData\\LocTrace");
	sample45.SetType("PATH");
	sample45.SetTimeLimit(7);
	sample45.SetMaxFileSize(500);
	sample45.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample45);

	DataSourceConfig sample46;
	sample46.SetID("46");
	sample46.SetName("D:\\EMS Technologies\\LUT Server\\Data\\DAC");
	sample46.SetType("PATH");
	sample46.SetTimeLimit(1);
	sample46.SetMaxFileSize(500);
	sample46.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample46);

	DataSourceConfig sample47;
	sample47.SetID("47");
	sample47.SetName("EMSRT_CALIB406_EXT");
	sample47.SetType("DB");
	sample47.SetTimeLimit(90);
	sample47.SetMaxFileSize(0);
	sample47.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample47);

	DataSourceConfig sample48;
	sample48.SetID("48");
	sample48.SetName("EMSRT_CALIB406_2");
	sample48.SetType("DB");
	sample48.SetTimeLimit(90);
	sample48.SetMaxFileSize(0);
	sample48.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample48);

	DataSourceConfig sample49;
	sample49.SetID("49");
	sample49.SetName("D:\\EMS Technologies\\External\\MCP");
	sample49.SetType("PATH");
	sample49.SetTimeLimit(0.1);
	sample49.SetMaxFileSize(500);
	sample49.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample49);

	DataSourceConfig sample50;
	sample50.SetID("50");
	sample50.SetName("D:\\EMS Technologies\\External\\FMCC");
	sample50.SetType("PATH");
	sample50.SetTimeLimit(0.1);
	sample50.SetMaxFileSize(500);
	sample50.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample50);

	DataSourceConfig sample51;
	sample51.SetID("51");
	sample51.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\MCC_Out\\processed");
	sample51.SetType("PATH");
	sample51.SetTimeLimit(1);
	sample51.SetMaxFileSize(500);
	sample51.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample51);

	DataSourceConfig sample52;
	sample52.SetID("52");
	sample52.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\MCP_FTP_Out\\processed");
	sample52.SetType("PATH");
	sample52.SetTimeLimit(1);
	sample52.SetMaxFileSize(0);
	sample52.SetMaxNumOfFiles(0);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample52);

	DataSourceConfig sample53;
	sample53.SetID("53");
	sample53.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\Toa_Foa\\sent");
	sample53.SetType("PATH");
	sample53.SetTimeLimit(2);
	sample53.SetMaxFileSize(500);
	sample53.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample53);

	DataSourceConfig sample54;
	sample54.SetID("54");
	sample54.SetName("D:\\EMS Technologies\\LUT Server\\Messages\\Out_Pocessed");
	sample54.SetType("PATH");
	sample54.SetTimeLimit(1);
	sample54.SetMaxFileSize(500);
	sample54.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample54);

	DataSourceConfig sample55;
	sample55.SetID("55");
	sample55.SetName("D:\\EMS Technologies\\LUT Server\\Data\\LPC\\BeaconData\\LocTrace");
	sample55.SetType("PATH");
	sample55.SetTimeLimit(2);
	sample55.SetMaxFileSize(500);
	sample55.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample55);

	DataSourceConfig sample56;
	sample56.SetID("56");
	sample56.SetName("C:\\mule\\mule-standalone-3.1.2\\logs");
	sample56.SetType("PATH");
	sample56.SetTimeLimit(2);
	sample56.SetMaxFileSize(500);
	sample56.SetMaxNumOfFiles(200);
	m_samplelstDataSource.insert(m_samplelstDataSource.end(), sample56);

	list<DataSourceConfig>::iterator Iter;
	list<DataSourceConfig>::iterator Iter2;

	if( dataManagerResult )
	{
		CPPUNIT_ASSERT_EQUAL( m_szID, dataManagerResult->GetID() );
		CPPUNIT_ASSERT_EQUAL( m_ulCheckPeriod, dataManagerResult->GetCheckPeriod() );
		CPPUNIT_ASSERT_EQUAL( m_szDBDrive, dataManagerResult->GetDBDrive() );
		CPPUNIT_ASSERT_EQUAL( m_szDBName, dataManagerResult->GetDBName() );
		CPPUNIT_ASSERT_EQUAL( m_szDirPath, dataManagerResult->GetDirPath() );
		CPPUNIT_ASSERT_EQUAL( m_ulMinFreeDeskSpace, dataManagerResult->GetMinFreeDeskSpace() );
		m_lstDataSource = dataManagerResult->GetDataSource();
		CPPUNIT_ASSERT_EQUAL( m_samplelstDataSource.size(), m_lstDataSource.size() );
		for (Iter = m_lstDataSource.begin(), Iter2 = m_samplelstDataSource.begin(); (Iter != m_lstDataSource.end()), (Iter2 != m_samplelstDataSource.end()); Iter++, Iter2++ )
		{
			CPPUNIT_ASSERT_EQUAL( Iter->GetID(), Iter2->GetID());
			CPPUNIT_ASSERT_EQUAL( Iter->GetName(), Iter2->GetName());
			CPPUNIT_ASSERT_EQUAL( Iter->GetType(), Iter2->GetType());
			CPPUNIT_ASSERT_EQUAL( Iter->GetTimeLimit(), Iter2->GetTimeLimit());
			CPPUNIT_ASSERT_EQUAL( Iter->GetMaxFileSize(), Iter2->GetMaxFileSize());
			CPPUNIT_ASSERT_EQUAL( Iter->GetMaxNumOfFiles(), Iter2->GetMaxNumOfFiles());
		}

		delete dataManagerResult;
		dataManagerResult = NULL;
	}
}