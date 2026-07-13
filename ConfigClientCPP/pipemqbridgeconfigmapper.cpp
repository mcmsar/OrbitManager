/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
*
********************************************************************************/

#include "meomodel.h"
#include "pipemqbridgeconfigmapper.h"

/*CEMSPointerList<PipeMQAdaptorConfig> 
//PipeMQBridgeConfigMapper::Map( const meoconfig::bridge_mappings* pMappings )
//{
//	CEMSPointerList<PipeMQAdaptorConfig> ret;
//
//	if( pMappings )
//	{
//
//		meoconfig::bridge_mappings::mapping_sequence seqMapping = pMappings->mapping();
//
//		seqMapping.begin();
//		int iNumMappings =  seqMapping.size();
//		int iMappingsConfigured = 0;
//
//		PipeMQAdaptorConfig* pConfig = NULL;
//
//		try
//		{
//
//			for( int i = 0; i < iNumMappings; i++ )
//			{
//				meoconfig::mapping mapping = seqMapping.at(i);
//
//				pConfig = Map( mapping );
//
//				ret.Add( pConfig );
//
//				pConfig->Release();
//				pConfig = NULL;
//			}
//		}
//		catch( ... )
//		{
//			if( pConfig )
//			{
//				pConfig->Release();
//				pConfig = NULL;
//			}
//
//			throw;
//		}
//	}
//
//	return ret;
//}*/

list<PipeMQAdaptorConfig*>
PipeMQBridgeConfigMapper::Map( const auto_ptr<meoconfig::mapping_list> pMappingLists)
{
	list<PipeMQAdaptorConfig*> lstPipeMQAdaptorConfigList;
	meoconfig::mapping_list* mappingLists = pMappingLists.get();

	PipeMQAdaptorConfig* pMapping = NULL;

	if( mappingLists )
	{
		try
		{
			meoconfig::mapping_list::mapping_sequence seqMap = mappingLists->mapping();
		    seqMap.begin();

			int iMapSize = seqMap.size();

			for( int i = 0; i < iMapSize; i++ )
			{
				auto_ptr<meoconfig::mapping> PipeMQAdaptorConfig( new meoconfig::mapping(seqMap.at(i)) );
				pMapping = Map( PipeMQAdaptorConfig  );
				lstPipeMQAdaptorConfigList.push_back( pMapping );
				pMapping = NULL;
			}
		}
		catch ( ... )
		{
			if( pMapping )
			{
				delete pMapping;
				pMapping = NULL;
			}

			while( !lstPipeMQAdaptorConfigList.empty() )
			{
				pMapping = lstPipeMQAdaptorConfigList.front();
				delete pMapping;
				pMapping = NULL;
				lstPipeMQAdaptorConfigList.pop_front();
			}
		}
	}

	return lstPipeMQAdaptorConfigList;
}

/*list<PipeMQAdaptorConfig*> 
PipeMQBridgeConfigMapper::Map( const auto_ptr<meoconfig::bridge_mappings> pMappings )
{
	list<PipeMQAdaptorConfig*> lstPipeMQAdaptorConfigList;

	meoconfig::bridge_mappings* bridgeMappings = pMappings.get();

	PipeMQAdaptorConfig* pMapping = NULL;

	if( bridgeMappings )
	{
		try
		{
			meoconfig::bridge_mappings::mapping_sequence seqMap = bridgeMappings->mapping();
			seqMap.begin();

			int iMapSize = seqMap.size();

			for( int i = 0; i < iMapSize; i++ )
			{
				auto_ptr<meoconfig::mapping> PipeMQAdaptorConfig( new meoconfig::mapping(seqMap.at(i)) );
				pMapping = Map( PipeMQAdaptorConfig  );
				lstPipeMQAdaptorConfigList.push_back( pMapping );
				pMapping = NULL;
			}
		}
		catch ( ... )
		{
			if( pMapping )
			{
				delete pMapping;
				pMapping = NULL;
			}

			while( !lstPipeMQAdaptorConfigList.empty() )
			{
				pMapping = lstPipeMQAdaptorConfigList.front();
				delete pMapping;
				pMapping = NULL;
				lstPipeMQAdaptorConfigList.pop_front();
			}
		}
	}

	return lstPipeMQAdaptorConfigList;
}*/

//PipeMQAdaptorConfig* 
//PipeMQBridgeConfigMapper::Map( const auto_ptr<meoconfig::mapping> mapping )
//{
//	PipeMQAdaptorConfig* pRet = NULL;
//	if( mapping.get() )
//	{
//		pRet = new PipeMQAdaptorConfig;
//
//		pRet->SetDestType( Map( mapping.get()->type_dest() ) );
//		pRet->SetLocalSubsysId( mapping.get()->subsystem_id() );
//	
//		if( mapping.get()->map_to_type().present() )
//			pRet->SetMapToType( mapping.get()->map_to_type().get() );
//
//		pRet->SetMQName( mapping.get()->mq_name() );
//		pRet->SetMQUrl( mapping.get()->mq_url() );
//		pRet->SetPersistent( mapping.get()->persistent_delivery() );
//		pRet->SetPipeChannel( mapping.get()->pipe_channel() );
//		pRet->SetRecordSize( mapping.get()->record_size() );
//		pRet->SetSrcType( Map( mapping.get()->type_src() ) );
//		pRet->SetDirection( Map( mapping.get()->direction() ) );
//
//		if( mapping.get()->filter_subsystems().present() )
//			pRet->SetFilteredSubsystems( Map( mapping.get()->filter_subsystems().get() ) );
//		pRet->SetName( mapping.get()->name() );
//	}
//	return pRet;
//}

PipeMQAdaptorConfig* 
PipeMQBridgeConfigMapper::Map( const auto_ptr<meoconfig::mapping> pMapping )
{
	PipeMQAdaptorConfig* pRet = NULL;

	if( pMapping.get() )
	{
		pRet = new PipeMQAdaptorConfig;

		pRet->SetDestType( MapMsgType( pMapping.get()->type_dest() ) );

		/*if( pMapping.get()->map_to_type().present() )
			pRet->SetMapToType( pMapping.get()->map_to_type().get() );*/
        pRet->SetMapToType( pMapping.get()->map_to_type() );

		pRet->SetMQName( pMapping.get()->mq_name() );
		pRet->SetMQUrl( pMapping.get()->mq_url() );
		pRet->SetPersistent( pMapping.get()->persistent_delivery() );
		pRet->SetPipeChannel( pMapping.get()->pipe_channel() );
		pRet->SetRecordSize( pMapping.get()->record_size() );
		pRet->SetSrcType( MapMsgType( pMapping.get()->type_src() ) );
		pRet->SetDirection( MapDirectionType( pMapping.get()->direction() ) );

		//if( pMapping.get()->filter_subsystems().present() )
		//	pRet->SetFilteredSubsystems( MapList( pMapping.get()->filter_subsystems().get() ) );
		pRet->SetFilteredSubsystems( MapList( pMapping.get()->filter_subsystems() ) );

		pRet->SetName( pMapping.get()->name() );

		pRet->SetNbRecords( pMapping.get()->nb_records() );
		pRet->SetTimeInterval( pMapping.get()->time_interval() );
	}

	return pRet;
}

MSGTYPE 
PipeMQBridgeConfigMapper::MapMsgType( const meoconfig::mapping::type_dest_type& type )
{
	MSGTYPE ret = MSG_TYPE_UNKNOWN;

	if( type == meoconfig::msg_type::text )
	{
		ret = MSG_TYPE_TEXT;
	}
	else if( type == meoconfig::msg_type::binary )
	{
		ret = MSG_TYPE_BINARY;
	}

	return ret;
}

DIRECTION_TYPE 
PipeMQBridgeConfigMapper::MapDirectionType( const meoconfig::mapping::direction_type& type )
{
	DIRECTION_TYPE ret = MSG_DIRECTION_UNKNOWN;

	switch( type )
	{
		case meoconfig::direction_type::mq_to_pipe:
			ret = MSG_DIRECTION_MQTOPIPE;
			break;
		case meoconfig::direction_type::pipe_to_mq:
			ret = MSG_DIRECTION_PIPETOMQ;
			break;
	}

	return ret;
}

std::list<ULONG> 
PipeMQBridgeConfigMapper::MapList( const meoconfig::mapping::filter_subsystems_type& type )
{
	std::list<ULONG> ret;

	for( int i = 0; i < type.size(); i++ )
	{
		ret.push_back( type.at(i) );
	}

	return ret;
}

//std::list<ULONG>
//PipeMQBridgeConfigMapper::MapList( const auto_ptr<meoconfig::mapping::filter_subsystems_type> pMappingtype )
//{
	/*std::list<ULONG> ret;

	for( int i = 0; i < type.size(); i++ )
	{
		ret.push_back( type.at(i) );
	}*/

//	list<ULONG> ret;
//
//	meoconfig::mapping::filter_subsystems_type* subSystemsTypeMappings = pMappingtype.get();
//
//	if( subSystemsTypeMappings )
//	{
//		for (int i =0; i < subSystemsTypeMappings->size(); i++)
//		{
//			ret.push_back( subSystemsTypeMappings->at(i) );
//		}
//		pMappingtype.get()->size();
//	}
//	return ret;
//}

list<BridgeConfig*>
PipeMQBridgeConfigMapper::Map( const auto_ptr<meoconfig::bridge_mappings> pBridgeMappings )
{
	list<BridgeConfig*> lstBridgeConfigList;
	meoconfig::bridge_mappings* mappingLists = pBridgeMappings.get();

	BridgeConfig* pBridgeMapping = NULL;

    if( mappingLists )
	{
		try
		{
			meoconfig::bridge_mappings::mapping_list_sequence seqBridgeMap = mappingLists->mapping_list();

		    seqBridgeMap.begin();

			int iBridgeMapSize = seqBridgeMap.size();

			for( int i = 0; i < iBridgeMapSize; i++ )
			{
				auto_ptr<meoconfig::mapping_list> BridgeConfig( new meoconfig::mapping_list(seqBridgeMap.at(i)) );
				pBridgeMapping = MapBridge( BridgeConfig );
				lstBridgeConfigList.push_back( pBridgeMapping );
				pBridgeMapping = NULL;
			}
		}
		catch ( ... )
		{
			if( pBridgeMapping )
			{
				delete pBridgeMapping;
				pBridgeMapping = NULL;
			}

			while( !lstBridgeConfigList.empty() )
			{
				pBridgeMapping = lstBridgeConfigList.front();
				delete pBridgeMapping;
				pBridgeMapping = NULL;
				lstBridgeConfigList.pop_front();
			}
		}
	}

	return lstBridgeConfigList;
}

BridgeConfig*
PipeMQBridgeConfigMapper::MapBridge( const auto_ptr<meoconfig::mapping_list> pMappingList )
{
	BridgeConfig* pRet = NULL;

	if( pMappingList.get() )
	{
		pRet = new BridgeConfig();

		pRet->SetBridgeMappingListID( pMappingList.get()->id() );

		meoconfig::mapping_list::mapping_sequence pqSeq = pMappingList.get()->mapping();
		if( pqSeq.size() > 0 )
		{
			list<PipeMQAdaptorConfig> lstPipeMQAdaptorConfigs;
			for( int i = 0; i < pqSeq.size(); i++ )
			{
				meoconfig::mapping_list::mapping_type pipeMQAdaptorConfig = pqSeq.at(i);
				PipeMQAdaptorConfig oConfig;
				oConfig.SetDestType( MapMsgType(pqSeq.at(i).type_dest()) );
				oConfig.SetDirection( MapDirectionType(pqSeq.at(i).direction()) );
				oConfig.SetFilteredSubsystems( MapList(pqSeq.at(i).filter_subsystems()) );
				oConfig.SetMapToType( pqSeq.at(i).map_to_type() );
				oConfig.SetMQName( pqSeq.at(i).mq_name() );
				oConfig.SetMQUrl( pqSeq.at(i).mq_url() );
				oConfig.SetName( pqSeq.at(i).name() );
				oConfig.SetPersistent( pqSeq.at(i).persistent_delivery() );
				oConfig.SetPipeChannel( pqSeq.at(i).pipe_channel() );
				oConfig.SetRecordSize( pqSeq.at(i).record_size() );
				oConfig.SetSrcType( MapMsgType(pqSeq.at(i).type_src()) );
				oConfig.SetNbRecords( pqSeq.at(i).nb_records() );
				oConfig.SetTimeInterval( pqSeq.at(i).time_interval() );

				lstPipeMQAdaptorConfigs.push_back(oConfig);
			}
			pRet->SetPipeMQAdaptorConfigs(lstPipeMQAdaptorConfigs);
		}
	}

	return pRet;
}
