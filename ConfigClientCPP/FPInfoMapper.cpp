/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "meomodel.h"
#include "FPInfoMapper.h"
#include "convutility.h"


FPConfig*
EMSFPInfoMapper::Map( const auto_ptr<meoconfig::fp> pFPConfig )
{
	FPConfig* pRet = NULL;
	meoconfig::fps::fp_type* fpConfig = pFPConfig.get();

	if( fpConfig )
	{
		pRet = new FPConfig();
		if( pRet )
		{
			pRet->SetID( fpConfig->id() );
			pRet->SetDescription( fpConfig->info_fp().description() );
			pRet->SetHW( fpConfig->info_fp().hw() );
			pRet->SetOS( fpConfig->info_fp().os() );
			pRet->SetSW( fpConfig->info_fp().sw() );
			pRet->SetURL( fpConfig->fp_url().url() );
			pRet->SetURLUserName( fpConfig->fp_url().user_name() );
			pRet->SetURLPassword( fpConfig->fp_url().password() );
			pRet->SetAntennaComponent( fpConfig->component_antenna() );
			
			meoconfig::users::user_sequence seq = fpConfig->users().user();
			if( seq.size() > 0 )
			{
				list<UserConfig> lstUserConfig;

				for( int i = 0; i < seq.size(); i++ )
				{
					meoconfig::users::user_type user = seq.at(i);
					UserConfig oConfig( user.username(), user.password() );
					lstUserConfig.push_back( oConfig );
				}
				pRet->SetUsers( lstUserConfig );
			}

			//pRet->SetBoardID( fpConfig->adboard().id() );
			//pRet->SetNumOfChannels( fpConfig->adboard().channel_no() );
			//pRet->SetExternalClocking( fpConfig->adboard().external_clock() );

			std::stringstream osStr;
			datastreams_( osStr, fpConfig->datastreams() );
			pRet->SetDataStreams( osStr.str() );

			std::stringstream osStringUsers;
			users_( osStringUsers, fpConfig->users() );
			pRet->SetUsersXML( osStringUsers.str() );

			std::stringstream osStringPairs;
			pairs_( osStringPairs, fpConfig->pairs() );
			pRet->SetPairsConfig( osStringPairs.str() );

			pRet->SetSchedFolder( fpConfig->schedule_folder() );

			std::stringstream osStringWS;
			dc_webservices( osStringWS, fpConfig->dc_webservices() );
			pRet->SetDCWebServices( osStringWS.str() );

			std::stringstream osStringWSFP;
			fp_webservices( osStringWSFP, fpConfig->fp_webservices() );
			pRet->SetFPWebServices( osStringWSFP.str() );

			std::stringstream osStringDCPl;
			dc_plugins_( osStringDCPl, fpConfig->dc_plugins() );
			pRet->SetDCPlugins( osStringDCPl.str() );

			std::stringstream osStringCO;
			collector_output_( osStringCO, fpConfig->collector_output() );
			pRet->SetCollectorOutput( osStringCO.str() );
			osStringCO.clear();


			//meoconfig::fp::dc_plugins_type dcPlugins = fpConfig->dc_plugins();
			//{
			//	list<string> lstDC_Plugings;

			//	wstring sz = dcPlugins._node()->getNodeValue();
			//		
			//	lstDC_Plugings.push_back( CEMSConversionUtil::ConvertToString( sz.c_str() ) );

			//	pRet->SetDCPlugins( lstDC_Plugings );
			//}

			//{
			//	wstring sz =  fpConfig->collector_output()._node()->getNodeValue();
			//		
			//	pRet->SetCollectorOutput( CEMSConversionUtil::ConvertToString( sz.c_str() ) );
			//}

			pRet->SetDataManager( fpConfig->data_manager() );
			pRet->SetServicesID( fpConfig->services_id() );
			pRet->SetAlarmMinPPSLostCount( fpConfig->alarm_min_pps_lost_count() );
		}
	}

	return pRet;
}
