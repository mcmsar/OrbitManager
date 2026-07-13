/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of Honeywell International, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "meomodel.h"
#include "beaconclient.h"
#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "BcnInfoMapper.h"
#include "configClientURL.h"
#include <memory>

BeaconClient::BeaconClient(): MEOConfigClient()
{
}

BeaconClient::BeaconClient( const string& hostName, const int ciPortNum ) : MEOConfigClient( hostName, ciPortNum )
{
}

BeaconClient::BeaconClient( const BeaconClient& x ) : MEOConfigClient( x )
{
}

BeaconClient::~BeaconClient()
{
}


BeaconConfig*
BeaconClient::getById( const string& id )
{
	BeaconConfig* pRet = NULL;
	auto_ptr<meoconfig::bea> ret(NULL);

	map<string,string> paramList;
	std::string url = ms_cszBeaUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::beas> Bcns(meoconfig::beas_ (istr, xml_schema::flags::dont_validate));
	
			meoconfig::beas::bea_sequence seq = Bcns->bea();

			if( !seq.empty() )
			{
				auto_ptr<meoconfig::bea> temp( new meoconfig::bea(seq.at(0)) );

				ret = temp;
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(BEACLIENT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( BEACLIENT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(BEACLIENT_GENERAL_FAILURE, param);
		}

		pRet = EMSBeaconInfoMapper::Map(ret);
	}

	return pRet;

}

list<BeaconConfig*>
BeaconClient::getAll()
{
	list<BeaconConfig*> oRet;
	auto_ptr<meoconfig::beas> ret(NULL);

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszBeasUrl;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			std::istringstream istr (resultString);
			auto_ptr<meoconfig::beas> all(meoconfig::beas_ (istr, xml_schema::flags::dont_validate));

			ret = all;
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(BEACLIENT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( BEACLIENT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(BEACLIENT_GENERAL_FAILURE, param);
		}

		oRet = EMSBeaconInfoMapper::Map(ret);
	}

	return oRet;
}

void
BeaconClient::ClearBeaconConfigList( list<BeaconConfig*>& lstBeaconConfig )
{
	BeaconConfig* pBeaconConfig = NULL;
	while( !lstBeaconConfig.empty() )
	{
		pBeaconConfig = lstBeaconConfig.front();
		delete pBeaconConfig;
		pBeaconConfig = NULL;
		lstBeaconConfig.pop_front();
	}
}
