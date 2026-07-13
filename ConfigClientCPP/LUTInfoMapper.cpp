/*******************************************************************************
*	Copyright (c) 2012 by Honeywell International, Inc., All rights reserved
*	This program is unpublished software and contains the trade secrets
*	and confidential information of EMS Technologies, Inc.  It may not be 
*	reproduced in whole or in part, in any form or by any means whatsoever 
*	without the express written permission of Honeywell International, Inc.
********************************************************************************/

#include "meomodel.h"
#include "lutInfoMapper.h"

LUTConfig*
EMSLutInfoMapper::Map( const auto_ptr<meoconfig::lut> pLUTConfig )
{
	LUTConfig* pRet = NULL;
		
	if( pLUTConfig.get() )
	{
		pRet = new LUTConfig();

		if( pRet )
		{
			pRet->SetID( pLUTConfig.get()->id() );
			pRet->SetName( pLUTConfig.get()->info_lut().name() );
			pRet->SetType( pLUTConfig.get()->info_lut().type() );
			pRet->SetVersion( pLUTConfig.get()->info_lut().version() );
			pRet->SetDescription( pLUTConfig.get()->info_lut().description() );
			pRet->SetLatitude( pLUTConfig.get()->location().latitude() );
			pRet->SetLongitude( pLUTConfig.get()->location().longitude() );
			pRet->SetAltitude( pLUTConfig.get()->location().altitude() );
		}
	}

	return pRet;
}

list<LUTConfig*> 
EMSLutInfoMapper::Map( const auto_ptr<meoconfig::luts> pLUTsConfig )
{
	list<LUTConfig*> lstLutConfigList;

	meoconfig::luts* luts = pLUTsConfig.get();

	LUTConfig* pLutConfig = NULL;

	if( luts )
	{
		try
		{
			meoconfig::luts::lut_sequence seqMap = luts->lut();
			seqMap.begin();

			int iMapSize = seqMap.size();

			for( int i = 0; i < iMapSize; i++ )
			{
				auto_ptr<meoconfig::lut> lutConfig( new meoconfig::lut(seqMap.at(i)) );
				pLutConfig = Map( lutConfig  );
				lstLutConfigList.push_back( pLutConfig );
				pLutConfig = NULL;
			}
		}
		catch( ... )
		{
			if( pLutConfig )
			{
				delete pLutConfig;
				pLutConfig = NULL;
			}

			while( !lstLutConfigList.empty() )
			{
				pLutConfig = lstLutConfigList.front();
				delete pLutConfig;
				pLutConfig = NULL;
				lstLutConfigList.pop_front();
			}
		}
	}

	return lstLutConfigList;
}

MEOLUTConfig*
EMSLutInfoMapper::Map( const meoconfig::meo_system::meolut_type& LutConfig )
{
	MEOLUTConfig* pRet = new MEOLUTConfig();

	if( pRet )
	{
		pRet->SetID( LutConfig.id() );
		pRet->SetName( LutConfig.info_lut().name() );
		pRet->SetType( LutConfig.info_lut().type() );
		pRet->SetVersion( LutConfig.info_lut().version() );
		pRet->SetDescription( LutConfig.info_lut().description() );
		pRet->SetPublicKeyFileName( LutConfig.security().public_key_filename() );
		pRet->SetPrivateKeyFileName( LutConfig.security().private_key_filename() );
		pRet->SetLatitude( LutConfig.location().latitude() );
		pRet->SetLongitude( LutConfig.location().longitude() );
		pRet->SetAltitude( LutConfig.location().altitude() );
		pRet->SetMQUrl( LutConfig.mq_url() );
		pRet->SetTrackingMode( LutConfig.trackingMode() );

		{
			list<string> lstFPs;
			meoconfig::component_fps::component_fp_sequence sequence = LutConfig.component_fps().component_fp();
			for( int i = 0; i < sequence.size(); i++ )
			{
				lstFPs.push_back( sequence.at(i) );
			}
			pRet->SetFPs(lstFPs);
		}

		{
			list<string> lstActiveAnts;
			if( LutConfig.available_antennas().present() )
			{
				meoconfig::meolut::available_antennas_type activeFPs = LutConfig.available_antennas().get();
				meoconfig::available_antennas::available_antenna_sequence sequence = activeFPs.available_antenna();
				for( int i = 0; i < sequence.size(); i++ )
				{
					lstActiveAnts.push_back( sequence.at(i) );
				}
				pRet->SetActiveAnts(lstActiveAnts);
				pRet->SetActiveAntsPresnt( true );
			}
			else
				pRet->SetActiveAntsPresnt( false );
		}

		{
			list<string> lstSPs;
			meoconfig::component_sps::component_sp_sequence sequence = LutConfig.component_sps().component_sp();
			for( int i = 0; i < sequence.size(); i++ )
			{
				lstSPs.push_back( sequence.at(i) );
			}
			pRet->SetSPs(lstSPs);
		}

		{
			list<string> lstLPs;
			meoconfig::component_lps::component_lp_sequence sequence = LutConfig.component_lps().component_lp();
			for( int i = 0; i < sequence.size(); i++ )
			{
				lstLPs.push_back( sequence.at(i) );
			}
			pRet->SetLPs(lstLPs);
		}

		{
			list<string> lstAntennas;
			meoconfig::component_antennas::component_antenna_sequence sequence = LutConfig.component_antennas().component_antenna();
			for( int i = 0; i < sequence.size(); i++ )
			{
				lstAntennas.push_back( sequence.at(i) );
			}
			pRet->SetAntennas(lstAntennas);
		}

		{
			list<string> lstMCCs;
			meoconfig::component_mccs::component_mcc_sequence sequence = LutConfig.component_mccs().component_mcc();
			for( int i = 0; i < sequence.size(); i++ )
			{
				lstMCCs.push_back( sequence.at(i) );
			}
			pRet->SetMCCs(lstMCCs);
		}

		{
			list<string> lstClocks;
			meoconfig::component_clocks::component_clock_sequence sequence = LutConfig.component_clocks().component_clock();
			for( int i = 0; i < sequence.size(); i++ )
			{
				lstClocks.push_back( sequence.at(i) );
			}
			pRet->SetClocks(lstClocks);
		}
	}

	return pRet;
}


EMSClocksConfig*
EMSLutInfoMapper::Map( const auto_ptr<meoconfig::clock> pClockConfig )
{

	EMSClocksConfig* pRet = new EMSClocksConfig();
	if( pRet )
	{
		pRet->SetID(pClockConfig->id() );
		pRet->SetTimeZoneBias( pClockConfig->time_zone_bias() );
		pRet->SetCheckTime( pClockConfig->check_time() );
		pRet->SetCheckEphemeris( pClockConfig->check_ephemeris() );
		pRet->SetLeapSeconds( pClockConfig->leap_seconds() );
	}
	return pRet;
}