/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of Honeywell International, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/
#include "meomodel.h"
#include "meosysclient.h"
#include "LogMsgParam.h"
#include "EMSEXCPT.H"
#include "configclientmsgs.h"
#include "DMInfoMapper.h"
#include "LUTInfoMapper.h"
#include "FPInfoMapper.h"
#include "SPInfoMapper.h"
#include "LPInfoMapper.h"
#include "WinServicesMapper.h"
#include "configClientURL.h"
#include <memory>


MEOSystemClient::MEOSystemClient() : MEOConfigClient()
{
}

MEOSystemClient::MEOSystemClient( const string& hostName, const int ciPortNum ) : MEOConfigClient( hostName, ciPortNum )
{
}

MEOSystemClient::MEOSystemClient( const MEOSystemClient& x ) : MEOConfigClient( x )
{
}

MEOSystemClient::~MEOSystemClient()
{
}


LUTConfig*
MEOSystemClient::getLUTById( const string& id )
{
	LUTConfig* pRet = NULL;

	map<string,string> paramList;
	std::string url = ms_cszLUTConfigUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::luts> LUTs(meoconfig::luts_(istr, xml_schema::flags::dont_validate));

			if( LUTs.get() )
			{
				meoconfig::luts::lut_sequence seq = LUTs.get()->lut();
				if( !seq.empty() )
				{
					auto_ptr<meoconfig::lut> temp( new meoconfig::lut(seq.at(0)) );

					pRet = EMSLutInfoMapper::Map( temp );
				}
			
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_LUT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_LUT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_LUT_GENERAL_FAILURE, param);
		}
	}

	return pRet;

}

list<LUTConfig*>
MEOSystemClient::getAllLUTs()
{
	list<LUTConfig*> oRet;
	auto_ptr<meoconfig::beas> ret(NULL);

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszLUTsConfigUrl;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			std::istringstream istr (resultString);
			auto_ptr<meoconfig::luts> all(meoconfig::luts_ (istr, xml_schema::flags::dont_validate));

			oRet = EMSLutInfoMapper::Map(all);
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_LUT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_LUT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_LUT_GENERAL_FAILURE, param);
		}
	}

	return oRet;
}


MEOLUTConfig*
MEOSystemClient::getMEOLUTConfig()
{
	MEOLUTConfig* pRet = NULL;

	list<LUTConfig*> oRet;

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszMEOSyssUrl;
	
	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			std::istringstream istr (resultString);
			auto_ptr<meoconfig::meo_system> all(meoconfig::meo_system_ (istr, xml_schema::flags::dont_validate));

			if( all.get() )
			{
				meoconfig::meo_system::meolut_type meolut =  all.get()->meolut();
				pRet = EMSLutInfoMapper::Map(meolut);
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_MEOLUT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_MEOLUT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_MEOLUT_GENERAL_FAILURE, param);
		}
	}

	return pRet;
}


string
MEOSystemClient::getTrackingMode( const string& meoLutCfgStr )
{
	string szRet;
	MEOLUTConfig* pMeoLutCfg = NULL;

	if( !meoLutCfgStr.empty() )
	{
		try
		{
			std::istringstream istr (meoLutCfgStr);
			auto_ptr<meoconfig::meo_system> all(meoconfig::meo_system_ (istr, xml_schema::flags::dont_validate));

			if( all.get() )
			{
				meoconfig::meo_system::meolut_type meolut =  all.get()->meolut();
				pMeoLutCfg = EMSLutInfoMapper::Map(meolut);
				if ( pMeoLutCfg )
				{
					szRet = pMeoLutCfg->GetTrackingMode();
					delete pMeoLutCfg;
					pMeoLutCfg = NULL;
				}
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_MEOLUT_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_MEOLUT_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_MEOLUT_GENERAL_FAILURE, param);
		}
	}

	return szRet;
}


EMSClocksConfig*
MEOSystemClient::getClocksConfig()
{
	EMSClocksConfig* pRet = NULL;

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszMEOSyssUrl;
	
	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			std::istringstream istr (resultString);
			auto_ptr<meoconfig::meo_system> all(meoconfig::meo_system_ (istr, xml_schema::flags::dont_validate));

			if( all.get() )
			{
				meoconfig::clocks::clock_sequence sequence = all.get()->clocks().clock();
				if( !sequence.empty() )
				{
					auto_ptr<meoconfig::clock> temp( new meoconfig::clock(sequence.at(0)) );
					pRet = EMSLutInfoMapper::Map( temp );
				}
			}
		}

		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_CLOCK_PARSE_FAILURE, param);
		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_CLOCK_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_CLOCK_GENERAL_FAILURE, param);
		}
	}

	return pRet;
}

list<EMSClocksConfig*> 
MEOSystemClient::getAllClocksConfig()
{
	EMSClocksConfig* pRet = NULL;
	list<EMSClocksConfig*> oRet;

	std::map<std::string,std::string> paramList;
	std::string url = ms_cszMEOSyssUrl;
	
	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			std::istringstream istr (resultString);
			auto_ptr<meoconfig::meo_system> all(meoconfig::meo_system_ (istr, xml_schema::flags::dont_validate));

			if( all.get() )
			{
				meoconfig::clocks::clock_sequence sequence = all.get()->clocks().clock();
				if( !sequence.empty() )
				{
					for ( int i = 0; i<sequence.size(); i++ )
					{
						auto_ptr<meoconfig::clock> temp( new meoconfig::clock(sequence.at(i)) );
						pRet = EMSLutInfoMapper::Map( temp );
						oRet.push_back(pRet);
					}
				}
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_CLOCK_PARSE_FAILURE, param);
		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_CLOCK_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_CLOCK_GENERAL_FAILURE, param);
		}
	}

	return oRet;
}

FPConfig*
MEOSystemClient::getFPById( const string& id )
{
	FPConfig* pRet = NULL;

	map<string,string> paramList;
	std::string url = ms_cszFPConfigUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::fps> fps(meoconfig::fps_(istr, xml_schema::flags::dont_validate));

			if( fps.get() )
			{
				meoconfig::fps::fp_sequence sequence = fps.get()->fp();
				if( !sequence.empty() )
				{
					auto_ptr<meoconfig::fp> temp( new meoconfig::fp(sequence.at(0)) );
					pRet = EMSFPInfoMapper::Map( temp );
				}
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_FP_CONFIG_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_FP_CONFIG_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_FP_CONFIG_GENERAL_FAILURE, param);
		}
	}

	return pRet;
}

SPConfig*
MEOSystemClient::getSPById( const string& id )
{
	SPConfig* pRet = NULL;

	map<string,string> paramList;
	std::string url = ms_cszSPConfigUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::sps> sps(meoconfig::sps_(istr, xml_schema::flags::dont_validate));

			if( sps.get() )
			{
				meoconfig::sps::sp_sequence sequence = sps.get()->sp();
				if( !sequence.empty() )
				{
					auto_ptr<meoconfig::sp> temp( new meoconfig::sp(sequence.at(0)) );
					pRet = EMSSPInfoMapper::Map( temp );
				}
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_SP_CONFIG_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_SP_CONFIG_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_SP_CONFIG_GENERAL_FAILURE, param);
		}
	}

	return pRet;
}

SPParamsConfig*
MEOSystemClient::getSPParamsById( const string& id )
{
	SPParamsConfig* pRet = NULL;

	map<string,string> paramList;
	std::string url = ms_cszSPParamConfigUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::sp_params> spParams(meoconfig::sp_params_(istr, xml_schema::flags::dont_validate));

			if( spParams.get() )
			{
				meoconfig::sp_params::sp_param_sequence sequence = spParams.get()->sp_param();
				if( !sequence.empty() )
				{
					auto_ptr<meoconfig::sp_param> temp( new meoconfig::sp_param(sequence.at(0)) );
					pRet = EMSSPInfoMapper::Map( temp );
				}
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_SP_PARAMS_CONFIG_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_SP_PARAMS_CONFIG_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_SP_PARAMS_CONFIG_GENERAL_FAILURE, param);
		}
	}

	return pRet;
}


DataManagerConfig*
MEOSystemClient::getDataManagerById( const string& id )
{
	DataManagerConfig* pRet = NULL;

	map<string,string> paramList;
	std::string url = ms_cszDMConfigUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::data_manager_configs> DMs(meoconfig::data_manager_configs_(istr, xml_schema::flags::dont_validate));

			if( DMs.get() )
			{
				meoconfig::data_manager_configs::data_manager_sequence dmSeq = DMs.get()->data_manager();
				if( !dmSeq.empty() )
				{
					auto_ptr<meoconfig::data_manager> temp( new meoconfig::data_manager(dmSeq.at(0)) );
					pRet = EMSDMInfoMapper::Map( temp );
				}
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_DM_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_DM_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_DM_GENERAL_FAILURE, param);
		}
	}

	return pRet;
}

WinServicesConfig*
MEOSystemClient::getWinServicesById( const string& id )
{
	WinServicesConfig* pRet = NULL;

	map<string,string> paramList;
	std::string url = ms_cszWinServicesConfigUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::services_configs> WinSrvs(meoconfig::services_configs_(istr, xml_schema::flags::dont_validate));

			if( WinSrvs.get() )
			{
				meoconfig::services_configs::services_sequence WinSrvcSeq = WinSrvs.get()->services();
				if( !WinSrvcSeq.empty() )
				{
					auto_ptr<meoconfig::services> temp( new meoconfig::services(WinSrvcSeq.at(0)) );
					pRet = EMSWinServicesMapper::Map( temp );
				}
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_SERVICES_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_SERVICES_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_SERVICES_GENERAL_FAILURE, param);
		}
	}

	return pRet;
}

LPConfig*
MEOSystemClient::getLPById( const string& id )
{
	LPConfig* pRet = NULL;

	map<string,string> paramList;
	std::string url = ms_cszLPConfigUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::lps> lps(meoconfig::lps_(istr, xml_schema::flags::dont_validate));

			if( lps.get() )
			{
				meoconfig::lps::lp_sequence sequence = lps.get()->lp();
				if( !sequence.empty() )
				{
					auto_ptr<meoconfig::lp> temp( new meoconfig::lp(sequence.at(0)) );
					pRet = EMSLPInfoMapper::Map( temp );
				}
			}
		}
		catch( const xml_schema::parsing& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException(MEOSYSTEMCLIENT_LP_CONFIG_PARSE_FAILURE, param);

		}
		catch( const xml_schema::exception& e )
		{
			std::stringstream error;
			error << e << endl;

			CEMSLogMsgParam param;
			param.Add( error.str().c_str() );
			throw CEMSException( MEOSYSTEMCLIENT_LP_CONFIG_PARSE_SCHEMA_FAILURE, param);
		}
		catch( std::exception ex )
		{
			printf("\n%s.", ex.what() );

			CEMSLogMsgParam param;
			param.Add( ex.what() );
			throw CEMSException(MEOSYSTEMCLIENT_LP_CONFIG_GENERAL_FAILURE, param);
		}
	}

	return pRet;
}

LPParamsConfig*
MEOSystemClient::getLPParamsById( const string& id )
{
	LPParamsConfig* pRet = NULL;

	map<string,string> paramList;
	std::string url = ms_cszLPParamConfigUrl;
	url += id;

	std::string resultString = DoGetRequest( url, paramList );

	if( !resultString.empty() )
	{
		try
		{
			istringstream istr (resultString);
			auto_ptr<meoconfig::lp_params> lpParams(meoconfig::lp_params_(istr, xml_schema::flags::dont_validate));

			if( lpParams.get() )
			{
				meoconfig::lp_params::lp_param_sequence sequence = lpParams.get()->lp_param();
				if( !sequence.empty() )
				{
					auto_ptr<meoconfig::lp_param> temp( new meoconfig::lp_param(sequence.at(0)) );
					pRet = EMSLPInfoMapper::Map( temp );
				}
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
	}

	return pRet;
}

LPParamsConfig*
MEOSystemClient::getLPParamsByLPId( const string& id )
{
	LPParamsConfig* pRet = NULL;

	LPConfig* pLPConfig = getLPById( id );
	if( pLPConfig )
	{
		std::string szParamId = pLPConfig->GetLPParams();

		pRet = getLPParamsById( szParamId );

		delete pLPConfig;
		pLPConfig = NULL;
	}

	return pRet;
}


void
MEOSystemClient::ClearLUTConfigList( list<MEOLUTConfig*>& lstLUTConfig )
{
	MEOLUTConfig* pLUTConfig = NULL;
	while( !lstLUTConfig.empty() )
	{
		pLUTConfig = lstLUTConfig.front();
		delete pLUTConfig;
		pLUTConfig = NULL;
		lstLUTConfig.pop_front();
	}
}


void 
MEOSystemClient::getCollectorOutputXMLByFpId( const string& rszFpId, char* szXml, const unsigned long ulMaxSize )
{
	if( szXml )
	{
		FPConfig* pFP = getFPById( rszFpId );

		if( pFP )
		{
			string  szRet = pFP->GetCollectorOutput();
			if( !szRet.empty() && szRet.size() <= ulMaxSize )
			{
				sprintf( szXml, szRet.c_str() );
			}
			delete pFP;
			pFP = NULL;
		}
	}
}

void
MEOSystemClient::getDCPluginsXMLByFpId( const string& rszFpId, char* szXml, const unsigned long ulMaxSize )
{
	string szRet;

	FPConfig* pFP = getFPById( rszFpId );

	if( pFP )
	{
		szRet = pFP->GetDCPlugins();
		if( !szRet.empty() && szRet.size() <= ulMaxSize )
		{
			sprintf( szXml, szRet.c_str() );
		}
		delete pFP;
		pFP = NULL;
	}
}

void
MEOSystemClient::getDCWebServicesByFpId( const string& rszFpId, char* szXml, const unsigned long ulMaxSize )
{
	string szRet;

	FPConfig* pFP = getFPById( rszFpId );

	if( pFP )
	{
		szRet = pFP->GetDCWebServices();
		if( !szRet.empty() && szRet.size() <= ulMaxSize )
		{
			sprintf( szXml, szRet.c_str() );
		}
		delete pFP;
		pFP = NULL;
	}
}

void
MEOSystemClient::getFPWebServicesByFpId( const string& rszFpId, char* szXml, const unsigned long ulMaxSize )
{
	string szRet;

	FPConfig* pFP = getFPById( rszFpId );

	if( pFP )
	{
		szRet = pFP->GetFPWebServices();
		if( !szRet.empty() && szRet.size() <= ulMaxSize )
		{
			sprintf( szXml, szRet.c_str() );
		}
		delete pFP;
		pFP = NULL;
	}
}

void
MEOSystemClient::getFPPairsByFpId( const string& rszFpId, char* szXml, const unsigned long ulMaxSize )
{
	string szRet;

	FPConfig* pFP = getFPById( rszFpId );

	if( pFP )
	{
		szRet = pFP->GetPairsConfig();
		if( !szRet.empty() && szRet.size() <= ulMaxSize )
		{
			sprintf( szXml, szRet.c_str() );
		}

		delete pFP;
		pFP = NULL;
	}
}

void
MEOSystemClient::getFPDataStreamsByFpId( const string& rszFpId, char* szXml, const unsigned long ulMaxSize )
{
	string szRet;

	FPConfig* pFP = getFPById( rszFpId );

	if( pFP )
	{
		szRet = pFP->GetDataStreams();
		if( !szRet.empty() && szRet.size() <= ulMaxSize )
		{
			sprintf( szXml, szRet.c_str() );
		}

		delete pFP;
		pFP = NULL;
	}
}

void
MEOSystemClient::getLPUrlRecvWWByLpId( const string& rszFpId, char* szXml, const unsigned long ulMaxSize )
{
	string szRet;

	LPConfig* pLP = getLPById( rszFpId );

	if( pLP )
	{
		szRet = pLP->GetUrlRecvWS();
		if( !szRet.empty() && szRet.size() <= ulMaxSize )
		{
			sprintf( szXml, szRet.c_str() );
		}
		delete pLP;
		pLP = NULL;
	}
}


MEO_SUBSYSTEM_TYPE 
MEOSystemClient::getSubSystemType( const string& id )
{
	MEO_SUBSYSTEM_TYPE eRet = MEO_SUBSYSTEM_TYPE_UNKNOWN;

	try
	{
		LPConfig* pLP = getLPById( id );
		if( pLP )
		{
			eRet = MEO_SUBSYSTEM_TYPE_LP;
			delete pLP;
			pLP = NULL;
		}
	}
	catch( ... )
	{
	}

	if( MEO_SUBSYSTEM_TYPE_UNKNOWN == eRet )
	{
		try
		{
			FPConfig* pFP = getFPById( id );
			if( pFP )
			{
				eRet = MEO_SUBSYSTEM_TYPE_FP;
				delete pFP;
				pFP = NULL;
			}
		}
		catch( ... )
		{
		}	
	}

	if( MEO_SUBSYSTEM_TYPE_UNKNOWN == eRet )
	{
		try
		{
			SPConfig* pSP = getSPById( id );
			if( pSP )
			{
				eRet = MEO_SUBSYSTEM_TYPE_SP;
				delete pSP;
				pSP = NULL;
			}
		}
		catch( ... )
		{
		}	
	}

	return eRet;
}

string 
MEOSystemClient::getDataManagerIDBySubsystemID( const string& id )
{
	string szRet;
	MEO_SUBSYSTEM_TYPE eType = getSubSystemType( id );

	if( MEO_SUBSYSTEM_TYPE_UNKNOWN != eType )
	{
		switch( eType )
		{
		case MEO_SUBSYSTEM_TYPE_FP:
			{
				FPConfig* pFP = getFPById( id );
				if( pFP )
				{
					szRet = pFP->GetDataManager();
					delete pFP;
					pFP = NULL;
				}
			}
			break;
		case MEO_SUBSYSTEM_TYPE_SP:
			{
				SPConfig* pSP = getSPById( id );
				if( pSP )
				{
					szRet = pSP->GetDataManager();
					delete pSP;
					pSP = NULL;
				}
			}
			break;
		case MEO_SUBSYSTEM_TYPE_LP:
			{
				LPConfig* pLP = getLPById( id );
				if( pLP )
				{
					szRet = pLP->GetDataManager();
					delete pLP;
					pLP = NULL;
				}
			}
			break;
		}
	}

	return szRet;
}

string
MEOSystemClient::getServicesIDBySubsystemID( const string& id )
{
	string szRet;
	MEO_SUBSYSTEM_TYPE eType = getSubSystemType( id );

	if( MEO_SUBSYSTEM_TYPE_UNKNOWN != eType )
	{
		switch( eType )
		{
		case MEO_SUBSYSTEM_TYPE_FP:
			{
				FPConfig* pFP = getFPById( id );
				if( pFP )
				{
					szRet = pFP->GetServicesID();
					delete pFP;
					pFP = NULL;
				}
			}
			break;
		case MEO_SUBSYSTEM_TYPE_SP:
			{
				SPConfig* pSP = getSPById( id );
				if( pSP )
				{
					szRet = pSP->GetServicesID();
					delete pSP;
					pSP = NULL;
				}
			}
			break;
		case MEO_SUBSYSTEM_TYPE_LP:
			{
				LPConfig* pLP = getLPById( id );
				if( pLP )
				{
					szRet = pLP->GetServicesID();
					delete pLP;
					pLP = NULL;
				}
			}
			break;
		}
	}

	return szRet;
}

