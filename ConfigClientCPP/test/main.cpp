/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/CompilerOutputter.h>
#include <cppunit/TestResult.h>
#include <cppunit/TestResultCollector.h>
#include <cppunit/TestRunner.h>
#include <cppunit/TextTestProgressListener.h>
#include <cppunit/BriefTestProgressListener.h>
#include <cppunit/XmlOutputter.h>
#include <cppunit/extensions/TestFactoryRegistry.h>
#include <stdexcept>
#include <fstream>
#include <map>
#include <string>

int main( int argc, char** argv )
{
	int iReturn = 0;

	//IEMSSatelliteInfo* pSatInfo = 0;
	std::string testPath = (argc > 1) ? std::string(argv[1]) : std::string("");

	// Create the event manager and test controller
	CPPUNIT_NS::TestResult controller;

	// Add a listener that colllects test result
	CPPUNIT_NS::TestResultCollector result;
	controller.addListener( &result );        

	// Add a listener that print dots as test run.
#ifdef WIN32
	CPPUNIT_NS::TextTestProgressListener progress;
#else
	CPPUNIT_NS::BriefTestProgressListener progress;
#endif
	controller.addListener( &progress );      

	// Add the top suite to the test runner
	CPPUNIT_NS::TestRunner runner;
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("SatClient Unit Test").makeTest() );
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("BeaconClient Unit Test").makeTest() );   
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("CountryCodeClient Unit Test").makeTest() );  
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("pipemqmappingclient Unit Test").makeTest() ); 
    runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("MEO System Unit Test").makeTest() );
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("MEO FP System Unit Test").makeTest() );
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("MEO SP System Unit Test").makeTest() );
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("MEO LP System Unit Test").makeTest() ); 
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("MEO LUT Unit Test").makeTest() );
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("Data Manager Unit Test").makeTest() );   
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("AlarmsWarningsClient Unit Test").makeTest() );  
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("AntennaClient Unit Test").makeTest() ); 
	runner.addTest( CPPUNIT_NS::TestFactoryRegistry::getRegistry("WinServiceClient Unit Test").makeTest() ); 
	
	try
	{
		CPPUNIT_NS::stdCOut() << "Running "  <<  testPath;
		runner.run( controller, testPath );

		CPPUNIT_NS::stdCOut() << "\n";

		// Print test in a compiler compatible format.
		CPPUNIT_NS::CompilerOutputter outputter( &result, CPPUNIT_NS::stdCOut() );
		outputter.write(); 

		// Uncomment this for XML output
		//    std::ofstream file( "tests.xml" );
		//    CPPUNIT_NS::XmlOutputter xml( &result, file );
		//    xml.setStyleSheet( "report.xsl" );
		//    xml.write();
		//    file.close();
	}
	catch ( std::invalid_argument &e )  // Test path not resolved
	{
		CPPUNIT_NS::stdCOut()  <<  "\n"  
								<<  "ERROR: "  <<  e.what()
								<< "\n";
		iReturn = 0;
	}

	iReturn = result.wasSuccessful() ? 0 : 1;

	return iReturn;
}