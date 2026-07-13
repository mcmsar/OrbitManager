/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "meomodel.h"
#include "LPInfoMapper.h"
#include "convutility.h"


LPConfig*
EMSLPInfoMapper::Map( const auto_ptr<meoconfig::lp> pLPConfig )
{
	LPConfig* pRet = NULL;
	meoconfig::lps::lp_type* lpConfig = pLPConfig.get();

	if( lpConfig )
	{
		pRet = new LPConfig();
		if( pRet )
		{
			wstring wszString;

			pRet->SetID( lpConfig->id() );
			pRet->SetDescription( lpConfig->info_lp().description() );
			pRet->SetHW( lpConfig->info_lp().hw() );
			pRet->SetOS( lpConfig->info_lp().os() );
			pRet->SetSW( lpConfig->info_lp().sw() );

			meoconfig::users::user_sequence seq = lpConfig->users().user();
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

			pRet->SetMaxFileSizeMB( lpConfig->log_aggregator_config().max_filesize_mb() );
			pRet->SetOutputPeriodMinutes( lpConfig->log_aggregator_config().output_period_minutes() );
			pRet->SetOutputFolder( lpConfig->log_aggregator_config().output_folder() );

			pRet->SetGNSSType( lpConfig->gnss().gnss_type() );
			pRet->SetIpAddress( lpConfig->gnss().ip_address() );
			pRet->SetPortId( lpConfig->gnss().port_id() );
			pRet->SetPassword( lpConfig->gnss().password() );
			pRet->SetAllowedGpsTimeDifference( lpConfig->gnss().allowed_gps_time_difference() );
			pRet->SetSecondsBeforeReportGpsFailure( lpConfig->gnss().seconds_before_report_gps_failure() );
			pRet->SetSecondsUnreasonableGpsTimeDifference( lpConfig->gnss().seconds_unreasonable_gps_time_difference() );
			pRet->SetOverrideDateOnSync( lpConfig->gnss().override_date_on_sync() );

			pRet->SetPeriod( lpConfig->orbit_distributor().period() );
			meoconfig::folders::folder_sequence folderSeq = lpConfig->orbit_distributor().folders().folder();
			if( folderSeq.size() > 0 )
			{
				list<FolderConfig> lstFolderConfig;

				for( int i = 0; i < folderSeq.size(); i++ )
				{
					meoconfig::folders::folder_type folder = folderSeq.at(i);
					FolderConfig oConfig( folder.folder_data(),  folder.index(), folder.path() );
					lstFolderConfig.push_back( oConfig );
				}
				pRet->SetFolders( lstFolderConfig );
			} 
			meoconfig::fps_orb::fp_orb_sequence fp_orbSeq = lpConfig->orbit_distributor().fps_orb().fp_orb();
			if( fp_orbSeq.size() > 0 )
			{
				list<FPorbConfig> lstFPorbConfig;

				for( int i = 0; i < fp_orbSeq.size(); i++ )
				{
					meoconfig::fps_orb::fp_orb_type fp_orb = fp_orbSeq.at(i);
					UserConfig tempUser( fp_orb.user().username(), fp_orb.user().password() );
					FPorbConfig oConfig( fp_orb.url(), tempUser );
					lstFPorbConfig.push_back( oConfig );
				}
				pRet->SetFPsorb( lstFPorbConfig );
			}

			std::stringstream osStringUsers;
			users_( osStringUsers, lpConfig->users() );
			pRet->SetUsersXML( osStringUsers.str() );

			std::stringstream osStringWS;
			webservices_( osStringWS, lpConfig->webservices() );
			pRet->SetUrlRecvWS( osStringWS.str() );

			std::stringstream osPSStringWS;
			webservices_( osPSStringWS, lpConfig->ps_webservices() );
			pRet->SetPassSchedWS( osPSStringWS.str() );

			meoconfig::webservices::webservice_sequence wsSeq = lpConfig->webservices().webservice();
			if( wsSeq.size() > 0 )
			{
				list<WebServiceConfig> lstWebServices;

				for( int i = 0; i < wsSeq.size(); i++ )
				{
					//meoconfig::webservices::webservice_type webservice = wsSeq.at(i);
					//WebServiceConfig oConfig( webservice.host(), webservice.port_id(), webservice.backlog(), webservice.authenticate(), webservice.users_file(), 
					//	                      webservice.ssl_keyfile(), webservice.ssl_cafile(), webservice.ssl_password(), webservice.use_ssl(), 
					//						  webservice.classid(), webservice.name() );
					//lstWebServices.push_back( oConfig );
				}
				pRet->SetWebServiceConfig( lstWebServices );
			}

			pRet->SetClockComponent( lpConfig->component_clock() );

			pRet->SetLPParams( lpConfig->lp_parameter() );

			pRet->SetDataManager( lpConfig->data_manager() );

			pRet->SetServicesID( lpConfig->services_id() );
			pRet->SetLPCControlFileDir( lpConfig->lpc_control_file_directory() );

			pRet->SetCacheLifeSpan( (const unsigned long) lpConfig->dal_config().cache_life_span() );
			pRet->SetCacheMaxResults( (const unsigned long) lpConfig->dal_config().cache_max_results() );
			pRet->SetDefaultConnection(lpConfig->dal_config().connection_default() );
			pRet->SetDBDirectory( lpConfig->dal_config().db_dir() );
			pRet->SetOutputDirectory( lpConfig->dal_config().output_directory() );
			pRet->SetMaxReturnRecords( (const unsigned long) lpConfig->dal_config().max_return_records() );
			pRet->SetMaxPipelineRetry( (const unsigned long) lpConfig->dal_config().max_pipeline_retry() );
			pRet->SetDeleteTimeout( (const unsigned long) lpConfig->dal_config().delete_timeout() );
			pRet->SetQueryTimeout( (const unsigned long) lpConfig->dal_config().query_timeout() );
		}
	}

	return pRet;
}


LPParamsConfig*
EMSLPInfoMapper::Map( const auto_ptr<meoconfig::lp_param> pLPParams )
{
	LPParamsConfig* pRet = NULL;
	meoconfig::lp_params::lp_param_type* lpParamConfig = pLPParams.get();

	if( lpParamConfig )
	{
		pRet = new LPParamsConfig();
		if( pRet )
		{
			wstring wszString;

			pRet->SetID( lpParamConfig->id() );

			//wszString = lpParamConfig->ps()._node()->getNodeValue();
			//pRet->SetPSConfig( CEMSConversionUtil::ConvertToString( wszString.c_str() ) );
			
			std::stringstream osStringPS;
			ps_( osStringPS, lpParamConfig->ps() );
			pRet->SetPSConfig( osStringPS.str() );
			osStringPS.clear();

			//wszString = lpParamConfig->abs()._node()->getNodeValue();
			//pRet->SetABSConfig( CEMSConversionUtil::ConvertToString( wszString.c_str() ) );

			//wszString = lpParamConfig->calib()._node()->getNodeValue();
			//pRet->SetCalibConfig( CEMSConversionUtil::ConvertToString( wszString.c_str() ) );

			pRet->SetAlarmCount( lpParamConfig->calib().alarm_count() );
			pRet->SetAlarmThreshold( lpParamConfig->calib().alarm_threshold() );
			pRet->SetFreqFilterGain( lpParamConfig->calib().freq_filter_gain() );
			pRet->SetFreqFilterThreshold( lpParamConfig->calib().freq_filter_threshold() );
			pRet->SetTimeFilterGain( lpParamConfig->calib().time_filter_gain() );
			pRet->SetTimeFilterThreshold( lpParamConfig->calib().time_filter_threshold() );
			pRet->SetCNRFilterThreshold( lpParamConfig->calib().CNR_filter_threshold() );
			pRet->SetFrameBitThreshold( lpParamConfig->calib().frame_bit_threshold() );
		}
	}

	return pRet;
}
