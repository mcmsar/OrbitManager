/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include <cppunit/TestAssert.h>
#include "meomodel.h"
#include "PipeMQBridgeClientTest.h"

#include <cppunit/Portability.h>

inline std::string pipeMQBridgeClientCPPSuiteName()
{
	return "pipemqmappingclient Unit Test";
}

CPPUNIT_TEST_SUITE_NAMED_REGISTRATION( PipeMQBridgeClientCPPTest,
                                       pipeMQBridgeClientCPPSuiteName() );

PipeMQBridgeClientCPPTest::PipeMQBridgeClientCPPTest()
{
}

PipeMQBridgeClientCPPTest::~PipeMQBridgeClientCPPTest()
{
}

/*******************************************************************
Test PipeMQBridge
********************************************************************/
void 
PipeMQBridgeClientCPPTest::test_pipemqmappingclient()
{
	EMS_RESULT hr = EMS_OK;

	//PipeMQMappingClient pipeMQClient( "localhost", 65001 );
	PipeMQMappingClient pipeMQClient;

	//getAllBridgeMappings
	list<BridgeConfig*> bridgeConfigListResult = pipeMQClient.getAllBridgeMappings();
	bool bListResNotEmpty = bridgeConfigListResult.empty();
	CPPUNIT_ASSERT_EQUAL( false, bListResNotEmpty );

	//getByBridgeMappingId
    BridgeConfig* bridgeConfigResult = pipeMQClient.getByBridgeMappingId("1");
	bool bResNotNull = bridgeConfigResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	std::string m_subsystem_id = "1";
	int m_iPipeMQMappingSize = 5;

	//mapping 1
	std::string m_mappingName_1 = "1_logs_mq_to_pipe";
	DIRECTION_TYPE m_eDirection_1 = MSG_DIRECTION_MQTOPIPE;
	std::list<ULONG> m_lstFiltered_1;
	int m_iLstFilteredSize_1 = 0;
	std::string m_mapToType_1 = "";
	std::string m_MQName_1 = "legacy.logs";
	std::string m_szHttp = "tcp:";
    std::string m_MQUrl_1 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_1 = 3;
	ULONG m_ulRecordSize_1 = 278;
	MSGTYPE m_eSrcType_1 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_1 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_1 = true;

	if( bridgeConfigResult )
	{
        CPPUNIT_ASSERT_EQUAL( m_subsystem_id, bridgeConfigResult->GetBridgeMappingListID() );

		list<PipeMQAdaptorConfig> pipeMQAdaptorConfigList = bridgeConfigResult->GetPipeMQAdaptorConfigs();
		CPPUNIT_ASSERT_EQUAL( m_iPipeMQMappingSize, (int)pipeMQAdaptorConfigList.size() );

		CPPUNIT_ASSERT_EQUAL( m_mappingName_1, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_1, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_1, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_1, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_1, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_1, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_1, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_1, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_1, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_1, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_1, pipeMQAdaptorConfigList.front().IsPersistent() );

		delete bridgeConfigResult;
		bridgeConfigResult = NULL;
	}
}

/*******************************************************************
Test PipeMQBridge - test_pipemqmapping_lp
********************************************************************/
void 
PipeMQBridgeClientCPPTest::test_pipemqmapping_lp()
{
	EMS_RESULT hr = EMS_OK;

	//PipeMQMappingClient pipeMQClient( "localhost", 65001 );
	PipeMQMappingClient pipeMQClient;

	//getByBridgeMappingId
    BridgeConfig* bridgeConfigResult = pipeMQClient.getByBridgeMappingId("1");
	bool bResNotNull = bridgeConfigResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

	std::string m_subsystem_id = "1";
	int m_iPipeMQMappingSize = 5;

	std::string m_szHttp = "tcp:";

	//mapping 1
	std::string m_mappingName_1 = "1_logs_mq_to_pipe";
	DIRECTION_TYPE m_eDirection_1 = MSG_DIRECTION_MQTOPIPE;
	std::list<ULONG> m_lstFiltered_1;
	int m_iLstFilteredSize_1 = 0;
	std::string m_mapToType_1 = "";
	std::string m_MQName_1 = "legacy.logs";
    std::string m_MQUrl_1 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_1 = 3;
	ULONG m_ulRecordSize_1 = 278;
	MSGTYPE m_eSrcType_1 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_1 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_1 = true;

	//mapping 2
	std::string m_mappingName_2 = "1_status_mq_to_pipe";
	DIRECTION_TYPE m_eDirection_2 = MSG_DIRECTION_MQTOPIPE;
	std::list<ULONG> m_lstFiltered_2;
	int m_iLstFilteredSize_2 = 0;
	std::string m_mapToType_2 = "";
	std::string m_MQName_2 = "legacy.status";
	m_szHttp = "tcp:";
    std::string m_MQUrl_2 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_2 = 60;
	ULONG m_ulRecordSize_2 = 432;
	MSGTYPE m_eSrcType_2 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_2 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_2 = true;

	//mapping 3
	std::string m_mappingName_3 = "1_spectrum_mq_to_pipe";
	DIRECTION_TYPE m_eDirection_3 = MSG_DIRECTION_MQTOPIPE;
	std::list<ULONG> m_lstFiltered_3;
	int m_iLstFilteredSize_3 = 0;
	std::string m_mapToType_3 = "";
	std::string m_MQName_3 = "legacy.spectrum";
	m_szHttp = "tcp:";
    std::string m_MQUrl_3 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_3 = 24;
	ULONG m_ulRecordSize_3 = 2114;
	MSGTYPE m_eSrcType_3 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_3 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_3 = true;

	//mapping 4
	std::string m_mappingName_4 = "1_sarrext_mq_to_pipe";
	DIRECTION_TYPE m_eDirection_4 = MSG_DIRECTION_MQTOPIPE;
	std::list<ULONG> m_lstFiltered_4;
	int m_iLstFilteredSize_4 = 0;
	std::string m_mapToType_4 = "";
	std::string m_MQName_4 = "legacy.sarrext";
	m_szHttp = "tcp:";
    std::string m_MQUrl_4 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_4 = 110;
	ULONG m_ulRecordSize_4 = 17116;
	MSGTYPE m_eSrcType_4 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_4 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_4 = true;

	//mapping 5
	std::string m_mappingName_5 = "1_spcalib_mq_to_pipe";
	DIRECTION_TYPE m_eDirection_5 = MSG_DIRECTION_MQTOPIPE;
	std::list<ULONG> m_lstFiltered_5;
	int m_iLstFilteredSize_5 = 0;
	std::string m_mapToType_5 = "";
	std::string m_MQName_5 = "legacy.spcalib406";
	m_szHttp = "tcp:";
    std::string m_MQUrl_5 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_5 = 35;
	ULONG m_ulRecordSize_5 = 144;
	MSGTYPE m_eSrcType_5 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_5 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_5 = true;

	if( bridgeConfigResult )
	{
        CPPUNIT_ASSERT_EQUAL( m_subsystem_id, bridgeConfigResult->GetBridgeMappingListID() );

		list<PipeMQAdaptorConfig> pipeMQAdaptorConfigList = bridgeConfigResult->GetPipeMQAdaptorConfigs();
		CPPUNIT_ASSERT_EQUAL( m_iPipeMQMappingSize, (int)pipeMQAdaptorConfigList.size() );

		CPPUNIT_ASSERT_EQUAL( m_mappingName_1, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_1, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_1, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_1, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_1, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_1, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_1, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_1, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_1, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_1, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_1, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		CPPUNIT_ASSERT_EQUAL( m_mappingName_2, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_2, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_2, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_2, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_2, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_2, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_2, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_2, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_2, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_2, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_2, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		CPPUNIT_ASSERT_EQUAL( m_mappingName_3, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_3, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_3, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_3, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_3, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_3, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_3, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_3, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_3, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_3, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_3, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		CPPUNIT_ASSERT_EQUAL( m_mappingName_4, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_4, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_4, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_4, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_4, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_4, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_4, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_4, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_4, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_4, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_4, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		CPPUNIT_ASSERT_EQUAL( m_mappingName_5, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_5, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_5, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_5, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_5, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_5, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_5, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_5, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_5, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_5, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_5, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		delete bridgeConfigResult;
		bridgeConfigResult = NULL;
	}
}

/*******************************************************************
Test PipeMQBridge - test_pipemqmapping_sp
********************************************************************/
void 
PipeMQBridgeClientCPPTest::test_pipemqmapping_sp()
{
	EMS_RESULT hr = EMS_OK;

	//PipeMQMappingClient pipeMQClient( "localhost", 65001 );
	PipeMQMappingClient pipeMQClient;

	//getByBridgeMappingId
    BridgeConfig* bridgeConfigResult = pipeMQClient.getByBridgeMappingId("2");
	bool bResNotNull = bridgeConfigResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

    std::string m_subsystem_id = "2";
	int m_iPipeMQMappingSize = 5;

	std::string m_szHttp = "tcp:";

	//mapping 1
	std::string m_mappingName_1 = "2_spectrum_pipe_to_mq";
	DIRECTION_TYPE m_eDirection_1 = MSG_DIRECTION_PIPETOMQ;
	std::list<ULONG> m_lstFiltered_1;
	int m_iLstFilteredSize_1 = 0;
	std::string m_mapToType_1 = "";
	std::string m_MQName_1 = "legacy.spectrum";
    std::string m_MQUrl_1 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_1 = 24;
	ULONG m_ulRecordSize_1 = 2114;
	MSGTYPE m_eSrcType_1 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_1 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_1 = true;

	//mapping 2
	std::string m_mappingName_2 = "2_logs_pipe_to_mq";
	DIRECTION_TYPE m_eDirection_2 = MSG_DIRECTION_PIPETOMQ;
	std::list<ULONG> m_lstFiltered_2;
	int m_iLstFilteredSize_2 = 0;
	std::string m_mapToType_2 = "";
	std::string m_MQName_2 = "legacy.logs";
	m_szHttp = "tcp:";
    std::string m_MQUrl_2 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_2 = 3;
	ULONG m_ulRecordSize_2 = 278;
	MSGTYPE m_eSrcType_2 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_2 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_2 = true;

	//mapping 3
	std::string m_mappingName_3 = "2_status_pipe_to_mq";
	DIRECTION_TYPE m_eDirection_3 = MSG_DIRECTION_PIPETOMQ;
	std::list<ULONG> m_lstFiltered_3;
	int m_iLstFilteredSize_3 = 0;
	std::string m_mapToType_3 = "";
	std::string m_MQName_3 = "legacy.status";
	m_szHttp = "tcp:";
    std::string m_MQUrl_3 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_3 = 60;
	ULONG m_ulRecordSize_3 = 432;
	MSGTYPE m_eSrcType_3 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_3 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_3 = true;

	//mapping 4
	std::string m_mappingName_4 = "2_sarrext_pipe_to_mq";
	DIRECTION_TYPE m_eDirection_4 = MSG_DIRECTION_PIPETOMQ;
	std::list<ULONG> m_lstFiltered_4;
	ULONG id = 2;
	m_lstFiltered_4.insert(m_lstFiltered_4.end(), id);
	int m_iLstFilteredSize_4 = 1;
	std::string m_mapToType_4 = "";
	std::string m_MQName_4 = "legacy.sarrext";
	m_szHttp = "tcp:";
    std::string m_MQUrl_4 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_4 = 110;
	ULONG m_ulRecordSize_4 = 17116;
	MSGTYPE m_eSrcType_4 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_4 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_4 = true;

	//mapping 5
	std::string m_mappingName_5 = "2_spcalib_pipe_to_mq";
	DIRECTION_TYPE m_eDirection_5 = MSG_DIRECTION_PIPETOMQ;
	std::list<ULONG> m_lstFiltered_5;
	int m_iLstFilteredSize_5 = 0;
	std::string m_mapToType_5 = "";
	std::string m_MQName_5 = "legacy.spcalib406";
	m_szHttp = "tcp:";
    std::string m_MQUrl_5 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_5 = 35;
	ULONG m_ulRecordSize_5 = 144;
	MSGTYPE m_eSrcType_5 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_5 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_5 = true;

	if( bridgeConfigResult )
	{
        CPPUNIT_ASSERT_EQUAL( m_subsystem_id, bridgeConfigResult->GetBridgeMappingListID() );

		list<PipeMQAdaptorConfig> pipeMQAdaptorConfigList = bridgeConfigResult->GetPipeMQAdaptorConfigs();
		CPPUNIT_ASSERT_EQUAL( m_iPipeMQMappingSize, (int)pipeMQAdaptorConfigList.size() );

		CPPUNIT_ASSERT_EQUAL( m_mappingName_1, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_1, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_1, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_1, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_1, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_1, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_1, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_1, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_1, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_1, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_1, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		CPPUNIT_ASSERT_EQUAL( m_mappingName_2, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_2, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_2, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_2, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_2, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_2, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_2, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_2, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_2, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_2, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_2, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		CPPUNIT_ASSERT_EQUAL( m_mappingName_3, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_3, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_3, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_3, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_3, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_3, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_3, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_3, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_3, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_3, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_3, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		CPPUNIT_ASSERT_EQUAL( m_mappingName_4, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_4, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_4, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_4, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_4, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_4, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_4, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_4, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_4, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_4, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_4, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		CPPUNIT_ASSERT_EQUAL( m_mappingName_5, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_5, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_5, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_5, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_5, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_5, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_5, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_5, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_5, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_5, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_5, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		delete bridgeConfigResult;
		bridgeConfigResult = NULL;
	}
}

/*******************************************************************
Test PipeMQBridge - test_pipemqmapping_fp
********************************************************************/
void 
PipeMQBridgeClientCPPTest::test_pipemqmapping_fp()
{
	EMS_RESULT hr = EMS_OK;

	//PipeMQMappingClient pipeMQClient( "localhost", 65001 );
	PipeMQMappingClient pipeMQClient;

	//getByBridgeMappingId
    BridgeConfig* bridgeConfigResult = pipeMQClient.getByBridgeMappingId("3");
	bool bResNotNull = bridgeConfigResult;
	CPPUNIT_ASSERT_EQUAL( true, bResNotNull );

    std::string m_subsystem_id = "3";
	int m_iPipeMQMappingSize = 2;

	std::string m_szHttp = "tcp:";

	//mapping 1
	std::string m_mappingName_1 = "3_logs_pipe_to_mq";
	DIRECTION_TYPE m_eDirection_1 = MSG_DIRECTION_PIPETOMQ;
	std::list<ULONG> m_lstFiltered_1;
	int m_iLstFilteredSize_1 = 0;
	std::string m_mapToType_1 = "";
	std::string m_MQName_1 = "legacy.logs";
    std::string m_MQUrl_1 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_1 = 3;
	ULONG m_ulRecordSize_1 = 278;
	MSGTYPE m_eSrcType_1 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_1 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_1 = true;

	//mapping 2
	std::string m_mappingName_2 = "3_status_pipe_to_mq";
	DIRECTION_TYPE m_eDirection_2 = MSG_DIRECTION_PIPETOMQ;
	std::list<ULONG> m_lstFiltered_2;
	int m_iLstFilteredSize_2 = 0;
	std::string m_mapToType_2 = "";
	std::string m_MQName_2 = "legacy.status";
	m_szHttp = "tcp:";
    std::string m_MQUrl_2 = m_szHttp.append("//1.1.1.49:61616?wireFormat=openwire");
	BYTE m_cPipeChannel_2 = 60;
	ULONG m_ulRecordSize_2 = 432;
	MSGTYPE m_eSrcType_2 = MSG_TYPE_BINARY; //binary
	MSGTYPE m_eDestType_2 = MSG_TYPE_BINARY; //binary
	bool m_bPersistent_2 = true;

	if( bridgeConfigResult )
	{
        CPPUNIT_ASSERT_EQUAL( m_subsystem_id, bridgeConfigResult->GetBridgeMappingListID() );

		list<PipeMQAdaptorConfig> pipeMQAdaptorConfigList = bridgeConfigResult->GetPipeMQAdaptorConfigs();
		CPPUNIT_ASSERT_EQUAL( m_iPipeMQMappingSize, (int)pipeMQAdaptorConfigList.size() );

		CPPUNIT_ASSERT_EQUAL( m_mappingName_1, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_1, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_1, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_1, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_1, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_1, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_1, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_1, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_1, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_1, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_1, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		CPPUNIT_ASSERT_EQUAL( m_mappingName_2, pipeMQAdaptorConfigList.front().GetName() );
		CPPUNIT_ASSERT_EQUAL( m_eDirection_2, pipeMQAdaptorConfigList.front().GetDirection() );
		CPPUNIT_ASSERT_EQUAL( m_iLstFilteredSize_2, (int)pipeMQAdaptorConfigList.front().GetFilteredSubSystems().size() );
		CPPUNIT_ASSERT_EQUAL( m_mapToType_2, pipeMQAdaptorConfigList.front().GetMapToType() );
		CPPUNIT_ASSERT_EQUAL( m_MQName_2, pipeMQAdaptorConfigList.front().GetMQName() );
		CPPUNIT_ASSERT_EQUAL( m_MQUrl_2, pipeMQAdaptorConfigList.front().GetMQUrl() );
		CPPUNIT_ASSERT_EQUAL( m_cPipeChannel_2, pipeMQAdaptorConfigList.front().GetPipeChannel() );
		CPPUNIT_ASSERT_EQUAL( m_ulRecordSize_2, pipeMQAdaptorConfigList.front().GetRecordSize() );
        CPPUNIT_ASSERT_EQUAL( m_eSrcType_2, pipeMQAdaptorConfigList.front().GetSrcType() );
		CPPUNIT_ASSERT_EQUAL( m_eDestType_2, pipeMQAdaptorConfigList.front().GetDestType() );
		CPPUNIT_ASSERT_EQUAL( m_bPersistent_2, pipeMQAdaptorConfigList.front().IsPersistent() );
		pipeMQAdaptorConfigList.pop_front();

		delete bridgeConfigResult;
		bridgeConfigResult = NULL;
	}
}