/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/
#include "pipemqadaptorconfig.h"

PipeMQAdaptorConfig::PipeMQAdaptorConfig() : m_bPersistent(false),m_cPipeChannel(0), m_ulRecordSize(0), 
											m_eSrcType(MSG_TYPE_UNKNOWN), m_eDestType(MSG_TYPE_UNKNOWN),
											m_eDirection( MSG_DIRECTION_UNKNOWN ), m_ulNbRecords(1),
											m_ulTimeInterval(0)
{
}

PipeMQAdaptorConfig::PipeMQAdaptorConfig( const PipeMQAdaptorConfig& x ) : m_mappingName(x.m_mappingName),
																	m_eDirection(x.m_eDirection),
																	m_lstFiltered(x.m_lstFiltered),
                                                                    m_MapToType(x.m_MapToType),
																	m_MQName(x.m_MQName),
																	m_MQUrl(x.m_MQUrl),
																	m_cPipeChannel(x.m_cPipeChannel),
																	m_ulRecordSize(x.m_ulRecordSize),
																	m_eSrcType(x.m_eSrcType),
																	m_eDestType(x.m_eDestType),
																	m_bPersistent(x.m_bPersistent),
																	m_ulNbRecords(x.m_ulNbRecords),
																	m_ulTimeInterval(x.m_ulTimeInterval)
{
}

PipeMQAdaptorConfig::~PipeMQAdaptorConfig()
{
}

BridgeConfig::BridgeConfig()
{
}

BridgeConfig::BridgeConfig( const BridgeConfig& x ) : m_BridgeMappingListID(x.m_BridgeMappingListID),
	                                                m_lstPipeMQAdaptorConfig(x.m_lstPipeMQAdaptorConfig)
{
}

BridgeConfig::~BridgeConfig()
{
}