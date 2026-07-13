/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of Honeywell International, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/

#ifndef __PIPEMQBRIDGE_CONFIG_MAPPER_H__
#define __PIPEMQBRIDGE_CONFIG_MAPPER_H__

#include "meomodel.h"
#include "pipemqmappingclient.h"
#include <list>

using namespace std;

class PipeMQBridgeConfigMapper
{
	public:
		~PipeMQBridgeConfigMapper();
		
		static list<PipeMQAdaptorConfig*> Map( const auto_ptr<meoconfig::mapping_list> pMappingLists );
		//static list<PipeMQAdaptorConfig*> Map( const auto_ptr<meoconfig::bridge_mappings> pMappings );
		static PipeMQAdaptorConfig* Map( const auto_ptr<meoconfig::mapping> pMapping );
		static MSGTYPE MapMsgType( const meoconfig::mapping::type_dest_type& type );
		static DIRECTION_TYPE MapDirectionType( const meoconfig::mapping::direction_type& type  );
		static list<ULONG> MapList( const meoconfig::mapping::filter_subsystems_type& type );

		static list<BridgeConfig*> Map( const auto_ptr<meoconfig::bridge_mappings> pBridgeMappings );
		static BridgeConfig* MapBridge( const auto_ptr<meoconfig::mapping_list> pMappingList ); 

	protected:
		PipeMQBridgeConfigMapper();
};

#endif //__PIPEMQBRIDGE_CONFIG_MAPPER_H__