/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of Honeywell International, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "meomodel.h"
#include "antennaclient.h"
#include "meosysclient.h"
#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "AntInfoMapper.h"
#include "configClientURL.h"
#include <memory>

EMSAntennaClient::EMSAntennaClient(): MEOConfigClient()
{
}

EMSAntennaClient::EMSAntennaClient( const string& hostName, const int ciPortNum ) : MEOConfigClient( hostName, ciPortNum )
{
}

EMSAntennaClient::EMSAntennaClient( const EMSAntennaClient& x ) : MEOConfigClient( x )
{
}

EMSAntennaClient::~EMSAntennaClient()
{
}


EMSAntennaConfig*
EMSAntennaClient::getById( const string& id )
{
	EMSAntennaConfig* pRet = NULL;
	auto_ptr<meoconfig::antenna> ret(NULL);

	map<string,string> paramList;
	std::string url = ms_cszAntennaUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::antennas> Ants(meoconfig::antennas_ (istr, xml_schema::flags::dont_validate));
	
			meoconfig::antennas::antenna_sequence seq = Ants->antenna();

			if( !seq.empty() )
			{
				auto_ptr<meoconfig::antenna> temp( new meoconfig::antenna(seq.at(0)) );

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

		pRet = EMSAntennaInfoMapper::Map(ret);
	}

	return pRet;

}

list<EMSAntennaConfig*>
EMSAntennaClient::getAll()
{
	list<EMSAntennaConfig*> oRet;
	auto_ptr<meoconfig::antennas> ret(NULL);

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszAntennasUrl;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::antennas> Ants(meoconfig::antennas_ (istr, xml_schema::flags::dont_validate));
			ret = Ants;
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

		oRet = EMSAntennaInfoMapper::Map(ret);
	}

	return oRet;
}

void
EMSAntennaClient::ClearAntennaConfigList( list<EMSAntennaConfig*>& lstAntennaConfig )
{
	EMSAntennaConfig* pAntConfig = NULL;
	while( !lstAntennaConfig.empty() )
	{
		pAntConfig = lstAntennaConfig.front();
		delete pAntConfig;
		pAntConfig = NULL;
		lstAntennaConfig.pop_front();
	}
}

void
EMSAntennaClient::getAntContXMLConfigByFpId( const string& rszFpId, char* szXml, const unsigned long ulMaxSize )
{
	string szRet;
	MEOSystemClient oMeoSysCl;

	FPConfig* pFP = oMeoSysCl.getFPById( rszFpId );

	if( pFP )
	{
		string szAntID;
		szAntID = pFP->GetAntennaComponent();

		EMSAntennaConfig* pAntConfig = getById( szAntID );

		if( pAntConfig )
		{
			szRet = pAntConfig->GetAntControllerXMLConfig();

			if( !szRet.empty() && szRet.size() <= ulMaxSize )
			{
				sprintf( szXml, szRet.c_str() );
			}

			delete pAntConfig;
			pAntConfig = NULL;
		}

		delete pFP;
		pFP = NULL;
	}
}
