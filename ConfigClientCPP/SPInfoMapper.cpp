/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "meomodel.h"
#include "SPInfoMapper.h"
#include "convutility.h"


SPConfig*
EMSSPInfoMapper::Map( const auto_ptr<meoconfig::sp> pSPConfig )
{
	SPConfig* pRet = NULL;
	meoconfig::sps::sp_type* spConfig = pSPConfig.get();

	if( spConfig )
	{
		pRet = new SPConfig();
		if( pRet )
		{
			wstring wszString;

			pRet->SetID( spConfig->id() );
			pRet->SetDescription( spConfig->info_sp().description() );
			pRet->SetHW( spConfig->info_sp().hw() );
			pRet->SetOS( spConfig->info_sp().os() );
			pRet->SetSW( spConfig->info_sp().sw() );

			std::stringstream osStrSPC;
			signal_processor_config_( osStrSPC, spConfig->signal_processor_config() );
			pRet->SetSignalProcessorConfig( osStrSPC.str() );

			std::stringstream osStrSCC;
			signal_conditioner_config_( osStrSCC, spConfig->signal_conditioner_config() );
			pRet->SetSignalConditionerConfig( osStrSCC.str() );

			//meoconfig::sp::signal_processor_config_type signalprocessorConfg = spConfig->signal_processor_config();

			//meoconfig::sp_plugins::sp_plugin_sequence Seq = signalprocessorConfg.sp_plugins().sp_plugin();

			//list<string> lstSPPlugins;
			//for( int i = 0; i < Seq.size(); i++ )
			//{
			//	wstring sz = Seq.at(i)._node()->getNodeValue();
			//	lstSPPlugins.push_back( CEMSConversionUtil::ConvertToString( sz.c_str() ) );
			//}

			//pRet->SetSPPlugins( lstSPPlugins );

			//wszString = spConfig->signal_conditioner_config()._node()->getNodeValue();
			//pRet->SetSignalConditionerConfig( CEMSConversionUtil::ConvertToString( wszString.c_str() ) );

			std::stringstream osStr;
			miserver_config_( osStr, spConfig->miserver_config() );
			pRet->SetMIServerConfig( osStr.str() );

			//wszString = spConfig->socket_server_config()._node()->getNodeValue();
			//pRet->SetSocketServerConfig( CEMSConversionUtil::ConvertToString( wszString.c_str() ) );

			std::stringstream osStrSSC;
			socket_server_config_( osStrSSC, spConfig->socket_server_config() );
			pRet->SetSocketServerConfig( osStrSSC.str() );

			pRet->SetSPParams( spConfig->sp_parameter() );

			pRet->SetDataManager( spConfig->data_manager() );

			pRet->SetServicesID( spConfig->services_id() );

		}
	}

	return pRet;
}


SPParamsConfig*
EMSSPInfoMapper::Map( const auto_ptr<meoconfig::sp_param> pSPParams )
{
	SPParamsConfig* pRet = NULL;
	meoconfig::sp_params::sp_param_type* spParamConfig = pSPParams.get();

	if( spParamConfig )
	{
		pRet = new SPParamsConfig();
		if( pRet )
		{
			pRet->SetID( spParamConfig->id() );
			pRet->SetPeakWidth( spParamConfig->peak_width() );
			pRet->SetPSThresholdMult( spParamConfig->ps_threshold_mult() );
			pRet->SetCorrCoefThreshold( spParamConfig->corr_coef_threshold() );
			pRet->SetShiftIndexThreshold( spParamConfig->shift_index_threshold() );
			pRet->SetMaxDetections( spParamConfig->max_detections() );
			pRet->SetMaxGroupCount( spParamConfig->max_group_count() );
			pRet->SetMaxSubGroupCount( spParamConfig->max_subgroup_count() );
			pRet->SetMinPowerLevel( spParamConfig->min_power_level() );
			pRet->SetFreqRangeHz( spParamConfig->freq_range_hz() );
			pRet->SetTimeRangeSeconds( spParamConfig->time_range_seconds() );
			pRet->SetAgeoutSeconds( spParamConfig->ageout_seconds() );
			pRet->SetMaxOutOfSpecWindowBitErrors( spParamConfig->max_out_of_spec_window_bit_errors() );
			pRet->SetMaxWindowBitErrors( spParamConfig->max_window_bit_errors() );
			pRet->SetMaxFSErrors( spParamConfig->max_fs_errors() );
			pRet->SetMaxPDF1Errors( spParamConfig->max_pdf1_errors() );
			pRet->SetMaxPDF2Errors( spParamConfig->max_pdf2_errors() );
			pRet->SetFreqOffset( spParamConfig->freq_offset() );
			pRet->SetTimeOffset( spParamConfig->time_offset() );
			pRet->SetSyncBitsCount( spParamConfig->sync_bits_count() );
		}
	}

	return pRet;
}
