/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of Honeywell International, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "meomodel.h"
#include "satclient.h"
#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "SatInfoMapper.h"
#include "configClientURL.h"
#include <memory>

SatClient::SatClient() : MEOConfigClient()
{
}

SatClient::SatClient( const string& hostName, const int ciPortNum ) : MEOConfigClient( hostName, ciPortNum )
{
}

SatClient::SatClient( const SatClient& x ) : MEOConfigClient( x )
{
}

SatClient::~SatClient()
{
}

//auto_ptr<meoconfig::sat>
//SatClient::getById( const string& id )
//{
//	auto_ptr<meoconfig::sat> ret(NULL);
//
//	map<string,string> paramList;
//	std::string url = ms_cszSatUrl;
//	url += id;
//
//	std::string resultString = DoGetRequest( url, paramList );
//
//	if( !resultString.empty() )
//	{
//		try
//		{
//			istringstream istr (resultString);
//			auto_ptr<meoconfig::sats> sats(meoconfig::sats_ (istr, xml_schema::flags::dont_validate));
//	
//			meoconfig::sats::sat_sequence seq = sats->sat();
//
//			if( !seq.empty() )
//			{
//				auto_ptr<meoconfig::sat> temp( new meoconfig::sat(seq.at(0)) );
//
//				ret = temp;
//			}
//		}
//		catch( const xml_schema::parsing& e )
//		{
//			std::stringstream error;
//			error << e << endl;
//
//			CEMSLogMsgParam param;
//			param.Add( error.str().c_str() );
//			throw CEMSException(SATCLIENT_PARSE_FAILURE, param);
//
//		}
//		catch( const xml_schema::exception& e )
//		{
//			std::stringstream error;
//			error << e << endl;
//
//			CEMSLogMsgParam param;
//			param.Add( error.str().c_str() );
//			throw CEMSException( SATCLIENT_PARSE_SCHEMA_FAILURE, param);
//		}
//		catch( std::exception ex )
//		{
//			printf("\n%s.", ex.what() );
//
//			CEMSLogMsgParam param;
//			param.Add( ex.what() );
//			throw CEMSException(SATCLIENT_GENERAL_FAILURE, param);
//		}
//	}
//
//	return ret;
//
//}
//
//auto_ptr<meoconfig::sats>
//SatClient::getAll()
//{
//	auto_ptr<meoconfig::sats> ret(NULL);
//
//	std::map<std::string,std::string> paramList;
//	std::string url = ms_cszSatsUrl;
//
//	std::string resultString = DoGetRequest( url, paramList );
//
//	if( !resultString.empty() )
//	{
//		try
//		{
//			std::istringstream istr (resultString);
//			auto_ptr<meoconfig::sats> all(meoconfig::sats_ (istr, xml_schema::flags::dont_validate));
//
//			ret = all;
//		}
//		catch( const xml_schema::parsing& e )
//		{
//			std::stringstream error;
//			error << e << endl;
//
//			CEMSLogMsgParam param;
//			param.Add( error.str().c_str() );
//			throw CEMSException(SATCLIENT_PARSE_FAILURE, param);
//
//		}
//		catch( const xml_schema::exception& e )
//		{
//			std::stringstream error;
//			error << e << endl;
//
//			CEMSLogMsgParam param;
//			param.Add( error.str().c_str() );
//			throw CEMSException( SATCLIENT_PARSE_SCHEMA_FAILURE, param);
//		}
//		catch( std::exception ex )
//		{
//			printf("\n%s.", ex.what() );
//
//			CEMSLogMsgParam param;
//			param.Add( ex.what() );
//			throw CEMSException(SATCLIENT_GENERAL_FAILURE, param);
//		}
//	}
//
//	return ret;
//}
SatConfig*
SatClient::getById( const string& id )
{
	SatConfig* pRet = NULL;
	auto_ptr<meoconfig::sat> ret(NULL);

	map<string,string> paramList;
	std::string url = ms_cszSatUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::sats> sats(meoconfig::sats_ (istr, xml_schema::flags::dont_validate));
	
			meoconfig::sats::sat_sequence seq = sats->sat();

			if( !seq.empty() )
			{
				auto_ptr<meoconfig::sat> temp( new meoconfig::sat(seq.at(0)) );

				ret = temp;
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(SATCLIENT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( SATCLIENT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(SATCLIENT_GENERAL_FAILURE, param);
		}

		pRet = EMSSatInfoMapper::Map(ret);
	}

	return pRet;

}

list<SatConfig*>
SatClient::getAll()
{
	list<SatConfig*> oRet;
	auto_ptr<meoconfig::sats> ret(NULL);

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszSatsUrl;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			std::istringstream istr (resultString);
			auto_ptr<meoconfig::sats> all(meoconfig::sats_ (istr, xml_schema::flags::dont_validate));

			ret = all;
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(SATCLIENT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( SATCLIENT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(SATCLIENT_GENERAL_FAILURE, param);
		}

		oRet = EMSSatInfoMapper::Map(ret);
	}

	return oRet;
}

void
SatClient::ClearSatConfigList( list<SatConfig*>& lstSatConfig )
{
	SatConfig* pSatConfig = NULL;
	while( !lstSatConfig.empty() )
	{
		pSatConfig = lstSatConfig.front();
		delete pSatConfig;
		pSatConfig = NULL;
		lstSatConfig.pop_front();
	}
}
