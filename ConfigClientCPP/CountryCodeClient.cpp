/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of Honeywell International, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "meomodel.h"
#include "CountryCodeClient.h"
#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "CountryCodeMapper.h"
#include "configClientURL.h"
#include <memory>

CountryCodeClient::CountryCodeClient() : MEOConfigClient()
{
}

CountryCodeClient::CountryCodeClient( const string& hostName, const int ciPortNum ) : MEOConfigClient( hostName, ciPortNum )
{
}

CountryCodeClient::CountryCodeClient( const CountryCodeClient& x ) : MEOConfigClient( x )
{
}

CountryCodeClient::~CountryCodeClient()
{
}


CountryCodeConfig*
CountryCodeClient::getById( const string& id )
{
	CountryCodeConfig* pRet = NULL;
	auto_ptr<meoconfig::ccode> ret(NULL);

	map<string,string> paramList;
	std::string url = ms_cszCCodeUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::ccodes> CCodes(meoconfig::ccodes_ (istr, xml_schema::flags::dont_validate));

			meoconfig::ccodes::ccode_sequence seq = CCodes->ccode();

			if( !seq.empty() )
			{
				auto_ptr<meoconfig::ccode> temp( new meoconfig::ccode(seq.at(0)) );

				ret = temp;
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(CCODECLIENT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( CCODECLIENT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(CCODECLIENT_GENERAL_FAILURE, param);
		}

		pRet = EMSCountryCodeMapper::Map(ret);
	}

	return pRet;

}

list<CountryCodeConfig*>
CountryCodeClient::getAll()
{
	list<CountryCodeConfig*> oRet;
	auto_ptr<meoconfig::ccodes> ret(NULL);

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszCCodesUrl;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			std::istringstream istr (resultString);
			auto_ptr<meoconfig::ccodes> all(meoconfig::ccodes_ (istr, xml_schema::flags::dont_validate));

			ret = all;
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(CCODECLIENT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( CCODECLIENT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(CCODECLIENT_GENERAL_FAILURE, param);
		}

		oRet = EMSCountryCodeMapper::Map(ret);
	}

	return oRet;
}

void
CountryCodeClient::ClearCountryCodeConfigList( list<CountryCodeConfig*>& lstCountryCodeConfig )
{
	CountryCodeConfig* pCountryCodeConfig = NULL;
	while( !lstCountryCodeConfig.empty() )
	{
		pCountryCodeConfig = lstCountryCodeConfig.front();
		delete pCountryCodeConfig;
		pCountryCodeConfig = NULL;
		lstCountryCodeConfig.pop_front();
	}
}