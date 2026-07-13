/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of Honeywell International, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "pipemqmappingclient.h"
#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "pipemqbridgeconfigmapper.h"
#include "configClientURL.h"
#include <memory>

PipeMQMappingClient::PipeMQMappingClient() : MEOConfigClient()
{
}

PipeMQMappingClient::PipeMQMappingClient( const std::string& hostName, const int ciPortNum ) : MEOConfigClient( hostName, ciPortNum )
{
}

PipeMQMappingClient::PipeMQMappingClient( const PipeMQMappingClient& x ) : MEOConfigClient( x )
{
}

PipeMQMappingClient::~PipeMQMappingClient()
{
}

list<BridgeConfig*>
PipeMQMappingClient::getAllBridgeMappings()
{
	// Read in the configuration and build the adaptors.
	list<BridgeConfig*> configList;
	auto_ptr<meoconfig::bridge_mappings> ret(NULL);

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszBridgesUrl;

	std::string mappingsString = DoGetRequest( url, paramList );

	if( !mappingsString.empty() )
	{
		try
		{
			std::istringstream istr (mappingsString);
			auto_ptr<meoconfig::bridge_mappings> allMappings(meoconfig::bridge_mappings_ (istr, xml_schema::flags::dont_validate));

			ret = allMappings;
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(PIPEMQCLIENT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( PIPEMQCLIENT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(PIPEMQCLIENT_GENERAL_FAILURE, param);
		}

		configList = PipeMQBridgeConfigMapper::Map( ret );
	}

	return configList;
}

BridgeConfig*
PipeMQMappingClient::getByBridgeMappingId( const string& id )
{
	BridgeConfig* pRet = NULL;
	auto_ptr<meoconfig::mapping_list> ret(NULL);

	std::map<string,string> paramList;
	std::string url = ms_cszBridgeUrl;
	url += id;

	std::string mappingString = DoGetRequest( url, paramList );

	if( !mappingString.empty() )
	{
		try
		{
			std::istringstream istr (mappingString);
			auto_ptr<meoconfig::bridge_mappings> allMappings(meoconfig::bridge_mappings_ (istr, xml_schema::flags::dont_validate));
			
			meoconfig::bridge_mappings::mapping_list_sequence seq = allMappings->mapping_list();

			if( !seq.empty() )
			{
				auto_ptr<meoconfig::mapping_list> temp( new meoconfig::mapping_list(seq.at(0)) );

				ret = temp;
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(PIPEMQCLIENT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( PIPEMQCLIENT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(PIPEMQCLIENT_GENERAL_FAILURE, param);
		}

		if( ret.get() )
		{
			pRet = PipeMQBridgeConfigMapper::MapBridge( ret );
		}
		
	}

	return pRet;
}

void 
PipeMQMappingClient::ClearBridgeConfigList( list<BridgeConfig*>& lstBridgeConfig )
{
	BridgeConfig* pBridgeConfig = NULL;
	while( !lstBridgeConfig.empty() )
	{
		pBridgeConfig = lstBridgeConfig.front();
		delete pBridgeConfig;
		pBridgeConfig = NULL;
		lstBridgeConfig.pop_front();
	}
}

void
PipeMQMappingClient::ClearPipeMQAdaptorConfigList( list<PipeMQAdaptorConfig*>& lstPipeMQAdaptorCConfig )
{
	PipeMQAdaptorConfig* pPipeMQAdaptorConfig = NULL;
	while( !lstPipeMQAdaptorCConfig.empty() )
	{
		pPipeMQAdaptorConfig = lstPipeMQAdaptorCConfig.front();
		delete pPipeMQAdaptorConfig;
		pPipeMQAdaptorConfig = NULL;
		lstPipeMQAdaptorCConfig.pop_front();
	}
}