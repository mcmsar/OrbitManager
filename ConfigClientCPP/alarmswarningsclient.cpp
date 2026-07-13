/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of Honeywell International, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "meomodel.h"
#include "alarmswarningsclient.h"
#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "AlarmsWarningsMapper.h"
#include "configClientURL.h"
#include <memory>

EMSAlarmsWarningsClient::EMSAlarmsWarningsClient(): MEOConfigClient()
{
}

EMSAlarmsWarningsClient::EMSAlarmsWarningsClient( const string& hostName, const int ciPortNum ) : MEOConfigClient( hostName, ciPortNum )
{
}

EMSAlarmsWarningsClient::EMSAlarmsWarningsClient( const EMSAlarmsWarningsClient& x ) : MEOConfigClient( x )
{
}

EMSAlarmsWarningsClient::~EMSAlarmsWarningsClient()
{
}


map<string,KeyValueItem>
EMSAlarmsWarningsClient::getAllAlarms()
{
	map<string,KeyValueItem> oRet;

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszAlarms;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::alarms> Alarms(meoconfig::alarms_ (istr, xml_schema::flags::dont_validate));
			oRet = EMSAlarmsWarningsMapper::Map(Alarms);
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
	}

	return oRet;
}

double
EMSAlarmsWarningsClient::getAlarmValueById( const string& id )
{
	double dRet = 0.0;

	map<string,KeyValueItem> mapAlarms = getAllAlarms();

	std::map<string,KeyValueItem>::iterator itFind = mapAlarms.find( id );

	if( itFind != mapAlarms.end()  )
	{
		dRet = (itFind->second).GetValue();
	}

	return dRet;
}


map<string,KeyValueItem>
EMSAlarmsWarningsClient::getAllWarnings()
{
	map<string,KeyValueItem> oRet;

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszWarnings;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::warnings> Warnings(meoconfig::warnings_ (istr, xml_schema::flags::dont_validate));
			oRet = EMSAlarmsWarningsMapper::Map(Warnings);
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
	}

	return oRet;
}

double
EMSAlarmsWarningsClient::getWarningValueById( const string& id )
{
	double dRet = 0.0;

	map<string,KeyValueItem> mapWarnings = getAllWarnings();

	std::map<string,KeyValueItem>::iterator itFind = mapWarnings.find( id );

	if( itFind != mapWarnings.end()  )
	{
		dRet = (itFind->second).GetValue();
	}

	return dRet;
}
